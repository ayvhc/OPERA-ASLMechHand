#include <Arduino.h>
#include <SCServo.h>

SMS_STS servo;

constexpr uint8_t SERVO_COUNT = 5;
constexpr int SERVO_SPEED = 3000;
constexpr int SERVO_ACCEL = 10;
constexpr int ARROW_STEP = 455;
constexpr int FINE_STEP = 57;
constexpr int TICKS_PER_TURN = 4096;

uint8_t servoIds[SERVO_COUNT] = {1, 2, 3, 4, 5};
uint8_t selected = 1;

enum class Input
{
    Command,
    Angle,
    NewId,
    ConfirmId
};
Input input = Input::Command;
int value = 0;
int digits = 0;

struct HandPose
{
    char key;
    int degrees[SERVO_COUNT];
};

// Servo order: thumb, index, middle, ring, pinky.
// Straight = 0 degrees. Curled = 242 for thumb, 359 for fingers.
const HandPose poses[] = {
    {'0', {0, 0, 0, 0, 0}},
    {'a', {0, 359, 359, 359, 359}},
    {'b', {242, 0, 0, 0, 0}},
    {'d', {242, 0, 359, 359, 359}},
    {'e', {242, 359, 359, 359, 359}},
    {'f', {242, 359, 0, 0, 0}},
    {'i', {242, 359, 359, 359, 0}},
    {'k', {242, 0, 0, 359, 359}},
    {'l', {0, 0, 359, 359, 359}},
    {'s', {242, 359, 359, 359, 359}},
    {'v', {242, 0, 0, 359, 359}},
    {'w', {242, 0, 0, 0, 359}},
    {'y', {0, 359, 359, 359, 0}}};

int degreesToTicks(int degrees)
{
    return (degrees * TICKS_PER_TURN + 180) / 360;
}

bool replies(int id)
{
    return servo.Ping(id) == id;
}

void help()
{
    Serial.println("Poses: a b d e f i k l s v w y");
    Serial.println("0 open hand | 9 scan all five IDs");
    Serial.println("1-5 select servo | Left/Right jog 20 deg | -/+ jog 5 deg");
    Serial.println("r read angle | p ping | x release selected servo");
    Serial.println("g90 + Enter: go to 90 deg | n assign ID | ? help");
}

void scanBus()
{
    for (uint8_t id : servoIds)
    {
        Serial.printf("ID %u: %s\n", id, replies(id) ? "online" : "no reply");
    }
}

void applyPose(const HandPose &pose)
{
    s16 targets[SERVO_COUNT];
    u16 speeds[SERVO_COUNT];
    u8 accelerations[SERVO_COUNT];

    // Check every servo before commanding the whole hand.
    for (uint8_t i = 0; i < SERVO_COUNT; ++i)
    {
        if (servo.readByte(servoIds[i], SMS_STS_MODE) != 0)
        {
            Serial.printf("Pose skipped. Check servo %u and press 9 to scan.\n",
                          servoIds[i]);
            return;
        }

        targets[i] = degreesToTicks(pose.degrees[i]);
        speeds[i] = SERVO_SPEED;
        accelerations[i] = SERVO_ACCEL;
    }

    // Send all five position targets together.
    servo.SyncWritePosEx(servoIds, SERVO_COUNT, targets, speeds, accelerations);

    // Re-enable any servo previously released with x.
    for (uint8_t id : servoIds)
    {
        if (servo.EnableTorque(id, 1) < 0)
        {
            Serial.printf("Torque unconfirmed on servo %u.\n", id);
        }
    }

    if (pose.key == '0')
    {
        Serial.println("Open hand commanded: all five targets are 0 degrees.");
    }
    else
    {
        Serial.printf("Pose '%c' commanded.\n", pose.key);
    }
}

void moveTo(int ticks)
{
    if (servo.readByte(selected, SMS_STS_MODE) != 0)
    {
        Serial.println("Could not confirm position mode. Press 9 to scan.");
        return;
    }

    if (servo.WritePosEx(selected, ticks, SERVO_SPEED, SERVO_ACCEL) < 0 ||
        servo.EnableTorque(selected, 1) < 0)
    {
        Serial.println("Missing acknowledgement. Press r to check position.");
        return;
    }

    Serial.printf("ID %u target: %.1f degrees\n",
                  selected, ticks * 360.0 / TICKS_PER_TURN);
}

void jog(int delta)
{
    int ticks = servo.ReadPos(selected);
    if (ticks < 0 || ticks >= TICKS_PER_TURN)
    {
        Serial.println("Position read failed. Press 9 to scan.");
        return;
    }

    int target = constrain(ticks + delta, 0, TICKS_PER_TURN - 1);
    moveTo(target);
}

