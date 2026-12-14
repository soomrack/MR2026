#ifndef led_H
#define led_H

#include <Arduino.h>

class LED {                                                
private:
  uint8_t pin;                                                                                                      
public:
  LED(uint8_t pin) : pin(pin){pinMode(pin, OUTPUT);}       
  void on(); 
  void off();                                         
};


#endif