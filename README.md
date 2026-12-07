# OPERA — Sign Language Robotic Hand

<p align="center">
  A tendon-driven robotic hand designed for sign language articulation.
</p>

<p align="center">
  <img src="Media/robotic-hand-front.png" height="230">
  <img src="Media/robotic-hand-rear.png" height="230">
</p>

## Project Overview

OPERA is a tendon-driven robotic hand designed to reproduce sign language gestures through custom mechanical design, independently actuated fingers, and embedded control systems.

## Mechanical Design

- Custom 3D-printed fingers, palm, and forearm
- Tendon-driven finger actuation
- Integrated servo mounting and tendon routing
- Modular mechanical architecture
- Iterative prototyping and design optimization

## Electronics & Control

- ESP32 microcontroller
- STS3215 serial bus servos
- Independent finger position control
- Preprogrammed sign language gestures
- Real-time keyboard control

## Design Evolution

| Component | Design Iterations |
|---|---|
| Fingers | V1 – V3 |
| Palm | V1 – V5 |
| Forearm | V4 – V5 |

## Repository Structure

| Folder | Contents |
|---|---|
| [CAD](./CAD) | SolidWorks models and design iterations |
| [Firmware](./Firmware) | ESP32 source code and configuration |
| [Media](./Media) | CAD renders and project visuals |

## Development Tools

- SolidWorks
- PlatformIO
- C++
- ESP32
- FDM 3D Printing
