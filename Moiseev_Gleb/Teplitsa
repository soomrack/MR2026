#include <DHT.h>

// ДАТЧИКИ
#define DHT_PIN A4
#define DHT_TYPE DHT11
#define SOIL_PIN A3
#define LIGHT_PIN A5

//Калибровка датчиков
const int SOIL_DRY = 500;  //на наших  датчиках чем больше аналоговое значение, тем меньше влажность почвы/свет
const int SOIL_WET = 400;
const int LIGHT_MIN =440;
const int LIGHT_MAX = 170;

class Thermometer {
private:
    DHT& sensor;

public:
    float temperature;

    Thermometer(DHT& sensor) : sensor(sensor) {
        temperature = 0;
    }

    void get_temperature() {
        temperature = sensor.readTemperature();
    }
};

class Humidity {
private:
    DHT& sensor;

public:
    float humidity;

    Humidity(DHT& sensor) : sensor(sensor) {
        humidity = 0;
    }

    void get_humidity() {
        humidity = sensor.readHumidity();
    }
};

class Light {
private:
    int pin;

public:
    int light;
    int rawValue;

    Light(int pin) : pin(pin) {
        light = 0;
        rawValue = 0;
    }

    void get_light() {
        rawValue = analogRead(pin);

        light = map(rawValue, LIGHT_MIN, LIGHT_MAX, 0, 100);
        light = constrain(light, 0, 100);
    }
};

class SoilHumidity {
private:
    int pin;

public:
    int humidity;
    int rawValue;

    SoilHumidity(int pin) : pin(pin) {
        humidity = 0;
        rawValue = 0;
    }

    void get_humidity() {
        rawValue = analogRead(pin);

        humidity = map(rawValue, SOIL_DRY, SOIL_WET, 0, 100);
        humidity = constrain(humidity, 0, 100);
    }
};

// 2. АКТУАТОРЫ
#define FAN1_PIN 2
#define FAN2_PIN 13
#define FAN3_PIN 13
#define HEATER_PIN 3
#define LAMP_PIN 4
#define PUMP_PIN 5

class Heater {
private:
    int pin;

public:
    bool on;

    Heater(int pin) : pin(pin) {
        on = false;
    }

    void begin() {
        pinMode(pin, OUTPUT);
        power();
    }

    void power() {
        digitalWrite(pin, on ? HIGH : LOW);
    }
};

class Lamp {
private:
    int pin;

public:
    bool on;

    Lamp(int pin) : pin(pin) {
        on = false;
    }

    void begin() {
        pinMode(pin, OUTPUT);
        power();
    }

    void power() {
        digitalWrite(pin, on ? HIGH : LOW);
    }
};

class Pump {
private:
    int pin;

public:
    bool on;

    Pump(int pin) : pin(pin) {
        on = false;
    }

    void begin() {
        pinMode(pin, OUTPUT);
        power();
    }

    void power() {
        digitalWrite(pin, on ? HIGH : LOW);
    }
};

class Fan {
private:
    int pin;

public:
    bool on;

    Fan(int pin) : pin(pin) {
        on = false;
    }

    void begin() {
        pinMode(pin, OUTPUT);
        power();
    }

    void power() {
        digitalWrite(pin, on ? HIGH : LOW);
    }
};

// СОЗДАНИЕ ОБЪЕКТОВ ОБОРУДОВАНИЯ

DHT dht(DHT_PIN, DHT_TYPE);

Thermometer thermometer(dht);
Humidity airHumiditySensor(dht);

Light lightSensor(LIGHT_PIN);
SoilHumidity soilHumiditySensor(SOIL_PIN);

Fan fan1(FAN1_PIN);
Fan fan2(FAN2_PIN);
Fan fan3(FAN3_PIN);
Heater heater(HEATER_PIN);
Lamp lamp(LAMP_PIN);
Pump pump(PUMP_PIN);

// ПРОФИЛИ РАСТЕНИЙ

struct ClimateProfile {
    float minTemperature;
    float targetMinTemperature;

    float maxTemperature;
    float targetMaxTemperature;

    float maxAirHumidity;
    float targetAirHumidity;

    float minSoilHumidity;
    float targetSoilHumidity;

    int minLight;

