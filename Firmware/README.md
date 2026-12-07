# OPERA — Firmware & Control System

ESP32-based control system for a tendon-driven robotic hand using five STS3215 serial bus servos.

## Hardware

- ESP32 Development Board
- 5 × STS3215 Serial Bus Servos
- Waveshare Bus Servo Adapter
- External servo power supply
- USB connection to computer

## Wiring

| ESP32 | Bus Servo Adapter |
|---|---|
| TX2 (GPIO 17) | TX |
| RX2 (GPIO 16) | RX |
| GND | GND |

Power the ESP32 through USB and the servos through the external power supply connected to the adapter.

Ensure all components share a common ground.

## Installation

1. Install Visual Studio Code.
2. Install the PlatformIO IDE extension.
3. Download or clone this repository.
4. Open the Firmware folder in PlatformIO.
5. Connect the ESP32 via USB.
6. Build and upload the firmware.
7. Open the serial monitor.

Serial monitor baud rate: 115200

Servo bus baud rate: 1000000

## Servo Configuration

| Servo ID | Finger | Extended | Curled |
|---|---|---|---|
| 1 | Thumb | 0° | 242° |
| 2 | Index | 0° | 359° |
| 3 | Middle | 0° | 359° |
| 4 | Ring | 0° | 359° |
| 5 | Pinky | 0° | 359° |

These angles are commanded servo positions, not finger joint angles.

## Keyboard Controls

| Input | Function |
|---|---|
| 1–5 | Select individual servo |
| Left Arrow | Decrease angle by 40° |
| Right Arrow | Increase angle by 40° |
| + | Increase angle by 5° |
| - | Decrease angle by 5° |
| 0 | Open all fingers |
| 9 | Scan servo IDs 1–5 |
| r | Read current servo position |
| p | Ping selected servo |
| x | Release selected servo torque |
| g90 + Enter | Move selected servo to 90° |
| n | Assign a new servo ID |
| ? | Display control instructions |

## Sign Language Control

The following lowercase keys command predefined hand poses:

a, b, d, e, f, i, k, l, s, v, w, y

All five servo position targets are transmitted together using synchronized commands.

These poses are preliminary and may require further mechanical calibration.

## Servo ID Assignment

1. Disconnect servo power.
2. Connect only the servo being configured.
3. Restore power.
4. Select its existing ID.
5. Press p to verify communication.
6. Press n.
7. Enter the desired new ID.
8. Press uppercase Y to confirm.
9. Cycle servo power.
10. Press 9 to verify the new ID.

## Motion Parameters

| Parameter | Value |
|---|---|
| Servo speed | 3000 |
| Servo acceleration | 10 |
| Coarse adjustment | Approximately 40° |
| Fine adjustment | Approximately 5° |
| Encoder resolution | 4096 ticks/revolution |

## Safety & Troubleshooting

- Disconnect servo power before changing wiring.
- Verify servo IDs before commanding hand poses.
- Avoid assigning duplicate servo IDs.
- Calibrate mechanical travel before attaching tendons.
- Do not force fingers beyond their mechanical limits.
- Ensure the power supply supports simultaneous servo movement.
- Press 9 to check communication if a servo does not respond.
