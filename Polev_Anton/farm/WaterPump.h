#pragma once
#include "DigitalOutput.h"

class WaterPump : public DigitalOutput {
public:
  explicit WaterPump(uint8_t pin) : DigitalOutput(pin, "Насос") {}
};
