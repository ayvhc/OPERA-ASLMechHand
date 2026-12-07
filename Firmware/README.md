# Five STS3215 servos on an ESP32
Extract this folder, open it in VS Code (PlatformIO IDE), and click esp32dev > General > Upload and Monitor. Laptop monitor speed is 115200. The servo bus is 1000000 baud.

Use your working setup: ESP32 TX2 (GPIO17) to adapter TX, RX2 (GPIO16) to adapter RX, and GND to GND. Set both jumpers to A. USB powers the ESP32. The servo pack connects to the adapter. Disconnect servo power before changing cables.

## Set IDs once
Keep your working servo as ID 1. For each other factory-ID-1 servo:
1. Power off the adapter, connect only the servo being configured, then restore servo power.
2. Press 1 to select its current ID. Press p to check that it replies.
3. Press i, then its desired ID (2, 3, 4, or 5). Check the prompt and press uppercase Y. Two servos with the same ID can both accept a change, so physically isolate the servo first.
4. Cycle servo power and press s. Confirm only the new ID replies before labeling the servo. The ESP32 can stay connected to USB.
5. Repeat with the next servo, starting by pressing 1 again. If a servo already has another ID in the 1-5 range, press s to find it and select that ID before reassignment.

## Control
With power disconnected, cable adapter -> servo 1 -> servo 2 -> servo 3 -> servo 4 -> servo 5. Restore power and press s to check IDs 1-5. Cable order is arbitrary.

Press 1 through 5 to select a servo. Selection does not move it. Press + or - once to jog about 5 degrees, r to read encoder position, p to ping, or f to release the selected servo. To send an absolute target, type a90 and press Enter (whole angles 0-359). Position uses the servo encoder zero. Check usable travel on each finger before attaching tendons. The program only commands motion on +/- or a completed angle and rejects motion if position mode cannot be confirmed.

Example: press 3, then + to jog servo 3. Press 4, then r to read servo 4. The previous servo keeps its last commanded state.

The adapter is rated at 5 A total. Check simultaneous load current and battery capability before moving five loaded fingers together.
