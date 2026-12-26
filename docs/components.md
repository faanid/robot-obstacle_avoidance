# Hardware and components

The list below reflects the components required by the firmware and the original project description. Exact part numbers and electrical ratings should be recorded from the physical parts before operation.

| Component | Role | Firmware interface | Notes |
| --- | --- | --- | --- |
| Arduino Uno-compatible board | Main controller | Arduino framework / GPIO | PlatformIO target is currently `uno` |
| HC-SR04 ultrasonic module | Measures obstacle distance | Trigger A1, Echo A0 via NewPing | Configured maximum range: 200 cm |
| Hobby servo | Rotates the ultrasonic sensor | Signal D10 via Servo library | Scan positions: 50°, 115°, 170° |
| L298N dual H-bridge | Drives two DC motors | IN1–IN4 on D7, D6, D4, D5 | Enable jumpers are assumed installed |
| Two DC geared motors | Drive the chassis | L298N outputs | Motor voltage/current ratings not recorded |
| Motor battery / supply | Powers the motors | L298N power input | Select based on motor and driver ratings |
| Chassis and wheels | Mechanical platform | — | Verify wheel orientation and clearance |

## Software dependencies

- **Arduino framework** — provides GPIO, timing, and the board runtime.
- **Servo** — Arduino servo-control library, provided by the selected Arduino platform.
- **NewPing** — third-party library used for HC-SR04 distance measurement and timeout handling.

PlatformIO resolves NewPing from the dependency declared in `platformio.ini`. Third-party libraries retain their own licenses and attribution; see [Attribution](attribution.md).

## Before first power-on

1. Confirm the exact Arduino board model and the selected PlatformIO environment.
2. Confirm the motor supply voltage and current against the motor and driver specifications.
3. Confirm common ground between the controller and motor driver.
4. Verify the L298N input labels and enable jumpers.
5. Test motor direction with the wheels lifted.
6. Confirm the servo does not bind mechanically at the configured scan angles.
