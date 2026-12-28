#include <Arduino.h>
#include <DHT.h>


#define HEATER_PIN 3  
#define PUMP_PIN 5    
#define LAMP_PIN 6     
#define FAN_PIN 7     
#define DHT_PIN 8     
#define SOIL_MOISTURE_PIN A0 
#define LIGHT_PIN A1 

#define DHT_TYPE DHT11


class Actuator_Standart;
struct Climate_Set;
struct Climate_Values;
struct Climate_Weights;
struct Climate_Flags;
enum class Day_or_Night;
enum class Season;
class Ventilation_Schedule;


class Actuator_Standart {
  int pin;
public:
  bool is_work;
  Actuator_Standart(int pin) : pin(pin), is_work(false) {};
  void power();
};


void Actuator_Standart::power() {
  if (is_work) {digitalWrite(pin, HIGH);}
  else {digitalWrite(pin, LOW);}
};


float map_standart(const int raw_value, const int out_min, const int out_max){
  int value = map(raw_value, 0, 1023, out_min, out_max);
  return value;
};


class Analog_Sensor {
  int pin;
  int out_min;
  int out_max;
public:
  float value;
  Analog_Sensor(int pin, int out_min, int out_max) : pin(pin),out_min(out_min),out_max(out_max), value(NAN) {};
  void get_value() {
    int raw_value = analogRead(pin);
    value = map_standart(raw_value, out_min, out_max);
  }
};


class DHT_Sensor {
  DHT& dht;
public:
  float temperature;
  float air_humidity;
  DHT_Sensor(DHT& dht_ref) : dht(dht_ref), temperature(NAN), air_humidity(NAN) {};
  void get_temperature() {
    float value = dht.readTemperature();
    if (!isnan(value)) {temperature = value;}
  }
  void get_air_humidity() {
    float value = dht.readHumidity();
    if (!isnan(value)) {air_humidity = value;}
  }
};


struct Climate_Set {
  int max_temperature;
  int min_temperature;   
  int max_air_humidity;   
  int min_air_humidity;  
  int max_soil_humidity; 
  int min_soil_humidity; 
  int max_illuminance;  
  int min_illuminance; 
};


struct Climate_Values {
  float temperature;
  float air_humidity;
  float soil_humidity;
  float illuminance;
};


struct Climate_Weights {
  float temperature;
  float air_humidity;
  float soil_humidity;
  float illuminance;
};


void add_weighted_value(float& value, float& weight, float new_value) {
  value = (value * weight + new_value) / (weight + 1.0f);
  weight += 1.0f;
}


struct Climate_Flags {
  bool fan;       
  bool heater;  
  bool pump; 
  bool lamp;
};


enum class Day_or_Night{
  Day,
  Night
};


enum class Season{
  Summer,
  Autumn,
  Winter,
  Spring,
};


class Time {
  unsigned long start_millis;
  unsigned long start_watch_time;
  unsigned long last_day_time;
public:
  Time(unsigned long watch_time) : start_millis(millis()), start_watch_time(watch_time * 60UL * 1000UL), last_day_time(0UL) {}
  unsigned long time_now() const {return start_watch_time + (millis() - start_millis);}
};


struct Global_Climate {
  const int DAY_START_HOUR = 10;
  const int DAY_END_HOUR = 22;

  Season season;
  Day_or_Night day_time;
  int day_season;
  Time clock;

  Climate_Set spring_day;
  Climate_Set spring_night;
  Climate_Set summer_day;
  Climate_Set summer_night;
  Climate_Set autumn_day;
  Climate_Set autumn_night;
  Climate_Set winter_day;
  Climate_Set winter_night;

  Climate_Set need_climate;

  Global_Climate(Season start_season, unsigned long start_time_minutes, int start_day_season = 0): 
    season(start_season),
    day_time(Day_or_Night::Night),
    day_season(start_day_season),
    clock(start_time_minutes) {
    spring_day   = {26, 18, 70, 40, 70, 40, 3000, 500};
    spring_night = {20, 13, 80, 40, 70, 40, 0, 0};

    summer_day   = {28, 20, 70, 40, 70, 40, 3000, 500};
    summer_night = {23, 15, 80, 40, 70, 40, 0, 0};

    autumn_day   = {26, 19, 70, 40, 70, 40, 3000, 500};
    autumn_night = {21, 14, 80, 40, 70, 40, 0, 0};

    winter_day   = {25, 18, 70, 40, 70, 40, 3000, 500};
    winter_night = {20, 12, 80, 40, 70, 40, 0, 0};
    update_day_time();
  }
  void update_day_time();
  void update_need_climate();
};


void Global_Climate::update_day_time() {
  unsigned long minutes_of_day = (clock.time_now() / 60000UL) % (24UL * 60UL);
  int hour = (int)(minutes_of_day / 60UL);
  day_time = (hour >= DAY_START_HOUR && hour < DAY_END_HOUR) ? Day_or_Night::Day : Day_or_Night::Night;
};


void Global_Climate::update_need_climate() {
  if (season == Season::Spring) {
    if (day_time == Day_or_Night::Day) {
      need_climate = spring_day;
    } else {
      need_climate = spring_night;
    }
  } else if (season == Season::Summer) {
    if (day_time == Day_or_Night::Day) {
      need_climate = summer_day;
    } else {
      need_climate = summer_night;
    }
  } else if (season == Season::Autumn) {
    if (day_time == Day_or_Night::Day) {
      need_climate = autumn_day;
    } else {
      need_climate = autumn_night;
    }
  } else if (season == Season::Winter) {
    if (day_time == Day_or_Night::Day) {
      need_climate = winter_day;
    } else {
      need_climate = winter_night;
    }
  }
}


