#include "FarmController.h"

const ClimateSettings climate_settings;
AirSensor air_sensor;
LightSensor light_sensor(A0);
SoilSensor soil_sensor(A1);

// Светодиоды показывают команды четырём устройствам.
WaterPump water_pump(2);
PlantLight plant_light(5);
VentFan fans[5] = {
  VentFan(3),
  VentFan(6),
  VentFan(7),
  VentFan(8),
  VentFan(9)
};
AirHeater heaters[5] = {
  AirHeater(4),
  AirHeater(10),
  AirHeater(11),
  AirHeater(12),
  AirHeater(13)
};

FarmController farm_controller(climate_settings, air_sensor, light_sensor, soil_sensor, water_pump, vent_fan, air_heater, plant_light);

void setup() {
  farm_controller.begin();
}

void loop() {
  farm_controller.update();
}
