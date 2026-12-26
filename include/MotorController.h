#pragma once

class MotorController {
 public:
  void begin();

  void stop();
  void moveForward();
  void moveBackward();
  void pivotLeft();
  void pivotRight();

 private:
  void setMotorOutputs(bool leftForward, bool leftBackward,
                       bool rightForward, bool rightBackward);
};
