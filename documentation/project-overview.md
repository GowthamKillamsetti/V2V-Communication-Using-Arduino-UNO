# Project Overview 

## Vehicle-to-Vehicle (V2V) Communication Using Arduino

### 1. Introduction

Vehicle-to-Vehicle (V2V) communication enables vehicles to exchange information wirelessly to improve coordination and road safety.

This project implements a small-scale V2V communication prototype using two four-wheel robotic vehicles.

### 2. Project Objective

To develop a wireless communication system between two robotic vehicles, where a leader vehicle shares its status with a follower vehicle to support coordinated movement.

### 3. System Architecture

The project consists of two vehicles:

**Leader Vehicle**
- Uses an ultrasonic sensor to detect obstacles.
- Processes obstacle information using Arduino Uno.
- Transmits vehicle status through an HC-05 Bluetooth module.

**Follower Vehicle**
- Receives the leader's status through an HC-05 Bluetooth module.
- Measures the distance to the vehicle ahead using an ultrasonic sensor.
- Adjusts its speed or stops based on the received status and measured distance.

### 4. Technologies Used

- Arduino Uno
- HC-05 Bluetooth communication
- HC-SR04 ultrasonic sensing
- L298N motor driver
- DC geared motors
- Embedded C/C++ programming

### 5. Expected Outcome

A two-vehicle robotic prototype demonstrating wireless status communication and distance-based movement coordination.

### 6. Project Scope

This is an educational prototype demonstrating basic V2V communication principles. It is not a production-ready automotive safety system.

### 7. System Architecture
<img width="984" height="1790" alt="image" src="https://github.com/user-attachments/assets/12d94c71-845e-4cff-8281-a4cb9b4dd4c1" />

