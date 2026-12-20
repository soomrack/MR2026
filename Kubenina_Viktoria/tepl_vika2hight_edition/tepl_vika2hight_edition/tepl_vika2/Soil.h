#ifndef soil_H
#define soil_H

#include <Arduino.h>

class Soil {                                                
private:
  uint8_t pin; 
  uint8_t soil;                                                                                                     
public:
  Soil(uint8_t pin) : pin(pin){pinMode(pin, INPUT);}       
  float get_soil();                                          
};


#endif
