#include "light.h"
#include "Soil.h"
#include "Air.h"
#include "led.h"
#include "climat.h"
#include "timesheet.h"
#include <iarduino_DHT.h> 


Light Light(A2);
Soil Soil(A1);
Air Air(2);
Time clockTime;
LED Lamp(3);
LED Pompa(4);
LED Fan(5);
LED Heater(6);


Climat climat1 = {
  32,   // temp_max
  28,   // temp_min
  70,   // humid_max
  45,   // humid_min
  5,  // light_on_level
  200,  // light_off_level
  5000, // watering_time
  3000, // soaking_time
  40,   // soil_dry_level
  36000,   // ventilation_start1  10:00
  36900,   // ventilation_end1    10:15
  57600,   // ventilation_start2  16:00
  58500    // ventilation_end2    16:15
};                                   


void setup() {
  Serial.begin(9600);

}


void loop() {
  clockTime.timer(); 
  light_level();
  soil_level();
  control_irrigation();
  air_temp_level();
  delay(1000);

}


void air_temp_level(){
  if (Air.read()) {
    Serial.print("Влажность воздуха: ");
    Serial.println(Air.get_humidity());
    Serial.print("Температура: ");
    Serial.println(Air.get_temperature());
  }
  float temp = Air.get_temperature();

  bool ventilation =
    !clockTime.night and
    ((clockTime.time >= climat1.ventilation_start1 and clockTime.time < climat1.ventilation_end1) or
     (clockTime.time >= climat1.ventilation_start2 and clockTime.time < climat1.ventilation_end2));
  
   if (!clockTime.night and (temp > climat1.temp_max or ventilation)) {
    Fan.on();
    Heater.off();
  }
  else if (temp < climat1.temp_min) {
    Heater.on();
    Fan.off();
  }
  else {
    Fan.off();
    Heater.off();
  }

  float humidity = Air.get_humidity();
  if (humidity > climat1.humid_max) {
    Heater.on();
  }


}


void light_level(){
  Serial.print("Освещенность: ");
  Serial.print(Light.get_light());

  float light = Light.get_light();
  if (clockTime.night) {
    Lamp.off();
  }
  else if (light < climat1.light_on_level) {
    Lamp.on();
  }
  else if (light > climat1.light_off_level) {
    Lamp.off();
  }
  else {
    Lamp.off();
  }
}


void soil_level(){
  Serial.print("Влажность почвы: ");
  Serial.print(Soil.get_soil());
}


void control_irrigation() {
  
  const uint8_t check = 0;
  const uint8_t watering = 1;
  const uint8_t soaking = 2;
  static uint8_t state = check;
  static uint32_t timer = 0;

  switch (state) {
    case check:
      if (Soil.get_soil() <= climat1.soil_dry_level) {
        Pompa.on();              
        timer = millis();      
        state = watering;
      }
      break;

    case watering:
      if (millis() - timer >= climat1.watering_time) {
        Pompa.off();             
        timer = millis();       
        state = soaking;
      }
      break;

    case soaking:
      if (millis() - timer >= climat1.soaking_time) {
        state = check; 
      }
      break;
  }
}
