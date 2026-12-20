#pragma once
#include <Arduino.h>

class DigitalOutput {
  uint8_t output_pin;
  const char* output_name;
  bool on_requested = false;
  bool output_on = false;
  bool changed = false;

protected:
  DigitalOutput(uint8_t pin, const char* name) : output_pin(pin), output_name(name) {}

public:
  void begin() const {
    digitalWrite(output_pin, LOW);
    pinMode(output_pin, OUTPUT);
  }

  bool is_on() const {
    return output_on;
  }

  void request_on() {
    on_requested = true;
  }

  void apply() {
    changed = output_on != on_requested;
    output_on = on_requested;
    digitalWrite(output_pin, output_on ? HIGH : LOW);
    // Новый проход снова начнётся без запроса на включение.
    on_requested = false;
  }

  void print_status() const {
    Serial.print(F(". "));
    Serial.print(output_name);
    if (is_on()) {
      Serial.print(changed ? F(" включён") : F(" остаётся включён"));
    } else {
      Serial.print(F(" выключен"));
    }
  }
};
