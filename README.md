# Autonomous Obstacle-Avoidance Robot

An Arduino-based mobile robot that detects nearby obstacles with an ultrasonic sensor, scans its surroundings with a servo-mounted sensor, and chooses a direction to turn.

> Refactoring in progress: this repository is being reorganized into small, maintainable Embedded C++ modules. The original implementation remains available in the `master` branch.

![Robot prototype](https://github.com/user-attachments/assets/95ac4a14-8fa2-4907-8056-60761695a003)

## Overview

The robot follows a simple reactive navigation loop:

1. Move forward while the path is clear.
2. Stop and briefly reverse when an obstacle is detected within the configured threshold.
3. Rotate the ultrasonic sensor to inspect the right and left directions.
4. Turn toward the side with the greater measured clearance.
5. Resume forward movement.

The controller uses a small `millis()`-driven state machine instead of long blocking delays. This keeps the main loop responsive and makes movement stages easier to understand and maintain.

## Hardware

| Component | Purpose |
| --- | --- |
| Arduino Uno-compatible board | Main controller |
| HC-SR04 ultrasonic sensor | Distance measurement |
| Hobby servo motor | Rotates the ultrasonic sensor |
| L298N dual H-bridge module | Drives two DC motors |
| Two DC geared motors and chassis | Robot movement |
| Suitable motor power source | Supplies the motors |

Exact motor, servo, and battery models depend on the physical prototype. See [Hardware and components](docs/components.md) before wiring or powering the robot.

## Pin mapping

The mapping below is based on the pins used by the original sketch. Check the actual board and wiring before powering the robot.

| Signal | Arduino pin |
| --- | --- |
| Left motor input 1 | D7 |
| Left motor input 2 | D6 |
| Right motor input 1 | D4 |
| Right motor input 2 | D5 |
| Servo signal | D10 |
| HC-SR04 Trigger | A1 |
| HC-SR04 Echo | A0 |

The wiring assumptions and a connection diagram are documented in [Wiring](docs/wiring.md).

## Architecture

The firmware is intentionally split into four small responsibilities:

- **MotorController** — translates movement commands into L298N input signals.
- **UltrasonicSensor** — owns distance measurement and the no-echo policy.
- **DistanceScanner** — positions the servo and reads the sensor at each scan angle.
- **ObstacleAvoidanceController** — coordinates the navigation state machine.

See [Architecture](docs/architecture.md) for the module relationships and state transitions.

## Build and upload

This project uses [PlatformIO](https://platformio.org/) with the Arduino framework.

### Requirements

- [VS Code](https://code.visualstudio.com/) with the PlatformIO IDE extension, or PlatformIO Core.
- An Arduino Uno-compatible board.
- USB data cable and the required hardware.

### Build

From the repository root:

```bash
pio run
```

### Upload

Connect the board and run:

```bash
pio run --target upload
```

If PlatformIO cannot identify the serial port, specify it in `platformio.ini` or pass it on the command line:

```bash
pio run --target upload --upload-port YOUR_PORT
```

### Serial monitor

```bash
pio device monitor
```

The current firmware does not require serial output for navigation. The monitor is available for future diagnostics.

## Media

The photograph above is the prototype image already associated with this repository. A new, verified wiring photograph and a short demonstration video should be added here when available:

- Wiring image: `media/wiring-diagram.png`
- Robot demonstration: `media/robot-demo.mp4`

Do not treat these filenames as existing assets; add the actual files before linking them. The text-based wiring diagram is available now in [docs/wiring.md](docs/wiring.md).

## Current limitations

- The L298N is controlled with direction signals only; motor speed is not currently regulated with PWM.
- The robot uses a fixed obstacle threshold and fixed movement timings that may need calibration for the actual chassis and floor.
- A zero ultrasonic echo is treated as the configured maximum range. This is a practical fallback, not proof that the path is clear.
- Navigation is reactive; it does not build a map or localize the robot.
- Hardware validation is still required after building and uploading the refactored firmware.

## License and attribution

The refactored project code is provided under the [MIT License](LICENSE). Third-party libraries retain their own licenses; see [Attribution](docs/attribution.md). The original branch is preserved and is not rewritten by this refactor.

## Project structure

```text
.
├── .github/workflows/platformio.yml
├── docs/
│   ├── architecture.md
│   ├── attribution.md
│   ├── components.md
│   └── wiring.md
├── include/
│   ├── Config.h
│   ├── DistanceScanner.h
│   ├── MotorController.h
│   ├── ObstacleAvoidanceController.h
│   └── UltrasonicSensor.h
├── media/
│   └── README.md
├── src/
│   ├── DistanceScanner.cpp
│   ├── MotorController.cpp
│   ├── ObstacleAvoidanceController.cpp
│   ├── UltrasonicSensor.cpp
│   └── main.cpp
├── .gitignore
├── LICENSE
└── platformio.ini
```
