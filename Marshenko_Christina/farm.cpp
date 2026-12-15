#include <DHT.h>

#define HEATER_PIN 6
#define PUMP_PIN 8
#define LAMP_PIN 7
#define FAN_PIN 5
#define DHT_PIN 3
#define SOIL_PIN A0
#define LIGHT_PIN A1
#define DHT_TYPE DHT11

const float TEMP_MIN = 20.0;
const float TEMP_MAX = 30.0;
const int HUMIDITY_AIR_MAX = 26;
const int SOIL_HUMIDITY_MIN = 950; 
const int LIGHT_LEVEL_MIN = 300;   

const unsigned long VENT_WORK_MS = 5UL * 60 * 1000; 
const unsigned long VENT_PAUSE_MS = 60UL * 60 * 1000; 


class ISensor {
public:
    virtual void update() = 0;
    virtual float getValue() const = 0; 
};

class SensorTemperature : public ISensor {
private:
    DHT dht;
    float value;
public:
    SensorTemperature(int pin) : dht(pin, DHT_TYPE) { dht.begin(); value = 0; }
    void update() override {
        float t = dht.readTemperature();
        if (!isnan(t)) value = t;
    }
    float getValue() const override { return value; }
};


class SensorAirHumidity : public ISensor {
private:
    DHT dht;
    float value;
public:
    SensorAirHumidity(int pin) : dht(pin, DHT_TYPE) { dht.begin(); value = 0; }
    void update() override {
        float h = dht.readHumidity();
        if (!isnan(h)) value = h;
    }
    float getValue() const override { return value; }
};


class SensorSoilHumidity : public ISensor {
private:
    int pin;
    int value;
public:
    SensorSoilHumidity(int p) : pin(p) { pinMode(pin, INPUT); value = 0; }
    void update() override { value = analogRead(pin); }
    float getValue() const override { return value; }
};

class SensorLight : public ISensor {
private:
    int pin;
    int value;
public:
    SensorLight(int p) : pin(p) { pinMode(pin, INPUT); value = 0; }
    void update() override { value = analogRead(pin); }
    float getValue() const override { return value; }
};

class ActuatorDigital {
protected:
    int pin;
    bool state;
    bool active_low;
public:
    ActuatorDigital(int p, bool low_logic = true) 
        : pin(p), state(false), active_low(low_logic) {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, active_low ? HIGH : LOW);
    }
    
    void set(bool on) {
        if (state != on) {
            state = on;
            digitalWrite(pin, (active_low ? !on : on) ? HIGH : LOW);
        }
    }
    bool isOn() const { return state; }
};

class Heater : public ActuatorDigital { public: Heater(int p) : ActuatorDigital(p) {} };
class Pump : public ActuatorDigital { public: Pump(int p) : ActuatorDigital(p) {} };
class Lamp : public ActuatorDigital { public: Lamp(int p) : ActuatorDigital(p) {} };
class Fan : public ActuatorDigital { public: Fan(int p) : ActuatorDigital(p) {} };

float getAverage(ISensor* sensors[], int count) {
    if (count == 0) return 0;
    float sum = 0;
    for (int i = 0; i < count; i++) sum += sensors[i]->getValue();
    return sum / count;
}

void updateAll(ISensor* sensors[], int count) {
    for (int i = 0; i < count; i++) sensors[i]->update();
}

bool is_night_time() {
    unsigned long now = millis();
    return (now % 15000) > 10000; 
}

bool is_ventilation_schedule() {
    static unsigned long last_switch = 0;
    static bool is_working = false;
    unsigned long now = millis();

    if (is_night_time()) {
        is_working = false;
        last_switch = now; 
        return false;
    }

    unsigned long elapsed = now - last_switch;
    
    if (is_working && elapsed >= VENT_WORK_MS) {
        is_working = false; // Закончили работать, начинаем паузу
        last_switch = now;
    } else if (!is_working && elapsed >= VENT_PAUSE_MS) {
        is_working = true; // Пауза закончилась, начинаем работать
        last_switch = now;
    }
    return is_working;
}

void control_lighting(const SensorLight& sensor, Lamp& lamp, bool night) {
    if (!night && sensor.getValue() < LIGHT_LEVEL_MIN) lamp.set(true);
    else lamp.set(false);
}

void control_irrigation(const SensorSoilHumidity& sensor, Pump& pump) {
    if (sensor.getValue() < SOIL_HUMIDITY_MIN) pump.set(true);
    else pump.set(false);
}

void control_climate(float temp, float hum, Heater& heater, Fan& fan, bool vent_sched) {
    bool need_fan = false;
    bool need_heater = false;

    // Терморегуляция
    if (temp > TEMP_MAX) {
        need_fan = true;
    } else if (temp < TEMP_MIN) {
        need_heater = true;
        need_fan = true;
    }

    // Влажность и расписание
    if (hum > HUMIDITY_AIR_MAX) need_fan = true;
    if (vent_sched) need_fan = true;

    heater.set(need_heater);
    fan.set(need_fan);
}

SensorTemperature temp_sensor(DHT_PIN);
SensorAirHumidity hum_sensor(DHT_PIN);
SensorSoilHumidity soil_sensor(SOIL_PIN);
SensorLight light_sensor(LIGHT_PIN);


ISensor* all_sensors[] = {&temp_sensor, &hum_sensor, &soil_sensor, &light_sensor};
const int ALL_COUNT = sizeof(all_sensors) / sizeof(all_sensors[0]);

Heater heater(HEATER_PIN);
Pump pump(PUMP_PIN);
Lamp lamp(LAMP_PIN);
Fan fan(FAN_PIN);

void setup() {
    Serial.begin(9600);
    Serial.println("System Started");
}

void loop() {
    updateAll(all_sensors, ALL_COUNT);

    
    float temp = temp_sensor.getValue();
    float hum = hum_sensor.getValue();

    bool night = is_night_time();
    bool vent_time = is_ventilation_schedule();

    control_lighting(light_sensor, lamp, night);
    control_irrigation(soil_sensor, pump);
    control_climate(temp, hum, heater, fan, vent_time);

    Serial.print("Temperature: "); Serial.print(temp_sensor.getValue());
    Serial.print(" Humidity: "); Serial.print(hum_sensor.getValue());
    Serial.print(" Soil hum: "); Serial.print(soil_sensor.getValue());
    Serial.print(" Light: "); Serial.print(light_sensor.getValue());
    Serial.print(" Night_mode: "); Serial.print(night ? "Y" : "N");
    Serial.print(" Ventilation_time: "); Serial.print(vent_time ? "Yes" : "No");
    Serial.print(" Heater: "); Serial.print(heater.isOn() ? "On" : "Off");
    Serial.print(" Fan: "); Serial.print(fan.isOn() ? "On" : "Off");
    Serial.print(" Lamp: "); Serial.print(lamp.isOn() ? "On" : "Off");
    Serial.print(" Pump: "); Serial.println(pump.isOn() ? "On" : "Off");

    delay(2000);
}
