#pragma once
#include "DigitalOutput.h"

class AirHeater : public DigitalOutput {
public:
  explicit AirHeater(uint8_t pin) : DigitalOutput(pin, "Нагреватель") {}
};
