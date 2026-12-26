#include "DistanceScanner.h"

#include "Config.h"
#include "UltrasonicSensor.h"

DistanceScanner::DistanceScanner(UltrasonicSensor& sensor) : sensor_(sensor) {}

void DistanceScanner::begin() {
  servo_.attach(config::kServoPin);
  center();
}

void DistanceScanner::lookRight() {
  servo_.write(config::kServoRightAngle);
}

void DistanceScanner::lookLeft() {
  servo_.write(config::kServoLeftAngle);
}

void DistanceScanner::center() {
  servo_.write(config::kServoCenterAngle);
}

uint16_t DistanceScanner::measureDistanceCm() {
  return sensor_.readDistanceCm();
}
