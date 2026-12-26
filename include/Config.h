#pragma once

#include <Arduino.h>

namespace config {

// Motor driver input pins (L298N).
constexpr uint8_t kLeftMotorForwardPin = 7;
constexpr uint8_t kLeftMotorBackwardPin = 6;
constexpr uint8_t kRightMotorForwardPin = 4;
constexpr uint8_t kRightMotorBackwardPin = 5;

// Ultrasonic sensor pins.
constexpr uint8_t kUltrasonicTriggerPin = A1;
constexpr uint8_t kUltrasonicEchoPin = A0;
constexpr uint16_t kMaximumDistanceCm = 200;

// Servo signal and scan positions.
constexpr uint8_t kServoPin = 10;
constexpr uint8_t kServoRightAngle = 50;
constexpr uint8_t kServoCenterAngle = 115;
constexpr uint8_t kServoLeftAngle = 170;

// Navigation tuning parameters.
constexpr uint16_t kObstacleThresholdCm = 20;
constexpr uint16_t kSensorIntervalMs = 60;
constexpr uint16_t kStopDurationMs = 150;
constexpr uint16_t kReverseDurationMs = 350;
constexpr uint16_t kScanSettleMs = 350;
constexpr uint16_t kCenterSettleMs = 250;
constexpr uint16_t kTurnDurationMs = 450;

}  // namespace config
