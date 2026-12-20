#ifndef light_H
#define light_H

#include <Arduino.h>

class Light {                                                
private:
  uint8_t pin; 
  uint8_t light;                                                                                                     
public:
  Light(uint8_t pin) : pin(pin){pinMode(pin, INPUT);}       
  float get_light();                                          
};


#endif