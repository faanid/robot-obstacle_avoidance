#include "MotorController.h"

#include <Arduino.h>

#include "Config.h"

void MotorController::begin() {
  pinMode(config::kLeftMotorForwardPin, OUTPUT);
  pinMode(config::kLeftMotorBackwardPin, OUTPUT);
  pinMode(config::kRightMotorForwardPin, OUTPUT);
  pinMode(config::kRightMotorBackwardPin, OUTPUT);

  stop();
}

void MotorController::setMotorOutputs(bool leftForward, bool leftBackward,
                                      bool rightForward, bool rightBackward) {
  digitalWrite(config::kLeftMotorForwardPin, leftForward ? HIGH : LOW);
  digitalWrite(config::kLeftMotorBackwardPin, leftBackward ? HIGH : LOW);
  digitalWrite(config::kRightMotorForwardPin, rightForward ? HIGH : LOW);
  digitalWrite(config::kRightMotorBackwardPin, rightBackward ? HIGH : LOW);
}

void MotorController::stop() {
  setMotorOutputs(false, false, false, false);
}

void MotorController::moveForward() {
  setMotorOutputs(true, false, true, false);
}

void MotorController::moveBackward() {
  setMotorOutputs(false, true, false, true);
}

void MotorController::pivotLeft() {
  setMotorOutputs(false, true, true, false);
}

void MotorController::pivotRight() {
  setMotorOutputs(true, false, false, true);
}