    int dayStart;
    int dayEnd;

    int ventilationStart;
    int ventilationEnd;
};

ClimateProfile tomato = {
    18, 20,
    28, 26,
    75, 65,
    40, 50,
    35,
    6, 22,
    12, 13
};

ClimateProfile pepper = {
    20, 22,
    30, 28,
    80, 70,
    55, 65,
    40,
    6, 22,
    12, 13
};

ClimateProfile activeProfile = tomato;

// ВРЕМЯ

int startHour = 8;
int startMinute = 30;

unsigned long startMillis = 0;

int getCurrentHour() {

    unsigned long elapsedMillis = millis() - startMillis;

    unsigned long elapsedMinutes = elapsedMillis / 60000UL;

    unsigned long startMinutes = startHour * 60UL + startMinute;

    unsigned long currentMinutes = (startMinutes + elapsedMinutes) % 1440UL;

    return currentMinutes / 60;
}

bool isDayTime(int currentHour) {


return currentHour >= activeProfile.dayStart
        and currentHour < activeProfile.dayEnd;
}

// СОСТОЯНИЯ УПРАВЛЕНИЯ

// Температура
bool heatingActive = false;
bool coolingActive = false;

// Влажность воздуха
bool airHumidityVentilationActive = false;

// Проветривание по расписанию
bool scheduledVentilation = false;

// Ошибка DHT11
bool dhtError = false;

// ЗАПРОСЫ УПРАВЛЕНИЯ ТЕМПЕРАТУРОЙ

void requestHeating(const Thermometer& thermometer) {

    if (thermometer.temperature < activeProfile.minTemperature) {
        heatingActive = true;
    }
    else if (thermometer.temperature >= activeProfile.targetMinTemperature) {
        heatingActive = false;
    }
}

void requestCooling(const Thermometer& thermometer) {

    if (thermometer.temperature > activeProfile.maxTemperature) {
        coolingActive = true;
    }
    else if (thermometer.temperature <= activeProfile.targetMaxTemperature) {
        coolingActive = false;
    }
}

// УПРАВЛЕНИЕ ТЕМПЕРАТУРОЙ

void controlHeater(Heater& heater) {

    heater.on = heatingActive;

    heater.power();
}

template <typename... Fans>
void controlFan(Fans&... fans) {

    bool state = heatingActive
              or coolingActive
              or airHumidityVentilationActive
              or scheduledVentilation;

    ((fans.on = state, fans.power()), ...);
}

// ПОЛИВ

unsigned long wateringTimer = 0;

const unsigned long PUMP_WORK_TIME = 5000;
const unsigned long PUMP_PAUSE_TIME = 5000;

int wateringCycles = 0;
const int MAX_WATERING_CYCLES = 5;

enum class WateringState {
    Idle,
    Pumping,
    Waiting,
    Error
};

WateringState wateringState = WateringState::Idle;

void requestWatering(const SoilHumidity& soil) {

    switch (wateringState) {

        case WateringState::Idle:

            if (soil.humidity < activeProfile.minSoilHumidity) {

                wateringState = WateringState::Pumping;

                wateringTimer = millis();

                wateringCycles++;
            }

            break;

        case WateringState::Pumping:

            if (millis() - wateringTimer >= PUMP_WORK_TIME) {

                wateringState = WateringState::Waiting;

                wateringTimer = millis();
            }

            break;

        case WateringState::Waiting:

            if (millis() - wateringTimer >= PUMP_PAUSE_TIME) {

                if (soil.humidity < activeProfile.targetSoilHumidity) {

                    if (wateringCycles < MAX_WATERING_CYCLES) {

                        wateringState = WateringState::Pumping;

                        wateringTimer = millis();

                        wateringCycles++;
                    }
                    else {

                        wateringState = WateringState::Error;
                    }
                }
                else {

                    wateringState = WateringState::Idle;

                    wateringCycles = 0;
                }
            }

            break;

        case WateringState::Error:
            break;
    }
}

void controlPump(Pump& pump) {

    pump.on = (wateringState == WateringState::Pumping);

    pump.power();
}

// УПРАВЛЕНИЕ ОСВЕЩЕНИЕМ

