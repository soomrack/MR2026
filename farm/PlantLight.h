#pragma once
#include "DigitalOutput.h"

class PlantLight : public DigitalOutput {
public:
  explicit PlantLight(uint8_t pin) : DigitalOutput(pin, "Свет фитолампы") {}
};
