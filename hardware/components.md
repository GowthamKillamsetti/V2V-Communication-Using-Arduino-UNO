# Hardware Components

The V2V Communication project uses two Arduino-based robotic vehicles that communicate through Bluetooth modules.

## Components Required

| Component | Quantity | Purpose |
|---|---:|---|
| Arduino Uno | 2 | Main microcontroller for both vehicles |
| HC-05 Bluetooth module | 2 | Wireless communication between vehicles |
| HC-SR04 Ultrasonic sensor | 2 | Distance measurement and obstacle detection |
| L298N Motor driver | 2 | Controls DC motor direction and speed |
| DC geared motors | 8 | Vehicle movement |
| Robot chassis | 2 | Mechanical structure of vehicles |
| Wheels | 8 | Vehicle movement |
| Battery | 2 sets | Power supply |
| Jumper wires | As required | Electrical connections |

## Additional Components

- Voltage divider resistors for HC-05 RX protection.
- Connecting wires and mounting accessories.

## System Configuration

- **Leader vehicle:** Detects obstacles and transmits its status.
- **Follower vehicle:** Receives leader status and adjusts its movement based on the measured distance.
