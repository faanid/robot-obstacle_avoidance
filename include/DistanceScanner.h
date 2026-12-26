#pragma once

#include <Servo.h>

#include <stdint.h>

class UltrasonicSensor;

class DistanceScanner {
 public:
  explicit DistanceScanner(UltrasonicSensor& sensor);

  void begin();
  void lookRight();
  void lookLeft();
  void center();
  uint16_t measureDistanceCm();

 private:
  Servo servo_;
  UltrasonicSensor& sensor_;
};
