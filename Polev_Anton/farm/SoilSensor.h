#pragma once
#include <Arduino.h>

class SoilSensor {
  uint8_t input_pin;

public:
  explicit SoilSensor(uint8_t sensor_pin) : input_pin(sensor_pin) {}

  void begin() const {
    pinMode(input_pin, INPUT);
  }

  uint16_t read() const {
    return analogRead(input_pin);
  }
};
