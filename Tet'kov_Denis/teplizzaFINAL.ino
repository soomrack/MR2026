#include <DHT.h>

const uint8_t PIN_HEATER = 3, PIN_PUMP = 5, PIN_LAMP = 6, PIN_FAN = 7;
const uint8_t PIN_DHT = 8, PIN_SOIL = A0, PIN_LIGHT = A1;

const float TEMP_HYST = 1.0, HUM_HYST = 5.0, LIGHT_HYST = 10.0; // зазоры
const unsigned long CONTROL_PERIOD_MS = 2000;
const unsigned long WATER_PAUSE_MS    = 60000;   // поливать не чаще раза в минуту

//  Датчики 

class Sensor {
public:
  Sensor(const char* name) : name(name) {}
  void update() { value_ = read(); }
  float value() const { return value_; }
  bool isOk() const { return !isnan(value_); }
  const char* name;
protected:
  virtual float read() = 0;
private:
  float value_ = NAN;
};

class DhtSensor : public Sensor {
public:
  DhtSensor(const char* name, DHT& dht, bool humidity)
    : Sensor(name), dht_(dht), humidity_(humidity) {}
protected:
  float read() override { return humidity_ ? dht_.readHumidity() : dht_.readTemperature(); }
private:
  DHT& dht_;
  bool humidity_;
};

// Аналоговый вход в проценты: rawAt0 -> 0 %, rawAt100 -> 100 %
class AnalogPercentSensor : public Sensor {
public:
  AnalogPercentSensor(const char* name, uint8_t pin, int rawAt0, int rawAt100)
    : Sensor(name), pin_(pin), raw0_(rawAt0), raw100_(rawAt100) {}
protected:
  float read() override {
    long percent = map(analogRead(pin_), raw0_, raw100_, 0, 100);   // constrain - макрос
    return constrain(percent, 0, 100);
  }
private:
  uint8_t pin_;
  int raw0_, raw100_;
};

//  Актуаторы 

// Регуляторы вызывают request(), apply() включает актуатор, если была хотя бы одна заявка
class Actuator {
public:
  Actuator(const char* name) : name(name) {}
  virtual void begin() {}
  void request() { requested_ = true; }
  void apply() { on_ = requested_; requested_ = false; write(on_); }
  bool isOn() const { return on_; }
  const char* name;
protected:
  virtual void write(bool on) = 0;
private:
  bool on_ = false, requested_ = false;
};

class RelayActuator : public Actuator {
public:
  RelayActuator(const char* name, uint8_t pin) : Actuator(name), pin_(pin) {}
  void begin() override { write(false); pinMode(pin_, OUTPUT); }
protected:
  void write(bool on) override { digitalWrite(pin_, on ? LOW : HIGH); }   // реле включается уровнем LOW
private:
  uint8_t pin_;
};

//  Часы и профили 

// Часы на millis(), после включения считают, что сейчас 08:00
class SoftClock {
public:
  uint16_t minuteOfDay() {
    while (millis() - lastTick_ >= 60000UL) {
      lastTick_ += 60000UL;
      minute_ = (minute_ + 1) % (24 * 60);
    }
    return minute_;
  }
  void set(uint8_t hour, uint8_t minute) { minute_ = hour * 60 + minute; lastTick_ = millis(); }
private:
  uint16_t minute_ = 8 * 60;
  unsigned long lastTick_ = 0;
};

struct ClimateProfile {
  const char* name;
  float tempMin, tempMax, humidityMax, soilMin, lightMin;
  uint8_t  pourSeconds;
  uint16_t nightStart, nightEnd;       // минуты от полуночи
  uint16_t ventPeriod, ventDuration;   // проветривать каждые ventPeriod минут по ventDuration минут

  bool isNight(uint16_t m) const {
    if (nightStart < nightEnd) return m >= nightStart && m < nightEnd;
    return m >= nightStart || m < nightEnd;   // ночь через полночь
  }
};

//   имя        tMin tMax hMax soil light полив,с  ночь с   ночь до  проветр. каждые / на (мин)
const ClimateProfile PROFILES[] = {
  { "Tomato",     18,  26,  70,  40,  40,   4,       22 * 60,  6 * 60,  120, 10 },
  { "Cucumber",   20,  28,  85,  55,  40,   6,       22 * 60,  6 * 60,  180, 10 },
  { "Lettuce",    15,  22,  75,  50,  35,   3,       21 * 60,  7 * 60,  120, 15 },
};
const uint8_t PROFILE_COUNT = sizeof(PROFILES) / sizeof(PROFILES[0]);

//  Регуляторы 

class Regulator {
public:
  virtual void update(const ClimateProfile& c, uint16_t now) = 0;
};

// 1. Мало света днём -> лампа
class Lighting : public Regulator {
public:
  Lighting(Sensor& light, Actuator& lamp) : light_(light), lamp_(lamp) {}
  void update(const ClimateProfile& c, uint16_t now) override {
    if (c.isNight(now) || !light_.isOk()) { on_ = false; return; }
    if (light_.value() < c.lightMin)              on_ = true;
    if (light_.value() > c.lightMin + LIGHT_HYST) on_ = false;
    if (on_) lamp_.request();
  }
private:
  Sensor& light_;
  Actuator& lamp_;
  bool on_ = false;
};

