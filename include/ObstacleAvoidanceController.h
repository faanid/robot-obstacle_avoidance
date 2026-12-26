#pragma once

#include <stdint.h>

class DistanceScanner;
class MotorController;
class UltrasonicSensor;

class ObstacleAvoidanceController {
 public:
  ObstacleAvoidanceController(MotorController& motors,
                              UltrasonicSensor& sensor,
                              DistanceScanner& scanner);

  void begin();
  void update();

 private:
  enum class State : uint8_t {
    kDriving,
    kStopping,
    kReversing,
    kScanningRight,
    kScanningLeft,
    kCentering,
    kTurning
  };

  void changeState(State nextState, unsigned long now);
  bool hasElapsed(unsigned long now, uint16_t duration) const;

  MotorController& motors_;
  UltrasonicSensor& sensor_;
  DistanceScanner& scanner_;

  State state_;
  unsigned long stateStartedAt_;
  unsigned long lastSensorReadAt_;
  uint16_t rightDistanceCm_;
  uint16_t leftDistanceCm_;
};