void controlLamp(const Light& light, Lamp& lamp, int currentHour) {

    lamp.on = isDayTime(currentHour) and light.light < activeProfile.minLight;

    lamp.power();
}

// ВЕНТИЛЯЦИЯ ПО ВЛАЖНОСТИ ВОЗДУХА

void requestVentilation(const Humidity& humidity) {

    if (humidity.humidity > activeProfile.maxAirHumidity) {

        airHumidityVentilationActive = true;
    }
    else if (humidity.humidity <= activeProfile.targetAirHumidity) {

        airHumidityVentilationActive = false;
    }
}

// ПРОВЕТРИВАНИЕ ПО РАСПИСАНИЮ

void requestScheduledVentilation(int currentHour) {

    scheduledVentilation = currentHour >= activeProfile.ventilationStart and currentHour < activeProfile.ventilationEnd;
}

//  ОШИБКА DHT11

void checkDHTError() {

    dhtError = isnan(thermometer.temperature) or isnan(airHumiditySensor.humidity);

    if (dhtError) {

        heatingActive = false;
        coolingActive =


false;
airHumidityVentilationActive = false;
    }
}

// ВЫВОД ДАННЫХ

void printGreenhouseStatus() {

    Serial.println("========== GREENHOUSE STATUS ==========");

    // ---------------- Датчики ----------------

    Serial.println("--- SENSORS ---");

    if (not dhtError) {

        Serial.print("Temperature: ");
        Serial.print(thermometer.temperature);
        Serial.println(" C");

        Serial.print("Air humidity: ");
        Serial.print(airHumiditySensor.humidity);
        Serial.println(" %");
    }
    else {

        Serial.println("DHT11: ERROR");
    }

    Serial.print("Soil humidity: ");
    Serial.print(soilHumiditySensor.humidity);
    Serial.println(" %");

    Serial.print("Light: ");
    Serial.print(lightSensor.light);
    Serial.println(" %");

    // ---------------- Актуаторы ----------------

    Serial.println("--- ACTUATORS ---");

    Serial.print("Fan1: ");
    Serial.println(fan1.on ? "ACTIVE" : "INACTIVE");
    Serial.print("Fan2: ");
    Serial.println(fan2.on ? "ACTIVE" : "INACTIVE");
    Serial.print("Fan3: ");
    Serial.println(fan3.on ? "ACTIVE" : "INACTIVE");

    Serial.print("Heater: ");
    Serial.println(heater.on ? "ACTIVE" : "INACTIVE");

    Serial.print("Lamp: ");
    Serial.println(lamp.on ? "ACTIVE" : "INACTIVE");

    Serial.print("Pump: ");
    Serial.println(pump.on ? "ACTIVE" : "INACTIVE");
    Serial.print("Pump cycles: ");
    Serial.println(wateringCycles);

    // Ошибка полива
    if (wateringState == WateringState::Error) {

        Serial.println("ERROR: Watering limit reached!");
    }

    // ---------------- Калибровочные значения ----------------

    Serial.print("Calibrate light: ");
    Serial.print(lightSensor.rawValue);

    Serial.print(" Calibrate soil humidity: ");
    Serial.println(soilHumiditySensor.rawValue);

    Serial.println("========================================");
}

//  УПРАВЛЕНИЕ ТЕПЛИЦЕЙ

void updateGreenhouse() {

    thermometer.get_temperature();
    airHumiditySensor.get_humidity();

    soilHumiditySensor.get_humidity();
    lightSensor.get_light();

    checkDHTError();

    int currentHour = getCurrentHour();

    if (not dhtError) {

        requestHeating(thermometer);

        requestCooling(thermometer);

        requestVentilation(airHumiditySensor);
    }

    requestScheduledVentilation(currentHour);

    requestWatering(soilHumiditySensor);

    controlHeater(heater);

    controlFan(fan1, fan2, fan3);

    controlPump(pump);

    controlLamp(lightSensor, lamp, currentHour);

    printGreenhouseStatus();
}

void setup() {

    Serial.begin(9600);

    dht.begin();

    fan1.begin();
    fan2.begin();
    fan3.begin();

    heater.begin();
    lamp.begin();
    pump.begin();

    startMillis = millis();
}

void loop() {

    updateGreenhouse();

    delay(1000);
}
