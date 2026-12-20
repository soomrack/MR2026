#pragma once
#include <Arduino.h>

class LightSensor {
  uint8_t input_pin;

public:
  explicit LightSensor(uint8_t sensor_pin) : input_pin(sensor_pin) {}

  void begin() const {
    pinMode(input_pin, INPUT);
  }

  float read() const {
    // Усредняем отсчёты, чтобы сгладить небольшие скачки.
    const uint16_t sample_count = 250;
    uint32_t sample_sum = 0;

    for (uint16_t sample_index = 0; sample_index < sample_count; ++sample_index) {
      sample_sum += analogRead(input_pin);
    }

    return static_cast<float>(sample_sum) / sample_count;
  }
};
