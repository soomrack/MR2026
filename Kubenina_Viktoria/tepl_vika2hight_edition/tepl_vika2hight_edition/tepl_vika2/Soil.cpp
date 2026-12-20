#include "Soil.h"
float Soil::get_soil(){
  soil = analogRead(pin);
  return soil;
};