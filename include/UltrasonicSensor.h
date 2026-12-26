#pragma once

#include <NewPing.h>

#include <stdint.h>

class UltrasonicSensor {
 public:
  UltrasonicSensor();

  uint16_t readDistanceCm();

 private:
  NewPing sonar_;
};
