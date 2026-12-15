#include <DHT.h>

// --- Пины ---
#define HEATER_PIN 3
#define PUMP_PIN 5
#define LAMP_PIN 6
#define FAN_PIN 7
#define DHT_PIN 8
#define SOIL_PIN A0
#define LIGHT_PIN A1
#define DHT_TYPE DHT11

// --- Пороги ---
const float TEMP_MIN = 20.0;
const float TEMP_MAX = 30.0;
const int HUMIDITY_AIR_MAX = 80;
const int SOIL_HUMIDITY_MIN = 500;
const int LIGHT_LEVEL_MIN = 300;

// --- Расписание проветривания ---
const unsigned long VENT_WORK_MS = 5UL * 60 * 1000;    // 5 мин
const unsigned long VENT_PAUSE_MS = 60UL * 60 * 1000;  // 60 мин

// --- Базовый интерфейс сенсора ---
class ISensor {
public:
    virtual void update() = 0;
    virtual float getValue() = 0;
};

// --- Температура (DHT #1) ---
class SensorTemperature : public ISensor {
private:
    DHT dht;
    float value;
public:
    SensorTemperature(int pin) : dht(pin, DHT_TYPE) {
        dht.begin();
        value = 0;
    }
    void update() override {
        float t = dht.readTemperature();
        if (!isnan(t)) value = t;
    }
    float getValue() override { return value; }
};

// --- Влажность воздуха (DHT #2) ---
class SensorAirHumidity : public ISensor {
private:
    DHT dht;
    float value;
public:
    SensorAirHumidity(int pin) : dht(pin, DHT_TYPE) {
        dht.begin();
        value = 0;
    }
    void update() override {
        float h = dht.readHumidity();
        if (!isnan(h)) value = h;
    }
    float getValue() override { return value; }
};

// --- Влажность почвы ---
class SensorSoilHumidity : public ISensor {
private:
    int pin;
    int value;
public:
    SensorSoilHumidity(int p) : pin(p) {
        pinMode(pin, INPUT);
        value = 0;
    }
    void update() override { value = analogRead(pin); }
    float getValue() override { return value; }
};

// --- Освещенность ---
class SensorLight : public ISensor {
private:
    int pin;
    int value;
public:
    SensorLight(int p) : pin(p) {
        pinMode(pin, INPUT);
        value = 0;
    }
    void update() override { value = analogRead(pin); }
    float getValue() override { return value; }
};

// --- Утилиты для массивов сенсоров ---
float getAverage(ISensor* sensors[], int count) {
    if (count == 0) return 0;
    float sum = 0;
    for (int i = 0; i < count; i++) sum += sensors[i]->getValue();
    return sum / count;
}

void updateAll(ISensor* sensors[], int count) {
    for (int i = 0; i < count; i++) sensors[i]->update();
}

// --- Базовый актуатор ---
class ActuatorDigital {
protected:
    int pin;
    bool state;
    bool active_low;
public:
    ActuatorDigital(int p, bool low = true)
        : pin(p), state(false), active_low(low) {
        pinMode(pin, OUTPUT);
        // При старте - ВЫКЛ
        digitalWrite(pin, active_low ? HIGH : LOW);
    }
    void set(bool on) {
        if (state != on) {
            state = on;
            digitalWrite(pin, (active_low ? !on : on) ? HIGH : LOW);
        }
    }
    bool isOn() { return state; }
};

class Heater : public ActuatorDigital {
public:
    Heater(int pin) : ActuatorDigital(pin) {}
};
class Pump : public ActuatorDigital {
public:
    Pump(int pin) : ActuatorDigital(pin) {}
};
class Lamp : public ActuatorDigital {
public:
    Lamp(int pin) : ActuatorDigital(pin) {}
};
class Fan : public ActuatorDigital {
public:
    Fan(int pin) : ActuatorDigital(pin) {}
};

// --- Ночь? ---
bool is_night_time() {
    unsigned long now = millis();
    return (now % 15000) > 10000;
}

// --- Расписание проветривания ---
bool is_ventilation_time() {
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
        is_working = false;
        last_switch = now;
    } else if (!is_working && elapsed >= VENT_PAUSE_MS) {
        is_working = true;
        last_switch = now;
    }
    return is_working;
}

// --- Алгоритмы ---
void control_lighting(const SensorLight& sensor, Lamp& lamp, bool is_night) {
    if (!is_night && sensor.getValue() < LIGHT_LEVEL_MIN) lamp.set(true);
    else lamp.set(false);
}

void control_irrigation(const SensorSoilHumidity& sensor, Pump& pump) {
    if (sensor.getValue() < SOIL_HUMIDITY_MIN) pump.set(true);
    else pump.set(false);
}

void control_climate(float temp, float humidity, Heater& heater, Fan& fan, bool vent_schedule) {
    bool need_fan = false;
    bool need_heater = false;

    if (temp > TEMP_MAX) {
        need_fan = true;
    } else if (temp < TEMP_MIN) {
        need_heater = true;
        need_fan = true;   // По ТЗ: обогрев + вентилятор
    }

    if (humidity > HUMIDITY_AIR_MAX) need_fan = true;
    if (vent_schedule) need_fan = true;

    heater.set(need_heater);
    fan.set(need_fan);
}

// --- Объекты ---
SensorTemperature temp_sensor(DHT_PIN);
SensorAirHumidity hum_sensor(DHT_PIN);
SensorSoilHumidity soil_sensor(SOIL_PIN);
SensorLight light_sensor(LIGHT_PIN);

// Массивы для унификации (добавлять сюда новые датчики)
ISensor* temp_sensors[] = {&temp_sensor};
const int TEMP_COUNT = sizeof(temp_sensors) / sizeof(temp_sensors[0]);

ISensor* hum_sensors[] = {&hum_sensor};
const int HUM_COUNT = sizeof(hum_sensors) / sizeof(hum_sensors[0]);

ISensor* all_sensors[] = {&temp_sensor, &hum_sensor, &soil_sensor, &light_sensor};
const int ALL_COUNT = sizeof(all_sensors) / sizeof(all_sensors[0]);

Heater heater(HEATER_PIN);
Pump pump(PUMP_PIN);
Lamp lamp(LAMP_PIN);
Fan fan(FAN_PIN);

void setup() {
    Serial.begin(9600);
    Serial.println("Start");
}

void loop() {
    updateAll(all_sensors, ALL_COUNT);

    float temp_avg = getAverage(temp_sensors, TEMP_COUNT);
    float hum_avg = getAverage(hum_sensors, HUM_COUNT);

    bool night = is_night_time();
    bool vent_time = is_ventilation_time();

    control_lighting(light_sensor, lamp, night);
    control_irrigation(soil_sensor, pump);
    control_climate(temp_avg, hum_avg, heater, fan, vent_time);

    Serial.print("T:"); Serial.print(temp_avg);
    Serial.print(" H:"); Serial.print(hum_avg);
    Serial.print(" S:"); Serial.print(soil_sensor.getValue());
    Serial.print(" L:"); Serial.print(light_sensor.getValue());
    Serial.print(" N:"); Serial.print(night ? "Y" : "N");
    Serial.print(" V:"); Serial.print(vent_time ? "Y" : "N");
    Serial.print(" He:"); Serial.print(heater.isOn() ? "1" : "0");
    Serial.print(" F:"); Serial.print(fan.isOn() ? "1" : "0");
    Serial.print(" La:"); Serial.print(lamp.isOn() ? "1" : "0");
    Serial.print(" P:"); Serial.println(pump.isOn() ? "1" : "0");

    delay(2000);
}