void assignId(int newId)
{
    int oldId = selected;

    if (!replies(oldId) || replies(newId))
    {
        Serial.println("Check the current ID and whether the new ID is occupied.");
        return;
    }

    if (servo.unLockEprom(oldId) < 0)
    {
        servo.LockEprom(oldId);
        Serial.println("Unlock failed. Check power and retry with one servo connected.");
        return;
    }

    // The write acknowledgement may arrive under the new ID.
    servo.writeByte(oldId, SMS_STS_ID, newId);
    delay(30);

    if (!replies(newId))
    {
        servo.LockEprom(oldId);
        servo.LockEprom(newId);
        Serial.println("ID change unverified. Keep this servo isolated and press 9.");
        return;
    }

    selected = newId;
    if (servo.LockEprom(newId) < 0 || servo.readByte(newId, SMS_STS_LOCK) != 1)
    {
        Serial.printf("ID %d replied, but lock unverified. Cycle servo power and scan.\n",
                      newId);
        return;
    }

    Serial.printf("ID %d set. Cycle servo power and press 9 to confirm.\n", newId);
}

void handleKey(char key)
{
    // In angle-entry mode, 0 and 9 are digits. Enter sends the target.
    if (input == Input::Angle)
    {
        if (key == '\r' || key == '\n')
        {
            input = Input::Command;
            if (digits > 0 && value <= 359)
            {
                moveTo(degreesToTicks(value));
            }
            else
            {
                Serial.println("Use g0 through g359, then press Enter.");
            }
        }
        else if (key >= '0' && key <= '9' && digits < 3)
        {
            value = value * 10 + key - '0';
            ++digits;
        }
        else
        {
            // Discard this malformed entry when Enter arrives.
            value = 1000;
            digits = 4;
        }
        return;
    }

    if (key == '\r' || key == '\n')
        return;

    if (input == Input::NewId)
    {
        input = Input::Command;
        if (key < '1' || key > '5' || key - '0' == selected)
        {
            Serial.println("Cancelled. Choose a different ID from 1 to 5.");
            return;
        }

        value = key - '0';
        Serial.printf("Change ID %u to %d? With ONLY that servo connected, press uppercase Y.\n",
                      selected, value);
        input = Input::ConfirmId;
        return;
    }

    if (input == Input::ConfirmId)
    {
        input = Input::Command;
        if (key == 'Y')
        {
            assignId(value);
        }
        else
        {
            Serial.println("ID change cancelled.");
        }
        return;
    }

    if (key >= '1' && key <= '5')
    {
        selected = key - '0';
        Serial.printf("Selected servo %u\n", selected);
        return;
    }

    // Includes lowercase letter poses and the all-zero pose.
    for (const HandPose &pose : poses)
    {
        if (key == pose.key)
        {
            applyPose(pose);
            return;
        }
    }

    switch (key)
    {
    case '9':
        scanBus();
        break;

    case '+':
        jog(FINE_STEP);
        break;

    case '-':
        jog(-FINE_STEP);
        break;

    case 'p':
        Serial.printf("ID %u: %s\n", selected,
                      replies(selected) ? "online" : "no reply");
        break;

    case 'r':
    {
        int ticks = servo.ReadPos(selected);
        if (ticks < 0)
        {
            Serial.println("Position read failed.");
        }
        else
        {
            Serial.printf("ID %u: %.1f degrees\n",
                          selected, ticks * 360.0 / TICKS_PER_TURN);
        }
        break;
    }

    case 'x':
        Serial.println(servo.EnableTorque(selected, 0) < 0
                           ? "Release unverified."
                           : "Torque released.");
        break;

    case 'g':
        value = 0;
        digits = 0;
        input = Input::Angle;
        Serial.println("Type an angle from 0 to 359, then press Enter.");
        break;

    case 'n':
        input = Input::NewId;
        Serial.printf("Connect only servo ID %u. Type its new ID (1-5).\n",
                      selected);
        break;

    case '?':
        help();
        break;
    }
}

// The serial monitor sends each arrow key as a sequence of bytes.
void handleTerminalByte(char key)
{
    enum class Escape
    {
        Idle,
        Prefix,
        Cursor,
        Skip
    };
    static Escape state = Escape::Idle;
    static unsigned long lastByte = 0;

    unsigned long now = millis();
    if (now - lastByte > 200)
        state = Escape::Idle;
    lastByte = now;

    if (key == 0x1b)
    {
        state = Escape::Prefix;
        return;
    }

    if (state == Escape::Idle)
    {
        handleKey(key);
        return;
    }

    if (state == Escape::Prefix)
    {
        state = (key == '[' || key == 'O') ? Escape::Cursor : Escape::Idle;
        return;
    }

    if (key >= '@' && key <= '~')
    {
        if (state == Escape::Cursor && input == Input::Command)
        {
            if (key == 'D')
                jog(-ARROW_STEP); // Left
            if (key == 'C')
                jog(ARROW_STEP); // Right
        }
        state = Escape::Idle;
    }
    else
    {
        state = Escape::Skip;
    }
}

void setup()
{
    Serial.begin(115200);
    Serial2.begin(1000000, SERIAL_8N1, 16, 17); // RX2, TX2
    servo.pSerial = &Serial2;

    delay(700);
    help();
    Serial.println("Selected servo 1. Press 9 to check all five IDs.");
}

void loop()
{
    if (Serial.available())
    {
        handleTerminalByte(static_cast<char>(Serial.read()));
    }
    else
    {
        delay(2);
    }
}