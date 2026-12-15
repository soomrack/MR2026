#ifndef timesheet_H
#define timesheet_H

#include <Arduino.h>

class Time {
public:
  uint32_t time = 0; 
  bool night = true; 

  void timer();

private:
  uint32_t last_update = 0; 
};

#endif
