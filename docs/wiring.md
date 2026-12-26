# Wiring

This connection plan is reconstructed from the pin assignments in the original Arduino sketch. It is a documentation baseline, not a photograph or a verified inspection of the physical prototype. Confirm the labels on your particular L298N board and the actual wiring before applying power.

## Signal connections

| Module | Module pin / signal | Arduino Uno pin | Notes |
| --- | --- | --- | --- |
| L298N | IN1 (left motor forward) | D7 | Direction input |
| L298N | IN2 (left motor backward) | D6 | Direction input |
| L298N | IN3 (right motor forward) | D4 | Direction input |
| L298N | IN4 (right motor backward) | D5 | Direction input |
| L298N | ENA / ENB | Enable jumpers | Assumed enabled for full-speed operation; PWM speed control is not implemented |
| HC-SR04 | TRIG | A1 | Trigger output |
| HC-SR04 | ECHO | A0 | Echo input |
| Servo | Signal | D10 | Servo control signal |
| All modules | GND | Common GND | Grounds must share a common reference |

Connect the two DC motors to the L298N output terminals (OUT1/OUT2 and OUT3/OUT4). Which physical wheel is left or right depends on motor orientation and wiring; verify this with the chassis lifted before floor testing.

## Connection overview

```mermaid
flowchart LR
    UNO[Arduino Uno]
    DRIVER[L298N driver]
    LEFT[Left DC motor]
    RIGHT[Right DC motor]
    SONAR[HC-SR04]
    SERVO[Servo motor]
    SUPPLY[Motor power source]

    UNO -- D7 / D6 --> DRIVER
    UNO -- D4 / D5 --> DRIVER
    DRIVER --> LEFT
    DRIVER --> RIGHT
    UNO -- A1 TRIG / A0 ECHO --> SONAR
    UNO -- D10 signal --> SERVO
    SUPPLY --> DRIVER
    UNO --- GND((Common GND))
    DRIVER --- GND
    SONAR --- GND
    SERVO --- GND
```

## Power and safety notes

- Do not power the DC motors from an Arduino GPIO pin or the Arduino 5 V output.
- Use a motor supply compatible with the motors and the L298N module. The exact voltage and current cannot be specified without the motor and battery ratings.
- Connect Arduino, driver, sensor, and servo grounds to a common ground.
- Check the L298N board's regulator and jumper arrangement before connecting its 5 V terminal. Board variants differ.
- Check the servo's current requirements. A separate regulated servo supply may be needed; share ground with the Arduino.
- Lift the wheels clear of the surface for the first direction test. Stop immediately if a motor direction is reversed or a driver becomes hot.

## Physical diagram and photo

A verified photo or Fritzing-style diagram of the actual assembled robot has not yet been added. Add it as `media/wiring-diagram.png` after confirming the physical connections. Do not use this inferred map as a substitute for checking the real build.
