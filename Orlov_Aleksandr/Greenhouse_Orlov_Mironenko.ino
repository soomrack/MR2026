#include <Arduino.h>
#include <DHT.h>
#include <RTClib.h>
#include "GreenhouseTypes.h"

// Контакты Arduino UNO 
const uint8_t DHT_PIN = 3;
const uint8_t SOIL_PIN = A0;
const uint8_t LIGHT_PIN = A1;

// Переносим три светодиода с D0/D1, чтобы не занимать контакты последовательной связи.
const uint8_t DHT_LED_PIN = 9;
const uint8_t SOIL_LED_PIN = 10;
const uint8_t LIGHT_LED_PIN = 11;

// Управляющие входы реле: вентилятор, нагреватель, лампа, помпа.
const uint8_t FAN_PIN = 5;
const uint8_t HEATER_PIN = 6;
const uint8_t LAMP_PIN = 7;
const uint8_t PUMP_PIN = 8;

// Большинство релейных модулей активируются сигналом LOW. Установите false, если ваш модуль активируется сигналом HIGH.
const bool RELAY_ACTIVE_LOW = true;
const unsigned long SAMPLE_INTERVAL_MS = 2000;

// Примерные значения. Настройте их под выращиваемое растение и конкретные датчики.
const ClimateProfile STANDARD_PROFILE = {
  18.0, 30.0, 70.0, 600, 500, 22, 6, 600, 5
};
const ClimateProfile ALTERNATIVE_PROFILE = {
  20.0, 28.0, 65.0, 600, 500, 22, 6, 600, 5
};
const ClimateProfile* activeProfile = &STANDARD_PROFILE;

void selectClimate(const ClimateProfile& profile) {
  activeProfile = &profile;
}


// Явные объявления функций помогают препроцессору Arduino IDE корректно обработать файл .ino.
void selectClimate(const ClimateProfile& profile);
bool isNight(uint8_t hour, const ClimateProfile& profile);
bool isVentilationTime(const TimeData& time, const ClimateProfile& profile);
void updateSensors();
void calculateRequests();
void updateIndicators();

Readings readings = {0, 0, 0, 0, false, false, false};
TimeData timeData = {0, 0, false};
Requests requests = {false, false, false, false};

// Точка расширения для датчиков 
class ISensor {
public:
  virtual void begin() = 0;
  virtual void update(Readings& data) = 0;
  virtual ~ISensor() {}
};

class DHTSensor : public ISensor {
  DHT dht;
public:
  DHTSensor(uint8_t pin) : dht(pin, DHT11) {}
  void begin() override { dht.begin(); }
  void update(Readings& data) override {
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    data.airValid = !isnan(h) && !isnan(t);
    if (data.airValid) { data.humidity = h; data.temperature = t; }
  }
};

// Универсальный аналоговый датчик: подходит для датчика почвы, освещённости или другого аналогового входа.
class AnalogSensor : public ISensor {
  uint8_t pin;
  int& value;
  bool& valid;
public:
  AnalogSensor(uint8_t p, int& v, bool& ok) : pin(p), value(v), valid(ok) {}
  void begin() override {}
  void update(Readings&) override { value = analogRead(pin); valid = true; }
};

DHTSensor airSensor(DHT_PIN);
AnalogSensor soilSensor(SOIL_PIN, readings.soil, readings.soilValid);
AnalogSensor lightSensor(LIGHT_PIN, readings.light, readings.lightValid);

ISensor* sensors[] = { &airSensor, &soilSensor, &lightSensor };
const uint8_t SENSOR_COUNT = sizeof(sensors) / sizeof(sensors[0]);

void updateSensors() {
  for (uint8_t i = 0; i < SENSOR_COUNT; ++i) sensors[i]->update(readings);
}

// Часы реального времени: DS3231 
class IClock {
public:
  virtual bool begin() = 0;
  virtual bool read(TimeData& time) = 0;
  virtual ~IClock() {}
};

class DS3231Clock : public IClock {
  RTC_DS3231 rtc;
  bool ready = false;
public:
  bool begin() override {
    ready = rtc.begin();
    if (ready && rtc.lostPower())
      rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    return ready;
  }
  bool read(TimeData& time) override {
    if (!ready) { time.valid = false; return false; }
    DateTime now = rtc.now();
    time.hour = now.hour();
    time.minute = now.minute();
    time.valid = true;
    return true;
  }
};

DS3231Clock clockModule;

bool isNight(uint8_t hour, const ClimateProfile& p) {
  if (p.nightStart == p.nightEnd) return false;
  if (p.nightStart < p.nightEnd)
    return hour >= p.nightStart && hour < p.nightEnd;
  return hour >= p.nightStart || hour < p.nightEnd;
}

