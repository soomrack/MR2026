#include "Air.h"

bool Air::read() {
  if (sensor.read() == DHT_OK) {
    humidity = sensor.hum;
    temperature = sensor.tem;
    return true;
  }
  return false;
}
float Air::get_humidity(){
  return humidity;
};
float Air::get_temperature(){
  return temperature;
};