# Firmware architecture

## Design goals

The firmware is deliberately small. Each module has one clear responsibility, hardware-specific values live in one configuration header, and the navigation sequence is coordinated by a non-blocking state machine.

This is not a general robotics framework. The structure is sized for one Arduino-based obstacle-avoidance robot.

## Module responsibilities

| Module | Responsibility | Depends on |
| --- | --- | --- |
| `MotorController` | Configure L298N inputs and issue stop, forward, reverse, and pivot commands | Arduino GPIO, `Config.h` |
| `UltrasonicSensor` | Read HC-SR04 distance values through NewPing | NewPing, `Config.h` |
| `DistanceScanner` | Move the servo to right, left, and center positions; request a distance measurement | Servo, `UltrasonicSensor` |
| `ObstacleAvoidanceController` | Run the navigation state machine and coordinate the other modules | The three modules above |
| `main.cpp` | Construct the objects and connect Arduino `setup()` / `loop()` to the controller | All modules |

## Runtime flow

```mermaid
flowchart TD
    A[Start / setup] --> B[Drive forward]
    B --> C{Distance <= threshold?}
    C -- No --> B
    C -- Yes --> D[Stop]
    D --> E[Reverse briefly]
    E --> F[Scan right]
    F --> G[Scan left]
    G --> H[Center sensor]
    H --> I{Which side is clearer?}
    I -- Right >= Left --> J[Pivot right]
    I -- Left > Right --> K[Pivot left]
    J --> L[Stop and resume]
    K --> L
    L --> B
```

## Timing model

The controller uses `millis()` to measure elapsed time. Each call to `update()` advances at most the current state; it does not wait inside a long `delay()`.

The configured timings and angles are centralized in `include/Config.h`. They are starting values inherited from the original behavior and must be calibrated on the actual robot.

## Important behavior and limitations

- A no-echo reading from NewPing is mapped to the configured maximum range (200 cm). It is treated as out-of-range, not as a verified clear path.
- The robot compares one right-side and one left-side reading. It does not average multiple readings or build a map.
- Motor direction is controlled by digital inputs. There is no closed-loop speed control or encoder feedback.
- Pivot and reverse durations are open-loop timings, so turning angle and travel distance vary with battery level, motor differences, and floor friction.
- The controller assumes the servo has settled by the time the scan state measures distance.