bool isVentilationTime(const TimeData& t, const ClimateProfile& p) {
  if (!t.valid || p.ventilationDuration == 0) return false;
  uint16_t now = uint16_t(t.hour) * 60 + t.minute;
  uint16_t elapsed = (now + 1440 - p.ventilationStart) % 1440;
  return elapsed < p.ventilationDuration;
}

//  Точка расширения для алгоритмов управления 
class IAlgorithm {
public:
  virtual void evaluate(const Readings&, const TimeData&,
                        const ClimateProfile&, Requests&) = 0;
  virtual ~IAlgorithm() {}
};

class TemperatureAlgorithm : public IAlgorithm {
public:
  void evaluate(const Readings& d, const TimeData&,
                const ClimateProfile& p, Requests& r) override {
    if (!d.airValid) return;
    if (d.temperature > p.maxTemp) r.fan = true;
    if (d.temperature < p.minTemp) { r.heater = true; r.fan = true; }
  }
};

class AirHumidityAlgorithm : public IAlgorithm {
public:
  void evaluate(const Readings& d, const TimeData&,
                const ClimateProfile& p, Requests& r) override {
    if (d.airValid && d.humidity > p.maxHumidity) r.fan = true;
  }
};

// Продолжительность одного импульса полива.
const unsigned long PUMP_PULSE_MS = 2000UL;

// Время ожидания впитывания воды.
const unsigned long SOIL_SOAK_MS = 60000UL;

// Разница между порогами сухой и влажной почвы.
const int SOIL_HYSTERESIS = 50;

// Максимальное количество импульсов за один цикл полива.
const uint8_t MAX_WATERING_PULSES = 3;

class SoilWateringAlgorithm : public IAlgorithm {

private:
  // Состояние помпы.
  bool watering = false;

  // Нужно ли продолжать полив.
  bool needsWater = false;

  // Был ли уже выполнен хотя бы один полив.
  bool hasWatered = false;

  // Количество выполненных импульсов.
  uint8_t pulseCount = 0;

  // Время начала текущего импульса.
  unsigned long wateringStartedAt = 0;

  // Время завершения последнего импульса.
  unsigned long lastPulseFinishedAt = 0;

public:

  void evaluate(
    const Readings& d,
    const TimeData&,
    const ClimateProfile& p,
    Requests& r
  ) override {

    const unsigned long now = millis();

    // Если датчик неисправен, запрещаем полив.
    if (!d.soilValid) {

      if (watering) {
        watering = false;
        hasWatered = true;
        lastPulseFinishedAt = now;

        if (pulseCount < MAX_WATERING_PULSES)
          ++pulseCount;
      }

      return;
    }

    // Порог, при достижении которого почва
    // считается достаточно влажной.
    const int wetThreshold =
      p.drySoil + SOIL_HYSTERESIS;

    // Если почва достаточно влажная,
    // прекращаем полив и сбрасываем счётчик.
    if (d.soil >= wetThreshold) {

      needsWater = false;
      pulseCount = 0;

      if (watering) {
        watering = false;
        hasWatered = true;
        lastPulseFinishedAt = now;
      }

      return;
    }

    // Если почва стала сухой, запоминаем это.
    if (d.soil < p.drySoil) {
      needsWater = true;
    }

    // Если полив не требуется, ничего не делаем.
    if (!needsWater) return;

    // Если помпа уже работает,
    // проверяем продолжительность импульса.
    if (watering) {

      if (now - wateringStartedAt < PUMP_PULSE_MS) {

        r.pump = true;

      } else {

        // Время импульса закончилось.
        // Выключаем помпу и начинаем ожидание.

        watering = false;
        hasWatered = true;
        lastPulseFinishedAt = now;

        if (pulseCount < MAX_WATERING_PULSES)
          ++pulseCount;
      }

      return;
    }

    // Защита от бесконечного полива.
    if (pulseCount >= MAX_WATERING_PULSES)
      return;

    // Проверяем, прошло ли время ожидания.
    const bool soakFinished =
      !hasWatered ||
      now - lastPulseFinishedAt >= SOIL_SOAK_MS;

    // Если можно поливать, запускаем новый импульс.
    if (soakFinished) {

      watering = true;
      wateringStartedAt = now;

      r.pump = true;
    }
  }
};

class LightingAlgorithm : public IAlgorithm {
public:
  void evaluate(const Readings& d, const TimeData& t,
                const ClimateProfile& p, Requests& r) override {
    if (!d.lightValid || !t.valid || isNight(t.hour, p)) return;
    // Этот датчик настроен так, что более высокое аналоговое значение означает меньшую освещённость.
    if (d.light > p.darkLight) r.lamp = true;
  }
};

class ScheduledVentilationAlgorithm : public IAlgorithm {
public:
  void evaluate(const Readings&, const TimeData& t,
                const ClimateProfile& p, Requests& r) override {
    if (t.valid && !isNight(t.hour, p) && isVentilationTime(t, p))
      r.fan = true;
  }
};