// 2. Сухая почва -> полив pourSeconds, затем пауза, чтобы вода впиталась
class Watering : public Regulator {
public:
  Watering(Sensor& soil, Actuator& pump) : soil_(soil), pump_(pump) {}
  void update(const ClimateProfile& c, uint16_t) override {
    unsigned long elapsed = millis() - startedAt_;
    if (pouring_ && elapsed >= c.pourSeconds * 1000UL) pouring_ = false;
    if (!pouring_ && elapsed >= WATER_PAUSE_MS && soil_.isOk() && soil_.value() < c.soilMin) {
      pouring_ = true;
      startedAt_ = millis();
    }
    if (pouring_) pump_.request();
  }
private:
  Sensor& soil_;
  Actuator& pump_;
  bool pouring_ = false;
  unsigned long startedAt_ = 0;
};

// 3. Жарко -> вентилятор
class Cooling : public Regulator {
public:
  Cooling(Sensor& temp, Actuator& fan) : temp_(temp), fan_(fan) {}
  void update(const ClimateProfile& c, uint16_t) override {
    if (!temp_.isOk()) return;
    if (temp_.value() > c.tempMax)             on_ = true;
    if (temp_.value() < c.tempMax - TEMP_HYST) on_ = false;
    if (on_) fan_.request();
  }
private:
  Sensor& temp_;
  Actuator& fan_;
  bool on_ = false;
};

// 4. Холодно -> нагреватель и вентилятор
class Heating : public Regulator {
public:
  Heating(Sensor& temp, Actuator& heater, Actuator& fan) : temp_(temp), heater_(heater), fan_(fan) {}
  void update(const ClimateProfile& c, uint16_t) override {
    if (!temp_.isOk()) return;
    if (temp_.value() < c.tempMin)             on_ = true;
    if (temp_.value() > c.tempMin + TEMP_HYST) on_ = false;
    if (on_) { heater_.request(); fan_.request(); }
  }
private:
  Sensor& temp_;
  Actuator& heater_;
  Actuator& fan_;
  bool on_ = false;
};

// 5. Влажно -> вентилятор
class Dehumidification : public Regulator {
public:
  Dehumidification(Sensor& humidity, Actuator& fan) : humidity_(humidity), fan_(fan) {}
  void update(const ClimateProfile& c, uint16_t) override {
    if (!humidity_.isOk()) return;
    if (humidity_.value() > c.humidityMax)            on_ = true;
    if (humidity_.value() < c.humidityMax - HUM_HYST) on_ = false;
    if (on_) fan_.request();
  }
private:
  Sensor& humidity_;
  Actuator& fan_;
  bool on_ = false;
};

// 6. Проветривание по расписанию, кроме ночи
class ScheduledVentilation : public Regulator {
public:
  ScheduledVentilation(Actuator& fan) : fan_(fan) {}
  void update(const ClimateProfile& c, uint16_t now) override {
    if (!c.isNight(now) && now % c.ventPeriod < c.ventDuration) fan_.request();
  }
private:
  Actuator& fan_;
};

//  Сборка теплицы 

DHT dht(PIN_DHT, DHT22);

DhtSensor           airTemp     ("airT",  dht, false);
DhtSensor           airHumidity ("airH",  dht, true);
AnalogPercentSensor soilMoisture("soil",  PIN_SOIL,  600, 280);   // сухо / мокро
AnalogPercentSensor light       ("light", PIN_LIGHT, 900, 100);   // темно / светло

RelayActuator fan("fan", PIN_FAN), heater("heater", PIN_HEATER), lamp("lamp", PIN_LAMP), pump("pump", PIN_PUMP);

Lighting             lighting     (light,        lamp);
Watering             watering     (soilMoisture, pump);
Cooling              cooling      (airTemp,      fan);
Heating              heating      (airTemp,      heater, fan);
Dehumidification     dehumidifying(airHumidity,  fan);
ScheduledVentilation scheduledVent(fan);

Sensor*    sensors[]    = { &airTemp, &airHumidity, &soilMoisture, &light };
Actuator*  actuators[]  = { &fan, &heater, &lamp, &pump };
Regulator* regulators[] = { &lighting, &watering, &cooling, &heating, &dehumidifying, &scheduledVent };

SoftClock dayClock;
const ClimateProfile* climate = &PROFILES[0];

//  Монитор порта 

void printStatus(uint16_t now) {
  Serial.print(now / 60); Serial.print(':'); Serial.print(now % 60);
  Serial.print(' '); Serial.print(climate->name);
  for (Sensor* s : sensors) {
    Serial.print(' '); Serial.print(s->name); Serial.print('=');
    if (s->isOk()) Serial.print(s->value(), 1); else Serial.print(F("ERR"));
  }
  for (Actuator* a : actuators) {
    Serial.print(' '); Serial.print(a->name); Serial.print(a->isOn() ? F("=ON") : F("=off"));
  }
  Serial.println();
}

void handleCommands() {
  if (!Serial.available()) return;
  char cmd = Serial.read();
  if (cmd != 'p' && cmd != 't') return;
  long n = Serial.parseInt();
  if (cmd == 'p' && n >= 0 && n < PROFILE_COUNT)  climate = &PROFILES[n];
  if (cmd == 't' && n / 100 < 24 && n % 100 < 60) dayClock.set(n / 100, n % 100);
}

//  Основная программа 

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(50);
  dht.begin();
  for (Actuator* a : actuators) a->begin();
}

void loop() {
  handleCommands();

  static unsigned long lastStep = 0;
  if (millis() - lastStep < CONTROL_PERIOD_MS) return;
  lastStep = millis();

  uint16_t now = dayClock.minuteOfDay();
  for (Sensor* s : sensors)       s->update();
  for (Regulator* r : regulators) r->update(*climate, now);
  for (Actuator* a : actuators)   a->apply();

  printStatus(now);
}
