#include "UltrasonicSensor.h"

#include "Config.h"

UltrasonicSensor::UltrasonicSensor()
    : sonar_(config::kUltrasonicTriggerPin, config::kUltrasonicEchoPin,
             config::kMaximumDistanceCm) {}

uint16_t UltrasonicSensor::readDistanceCm() {
  const unsigned int measuredDistance = sonar_.ping_cm();

  // NewPing returns 0 when no echo is received. Treat it as out-of-range.
  // This fallback is convenient for this simple robot, but is not a
  // guarantee that the path is clear.
  return measuredDistance == 0 ? config::kMaximumDistanceCm
                               : measuredDistance;
}