TemperatureAlgorithm temperatureAlgorithm;
AirHumidityAlgorithm humidityAlgorithm;
SoilWateringAlgorithm soilAlgorithm;
LightingAlgorithm lightingAlgorithm;
ScheduledVentilationAlgorithm scheduleAlgorithm;

IAlgorithm* algorithms[] = {
  &temperatureAlgorithm, &humidityAlgorithm, &soilAlgorithm,
  &lightingAlgorithm, &scheduleAlgorithm
};
const uint8_t ALGORITHM_COUNT = sizeof(algorithms) / sizeof(algorithms[0]);

void calculateRequests() {
  requests.clear();
  for (uint8_t i = 0; i < ALGORITHM_COUNT; ++i)
    algorithms[i]->evaluate(readings, timeData, *activeProfile, requests);
}

// Точка расширения для исполнительных устройств (актуаторов) 
class IActuator {
public:
  virtual void begin() = 0;
  virtual void setActive(bool active) = 0;
  virtual ~IActuator() {}
};

class RelayActuator : public IActuator {
  uint8_t pin;
  bool activeLow;
public:
  RelayActuator(uint8_t p, bool low = true) : pin(p), activeLow(low) {}
  void begin() override {
    digitalWrite(pin, activeLow ? HIGH : LOW); // безопасный уровень выключения
    pinMode(pin, OUTPUT);
  }
  void setActive(bool active) override {
    digitalWrite(pin, active ? (activeLow ? LOW : HIGH)
                             : (activeLow ? HIGH : LOW));
  }
};

RelayActuator fanRelay(FAN_PIN, RELAY_ACTIVE_LOW);
RelayActuator heaterRelay(HEATER_PIN, RELAY_ACTIVE_LOW);
RelayActuator lampRelay(LAMP_PIN, RELAY_ACTIVE_LOW);
RelayActuator pumpRelay(PUMP_PIN, RELAY_ACTIVE_LOW);

// Связка соединяет актуатор с соответствующим запросом на его включение или выключение.
struct ActuatorBinding { IActuator* device; bool* request; };
ActuatorBinding actuatorBindings[] = {
  { &fanRelay, &requests.fan },
  { &heaterRelay, &requests.heater },
  { &lampRelay, &requests.lamp },
  { &pumpRelay, &requests.pump }
};

class ActuatorManager {
  ActuatorBinding* items;
  uint8_t count;
public:
  ActuatorManager(ActuatorBinding* list, uint8_t size)
    : items(list), count(size) {}
  void begin() {
    for (uint8_t i = 0; i < count; ++i) items[i].device->begin();
  }
  void apply() {
    for (uint8_t i = 0; i < count; ++i)
      items[i].device->setActive(*items[i].request);
  }
};

ActuatorManager actuatorManager(
  actuatorBindings, sizeof(actuatorBindings) / sizeof(actuatorBindings[0])
);

// Существующие светодиоды остаются индикаторами состояния 
void updateIndicators() {
  bool airAlert = readings.airValid &&
    (readings.temperature < activeProfile->minTemp ||
     readings.temperature > activeProfile->maxTemp ||
     readings.humidity > activeProfile->maxHumidity);

  digitalWrite(DHT_LED_PIN, airAlert ? HIGH : LOW);
  digitalWrite(SOIL_LED_PIN,
    readings.soilValid && readings.soil < activeProfile->drySoil ? HIGH : LOW);
  digitalWrite(LIGHT_LED_PIN,
    readings.lightValid && readings.light > activeProfile->darkLight ? HIGH : LOW);
}

// Основная программа Arduino 
unsigned long lastSampleMs = 0;

void setup() {
  pinMode(DHT_LED_PIN, OUTPUT);
  pinMode(SOIL_LED_PIN, OUTPUT);
  pinMode(LIGHT_LED_PIN, OUTPUT);
  digitalWrite(DHT_LED_PIN, LOW);c:\Users\orlov\Documents\Arduino\Greenhouse_OCP_RU\GreenhouseTypes.h
  digitalWrite(SOIL_LED_PIN, LOW);
  digitalWrite(LIGHT_LED_PIN, LOW);

  for (uint8_t i = 0; i < SENSOR_COUNT; ++i) sensors[i]->begin();
  clockModule.begin(); // Если DS3231 не подключён, функции, зависящие от времени, не работают.
  actuatorManager.begin();

  // Чтобы использовать другой профиль микроклимата, раскомментируйте следующую строку:
  // selectClimate(ALTERNATIVE_PROFILE);
}

void loop() {
  unsigned long now = millis();
  if (now - lastSampleMs < SAMPLE_INTERVAL_MS) return;
  lastSampleMs = now;

  updateSensors();
  clockModule.read(timeData);
  updateIndicators();
  calculateRequests();
  actuatorManager.apply();
}
