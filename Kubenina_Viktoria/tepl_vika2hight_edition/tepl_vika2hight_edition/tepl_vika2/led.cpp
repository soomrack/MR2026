#include "led.h"
void LED::on(){
  digitalWrite(pin, HIGH);
};
void LED::off(){
  digitalWrite(pin, LOW);
};