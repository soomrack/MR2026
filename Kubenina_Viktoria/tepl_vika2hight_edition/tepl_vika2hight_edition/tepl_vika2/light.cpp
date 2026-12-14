#include "light.h"
float Light::get_light(){
  light = 1024 - analogRead(pin);
  return light;
};