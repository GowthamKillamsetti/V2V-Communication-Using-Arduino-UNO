# Vehicle-to-Vehicle (V2V) Communication Using Arduino

An Arduino-based robotic prototype demonstrating wireless communication and coordinated movement between two four-wheel vehicles using Bluetooth and ultrasonic sensors.

## Project Overview

This project consists of two robotic vehicles:

- **Leader Vehicle:** Detects obstacles using an ultrasonic sensor and transmits its status wirelessly.
- **Follower Vehicle:** Receives the leader's status and adjusts its movement based on the communication status and measured distance.

## Technical Specifications

| Parameter | Specification |
|---|---|
| Microcontroller | Arduino Uno |
| Wireless Communication | HC-05 Bluetooth |
| Obstacle Detection | HC-SR04 Ultrasonic Sensor |
| Motor Driver | L298N |
| Programming Language | Embedded C/C++ |
| Communication Architecture | Leader–Follower V2V |
| Motor Control | PWM-based speed control |

## Key Features

- Wireless communication using HC-05 Bluetooth modules.
- Ultrasonic obstacle detection.
- Distance-based speed control.
- Coordinated leader-follower vehicle movement.
- PWM-based DC motor speed control.

## Hardware Components

- 2 × Arduino Uno
- 2 × HC-05 Bluetooth modules
- 2 × HC-SR04 ultrasonic sensors
- 2 × L298N motor drivers
- 8 × DC geared motors
- 8 × Wheels
- 2 × Four-wheel robot chassis
- Battery supplies and connecting wires

## Technologies

- Embedded C/C++
- Arduino IDE
- Bluetooth communication
- Ultrasonic sensing
- Motor control

## Repository Structure

V2V-Communication-Using-Arduino/
│
├── README.md
│
├── codes/
│   ├── leader/
│   │   └── leader.ino
│   │
│   └── follower/
│       └── follower.ino
│
├── hardware/
│   ├── components.md
│   └── connections.md
│
├── documentation/
│   ├── project-overview.md
│   └── images/
│
└── testing/
    ├── test-results.md
    └── images/
## Project Status

Hardware assembly and software development are part of this project. The complete V2V communication and coordinated movement system is being developed and tested.

## Learning Outcomes

- Arduino-based embedded system development.
- Bluetooth serial communication.
- Ultrasonic distance measurement.
- DC motor direction and speed control.
- Basic feedback control concepts.
- Integration and testing of robotic systems.

## Disclaimer

This is an academic prototype developed for educational and experimental purposes. It is not intended for use in real vehicles or public-road safety applications.
## Project Gallery

### Leader Vehicle
![Leader Vehicle](documentation/images/leader-vehicle.png)

### Follower Vehicle
![Follower Vehicle](documentation/images/follower-vehicle.png)

### Both Vehicles
![Both Vehicles](documentation/images/both-vehicles.jpg)
