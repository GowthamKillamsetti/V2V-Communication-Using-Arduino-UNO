# Testing and Results

## 1. Testing Overview

The V2V robotic vehicle prototype was developed and tested through multiple practical sessions. The testing covered individual hardware modules, Bluetooth communication, obstacle detection and coordinated vehicle movement.

### Testing Duration

The prototype was tested over five days during the Dussehra break, with approximately three hours of practical work per day. Testing involved hardware verification, sensor calibration, Bluetooth communication and integrated vehicle operation.

## 2. Completed Tests

| Test | Description | Status |
|---|---|---|
| Motor test | Verified forward, reverse and stopping operations on both vehicles | Completed |
| Ultrasonic test | Verified distance measurement using HC-SR04 | Completed |
| Obstacle detection | Verified obstacle detection by the leader vehicle | Completed |
| Obstacle avoidance | Verified the leader vehicle's obstacle-avoidance movement | Completed |
| Bluetooth test | Verified wireless communication using HC-05 modules | Completed |
| V2V response | Verified leader-to-follower communication and follower speed reduction | Completed |

## 3. Observations

- Both robotic vehicles were assembled and their motor operations were tested.
- The leader vehicle successfully detected obstacles using ultrasonic sensing.
- HC-05 modules successfully exchanged wireless messages.
- The follower vehicle responded to leader communication by reducing its speed.
- Subsequent code modifications introduced communication and integration issues that require further debugging.

## 4. Future Improvements

- Improve Bluetooth connection reliability during startup.
- Refine distance-based speed control.
- Improve power management and motor performance.
- Repeat integrated testing after software modifications.
