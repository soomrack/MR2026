#ifndef air_H
#define air_H

#include <Arduino.h>
#include <iarduino_DHT.h>

class Air {                                                
private:
  iarduino_DHT sensor;
  uint8_t humidity;
  uint8_t temperature;                                                                                                     
public:
  Air(uint8_t pin) : sensor(pin) {
   humidity = 0;
   temperature = 0;
  };       
  bool read();
  float get_humidity();
  float get_temperature();                                          
};


#endif