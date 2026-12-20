#ifndef climat_H
#define climat_H

#include <Arduino.h>

struct Climat {                                                
private:
                                                                                                       
public:
  float temp_max;                                             
  float temp_min;                                                
  float humid_max;                                              
  float humid_min;                                               
  float light_on_level;                                        
  float light_off_level;                                       
  uint32_t watering_time;                                        
  uint32_t soaking_time;                                        
  uint8_t soil_dry_level;
  uint32_t ventilation_start1;
  uint32_t ventilation_end1;
  uint32_t ventilation_start2;
  uint32_t ventilation_end2;                                        
};


#endif
