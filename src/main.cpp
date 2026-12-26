#include "DistanceScanner.h"
#include "MotorController.h"
#include "ObstacleAvoidanceController.h"
#include "UltrasonicSensor.h"

namespace {
MotorController motors;
UltrasonicSensor ultrasonicSensor;
DistanceScanner distanceScanner(ultrasonicSensor);
ObstacleAvoidanceController robotController(motors, ultrasonicSensor,
                                            distanceScanner);
}  // namespace

void setup() {
  robotController.begin();
}

void loop() {
  robotController.update();
}
