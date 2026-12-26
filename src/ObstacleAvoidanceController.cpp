#include "ObstacleAvoidanceController.h"

#include <Arduino.h>

#include "Config.h"
#include "DistanceScanner.h"
#include "MotorController.h"
#include "UltrasonicSensor.h"

ObstacleAvoidanceController::ObstacleAvoidanceController(
    MotorController& motors, UltrasonicSensor& sensor,
    DistanceScanner& scanner)
    : motors_(motors),
      sensor_(sensor),
      scanner_(scanner),
      state_(State::kDriving),
      stateStartedAt_(0),
      lastSensorReadAt_(0),
      rightDistanceCm_(0),
      leftDistanceCm_(0) {}

void ObstacleAvoidanceController::begin() {
  motors_.begin();
  scanner_.begin();

  const unsigned long now = millis();
  stateStartedAt_ = now;
  lastSensorReadAt_ = now;
  state_ = State::kDriving;
}

void ObstacleAvoidanceController::changeState(State nextState,
                                               unsigned long now) {
  state_ = nextState;
  stateStartedAt_ = now;
}

bool ObstacleAvoidanceController::hasElapsed(unsigned long now,
                                             uint16_t duration) const {
  // Unsigned subtraction remains safe when millis() wraps around.
  return static_cast<unsigned long>(now - stateStartedAt_) >= duration;
}

void ObstacleAvoidanceController::update() {
  const unsigned long now = millis();

  switch (state_) {
    case State::kDriving:
      if (static_cast<unsigned long>(now - lastSensorReadAt_) >=
          config::kSensorIntervalMs) {
        lastSensorReadAt_ = now;

        if (sensor_.readDistanceCm() <= config::kObstacleThresholdCm) {
          motors_.stop();
          changeState(State::kStopping, now);
        } else {
          motors_.moveForward();
        }
      }
      break;

    case State::kStopping:
      if (hasElapsed(now, config::kStopDurationMs)) {
        motors_.moveBackward();
        changeState(State::kReversing, now);
      }
      break;

    case State::kReversing:
      if (hasElapsed(now, config::kReverseDurationMs)) {
        motors_.stop();
        scanner_.lookRight();
        changeState(State::kScanningRight, now);
      }
      break;

    case State::kScanningRight:
      if (hasElapsed(now, config::kScanSettleMs)) {
        rightDistanceCm_ = scanner_.measureDistanceCm();
        scanner_.lookLeft();
        changeState(State::kScanningLeft, now);
      }
      break;

    case State::kScanningLeft:
      if (hasElapsed(now, config::kScanSettleMs)) {
        leftDistanceCm_ = scanner_.measureDistanceCm();
        scanner_.center();
        changeState(State::kCentering, now);
      }
      break;

    case State::kCentering:
      if (hasElapsed(now, config::kCenterSettleMs)) {
        if (rightDistanceCm_ >= leftDistanceCm_) {
          motors_.pivotRight();
        } else {
          motors_.pivotLeft();
        }
        changeState(State::kTurning, now);
      }
      break;

    case State::kTurning:
      if (hasElapsed(now, config::kTurnDurationMs)) {
        motors_.stop();
        lastSensorReadAt_ = now;
        changeState(State::kDriving, now);
      }
      break;
  }
}
