#include "Temp_Humid.h"     //Class for air temperature and humidity sensor
#include "Light.h"          //Class for light sensor
#include "SoilMoisture.h"   //Class for soil moisture sensor
#include "Pump.h"           //Class for water pump
#include "Fan.h"            //Class for ventilation fan
#include "Heater.h"         //Class for heater
#include "GrowLight.h"      //Class for grow light
#include "Greenhouse.h"     //Class for boundary conditions of all scenarios

AHT21 TH_sensor;            //Creating sensors objects
LightSensor Light_S(A0);
SoilSensor soil(A1);

Pump water_pump(2);         //Creating actuators objects
Fan fan(3);
Heater heater(4);
GrowLight grow_light(5);

Greenhouse greenhouse;      //Creating object with boundary conditions for all scenarios

// Time simulation settings. A full day lasts 20 seconds for a fast demonstration
const uint32_t DAY_TIME = 10000;      //Day duration in milliseconds
const uint32_t NIGHT_TIME = 10000;    //Night duration in milliseconds

void setup() {
  TH_sensor.INIT();         //Initialization for temperature and humidity sensor
  Serial.begin(9600);       //Initializing serial monitor and setting up speed to 9600 baud

}

void loop() {
  #ifdef DEBUG
    Serial.print("Temperature: ");
    Serial.print(TH_sensor.get_temperature());
    Serial.print(" Humidity: ");
    Serial.print(TH_sensor.get_humidity());
    Serial.print(" Day: ");
    Serial.println(is_daytime());
  #endif

  control_heater(TH_sensor, heater);              //Heater control scenario
  control_fan(TH_sensor, fan);                    //Fan control scenario
  control_irrigation(soil, water_pump);           //Irrigation scenario
  control_lighting(Light_S, grow_light);          //Lighting scenario

}


// Returns true during the day and false during the night of the simulated day
bool is_daytime() {
  uint32_t time_in_cycle = millis() % (DAY_TIME + NIGHT_TIME);
  return time_in_cycle < DAY_TIME;
}


// Heater control scenario:
// high temperature or low humidity turns the heater off
// low temperature or high humidity turns the heater on

void control_heater(AHT21& TH_sensor, Heater& heater) {
  float temperature = TH_sensor.get_temperature();
  float humidity = TH_sensor.get_humidity();

  bool overheating = temperature >= greenhouse.get_temp_high();
  bool cold = temperature <= greenhouse.get_temp_low();
  bool humid_air = humidity >= greenhouse.get_humid_high();
  bool dry_air = humidity <= greenhouse.get_humid_low();

  //Overheating has the highest priority: the heater always turns off
  if (overheating) {
    heater.off();
    return;
  }
  //Cold has priority over air humidity: the heater turns on
  if (cold) {
    heater.on();
    return;
  }
  //Air humidity rules apply only when the temperature is normal
  if (humid_air) {
    heater.on();
  } else if (dry_air) {
    heater.off();
  }
}


// Fan control scenario:
// high temperature or high humidity turns the fan on
// low humidity turns the fan off

void control_fan(AHT21& TH_sensor, Fan& fan) {
  float temperature = TH_sensor.get_temperature();
  float humidity = TH_sensor.get_humidity();

  bool overheating = temperature >= greenhouse.get_temp_high();
  bool humid_air = humidity >= greenhouse.get_humid_high();
  bool dry_air = humidity <= greenhouse.get_humid_low();

  //Overheating has the highest priority: the fan always turns on
  if (overheating) {
    fan.on();
    return;
  }
  //Air humidity rules apply only when the temperature is normal
  if (humid_air) {
    fan.on();
  } else if (dry_air) {
    fan.off();
  }
}


// Irrigation scenario:
// dry soil turns the pump on for watering time
// after watering the soil rests for soaking time before the next check
// normal or wet soil keeps the pump off

void control_irrigation(SoilSensor& soil, Pump& water_pump) {
  const uint8_t CHECK_SOIL = 0;         // State for checking soil moisture
  const uint8_t WATERING = 1;           // State for watering
  const uint8_t SOAKING = 2;            // State for waiting for water to soak in

  static uint8_t state = CHECK_SOIL;    // Current state of the irrigation scenario
  static uint32_t timer = 0;            // State start time in milliseconds

  switch (state) {
    case CHECK_SOIL:
      if (soil.get_moisture_level() <= greenhouse.get_soil_dry_level()) {
        water_pump.on();
        timer = millis();
        state = WATERING;
      }
      break;
    case WATERING:
      if (millis() - timer >= greenhouse.get_watering_time()) {
        water_pump.off();
        timer = millis();
        state = SOAKING;
      }
      break;
    case SOAKING:
      if (millis() - timer >= greenhouse.get_soaking_time()) {
        state = CHECK_SOIL;
      }
      break;
  }
}


// Lighting scenario:
// at night the grow light never turns on, even in darkness
// in daytime darkness turns the grow light on and bright light turns it off

void control_lighting(LightSensor& Light_S, GrowLight& grow_light) {
  //Night has the highest priority: the grow light always turns off
  if (!is_daytime()) {
    grow_light.off();
    return;
  }
  float light_level = Light_S.get_lumen_value();
  if (light_level <= greenhouse.get_light_on_level()) {
    grow_light.on();
  } else if (light_level >= greenhouse.get_light_off_level()) {
    grow_light.off();
  }
}