class Ventilation_Schedule {
  unsigned long interval_ms;
  unsigned long duration_ms;
  bool was_day;
  unsigned long day_start_ms;
public:
  Ventilation_Schedule(unsigned long interval_minutes, unsigned long duration_minutes): 
    interval_ms(interval_minutes * 60UL * 1000UL),
    duration_ms(duration_minutes * 60UL * 1000UL),
    was_day(false),
    day_start_ms(0) {}

  bool update(unsigned long time_now, Day_or_Night day_time) {
    if (day_time != Day_or_Night::Day) {
      was_day = false;       
      return false;
    }
    if (!was_day) {
      was_day = true;
      day_start_ms = time_now;
    }
    unsigned long elapsed = time_now - day_start_ms;
    if (elapsed < interval_ms) {
      return false;
    }
    return ((elapsed - interval_ms) % interval_ms) < duration_ms;
  }
};


void control_temperature(const Climate_Values& values, const Climate_Set& set, Climate_Flags& flags) {
  if (values.temperature > set.max_temperature) {
    flags.fan = true; 
  }
  if (values.temperature < set.min_temperature) {
    flags.heater = true;
    flags.fan = true;
  }
}


void control_air_humidity(const Climate_Values& values, const Climate_Set& set, Climate_Flags& flags) {
  if (values.air_humidity > set.max_air_humidity) {
    flags.fan = true;
    if (values.temperature >= set.min_temperature && values.temperature <= set.max_temperature) {
      flags.heater = true;
    }
  }
}


void control_soil_humidity(const Climate_Values& values, const Climate_Set& set, Climate_Flags& flags) {
  if (values.soil_humidity < set.min_soil_humidity) {
    flags.pump = true;    
  }
}


void control_illuminance(const Climate_Values& values, const Climate_Set& set,const Day_or_Night day_time, Climate_Flags& flags) {
  if (day_time == Day_or_Night::Day && values.illuminance < set.min_illuminance) {
    flags.lamp = true;
  }
}


void control_ventilation_schedule(Ventilation_Schedule& schedule,const unsigned long time_now, const Day_or_Night day_time, Climate_Flags& flags) {
  if (schedule.update(time_now, day_time)) {
    flags.fan = true;      
  }
}


void apply_flags_to_actuators(const Climate_Flags& flags,
  Actuator_Standart& fan,
  Actuator_Standart& heater,
  Actuator_Standart& pump,
  Actuator_Standart& lamp) {
  fan.is_work = flags.fan;
  heater.is_work = flags.heater;
  pump.is_work = flags.pump;
  lamp.is_work = flags.lamp;
}


DHT dht(DHT_PIN, DHT_TYPE);
DHT_Sensor air_temperature_sensor(dht);  
DHT_Sensor air_humidity_sensor(dht);  

Analog_Sensor soil_moisture_sensor(SOIL_MOISTURE_PIN, 0, 100); 
Analog_Sensor light_sensor(LIGHT_PIN, 0, 3000);                

Actuator_Standart heater(HEATER_PIN);
Actuator_Standart pump(PUMP_PIN);
Actuator_Standart lamp(LAMP_PIN);
Actuator_Standart fan(FAN_PIN);

Global_Climate global_climate(Season::Spring, 13 * 60, 0);

Ventilation_Schedule ventilation_schedule(120, 10);

Climate_Flags climate_flags = {};


void setup() {
  dht.begin();

  pinMode(HEATER_PIN, OUTPUT);
  pinMode(PUMP_PIN, OUTPUT);
  pinMode(LAMP_PIN, OUTPUT);
  pinMode(FAN_PIN, OUTPUT);

  digitalWrite(HEATER_PIN, LOW);
  digitalWrite(PUMP_PIN, LOW);
  digitalWrite(LAMP_PIN, LOW);
  digitalWrite(FAN_PIN, LOW);
}


void loop() {
  air_temperature_sensor.get_temperature();
  air_humidity_sensor.get_air_humidity();
  soil_moisture_sensor.get_value();
  light_sensor.get_value();

  Climate_Values values = {};
  Climate_Weights weights = {};
  add_weighted_value(values.temperature, weights.temperature, air_temperature_sensor.temperature);
  add_weighted_value(values.air_humidity, weights.air_humidity, air_humidity_sensor.air_humidity);
  add_weighted_value(values.soil_humidity, weights.soil_humidity, soil_moisture_sensor.value);
  add_weighted_value(values.illuminance, weights.illuminance, light_sensor.value);

  global_climate.update_day_time();
  global_climate.update_need_climate();

  control_temperature(values, global_climate.need_climate, climate_flags);
  control_air_humidity(values, global_climate.need_climate, climate_flags);
  control_soil_humidity(values, global_climate.need_climate, climate_flags);
  control_illuminance(values, global_climate.need_climate, global_climate.day_time, climate_flags);
  control_ventilation_schedule(ventilation_schedule, global_climate.clock.time_now(), global_climate.day_time, climate_flags);

  apply_flags_to_actuators(climate_flags, fan, heater, pump, lamp);

  fan.power();
  heater.power();
  pump.power();
  lamp.power();

  climate_flags = Climate_Flags{};

  delay(1000);
}
