#pragma once
#include "DigitalOutput.h"

class VentFan : public DigitalOutput {
public:
  explicit VentFan(uint8_t pin) : DigitalOutput(pin, "Вентилятор") {}
};
