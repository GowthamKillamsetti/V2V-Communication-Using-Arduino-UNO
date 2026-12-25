# Hardware Connections

## 1. Arduino Uno to L298N Motor Driver

| Arduino Pin | L298N Pin |
|---|---|
| D5 | ENA |
| D6 | ENB |
| D7 | IN1 |
| D8 | IN2 |
| D9 | IN3 |
| D10 | IN4 |
| GND | GND |

## 2. HC-05 Bluetooth Module

| HC-05 Pin | Arduino Uno Pin |
|---|---|
| TXD | D2 |
| RXD | D3 (through voltage divider) |
| VCC | 5V |
| GND | GND |

SoftwareSerial configuration: `SoftwareSerial BT(2, 3);`

## 3. HC-SR04 Ultrasonic Sensor

| HC-SR04 Pin | Arduino Uno Pin |
|---|---|
| TRIG | A0 |
| ECHO | A1 |
| VCC | 5V |
| GND | GND |

## 4. Motor Connections

Each L298N motor driver controls four DC motors:

- Channel A: Two left-side motors connected in parallel.
- Channel B: Two right-side motors connected in parallel.

## 5. Power and Ground

- Each vehicle has its own power supply.
- Motors receive power through the L298N motor supply input.
- Arduino, sensor and motor driver grounds must be connected together.
- HC-05 RXD must receive a reduced-voltage signal from Arduino TX.

**Note:** The pin configuration above represents the current project wiring. Verify the physical connections before powering the system.
