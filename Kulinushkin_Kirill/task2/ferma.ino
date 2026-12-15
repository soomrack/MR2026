
#include <Arduino.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

// 1. Configuration. Percentages are relative, not lux.
namespace Config {
constexpr uint8_t dhtPin = 2, soilPin = A0, lightPin = A1;
constexpr uint8_t fanPin = 4, heaterPin = 5, lampPin = 6, pumpPin = 7;
constexpr bool activeLow = true;
constexpr int soilDry = 800, soilWet = 350;
constexpr int lightDark = 0, lightBright = 1023;
constexpr uint32_t sampleMs = 2500UL;
constexpr uint32_t startMinute = 8UL * 60;
}
struct ClimateProfile {
  float minTemp, maxTemp, maxHumidity, minSoil, minLight;
  float tempHysteresis, percentHysteresis;
  uint16_t dayStart, dayEnd;
  uint32_t wateringMs, soakMs, ventPeriodMs, ventDurationMs;
};
constexpr ClimateProfile tomato{20, 28, 80, 45, 40, 1, 5,
  7*60, 22*60, 3000UL, 60000UL, 1800000UL, 60000UL};
constexpr ClimateProfile cucumber{22, 30, 85, 60, 45, 1, 5,
  7*60, 22*60, 3000UL, 60000UL, 1800000UL, 60000UL};
ClimateProfile climate = tomato;

// 2. Hardware interfaces.
class ISensor {
public:
  virtual void begin() = 0;
  virtual void update() = 0;
  virtual float value() const = 0;
  virtual ~ISensor() = default;
};
class IActuator {
public:
  virtual void begin() = 0;
  virtual void reset() = 0;
  virtual void request() = 0;
  virtual void apply() = 0;
  virtual ~IActuator() = default;
};
class Relay final : public IActuator {
  const uint8_t pin_;
  const bool activeLow_;
  bool requested_{false};
public:
  Relay(uint8_t pin, bool activeLow): pin_{pin}, activeLow_{activeLow} {}
  void begin() override {
    digitalWrite(pin_, activeLow_ ? HIGH : LOW);
    pinMode(pin_, OUTPUT);
    apply();
  }
  void reset() override { requested_ = false; }
  void request() override { requested_ = true; }
  void apply() override { digitalWrite(pin_, requested_ != activeLow_ ? HIGH : LOW); }
  bool isOn() const { return requested_; }
};
class AnalogSensor final : public ISensor {
  const uint8_t pin_;
  const int zero_, full_;
  float value_{NAN};
public:
  AnalogSensor(uint8_t pin, int zero, int full): pin_{pin}, zero_{zero}, full_{full} {}
  void begin() override { pinMode(pin_, INPUT); }
  void update() override {
    if (zero_ == full_) { value_ = NAN; return; }
    const float percent = 100.0f * (analogRead(pin_) - zero_) / (full_ - zero_);
    value_ = constrain(percent, 0.0f, 100.0f);
  }
  float value() const override { return value_; }
};
// DHT22 protocol, bounded waits and shared cached measurement.
class Dht22Driver final {
  uint8_t pin_;
  uint32_t last_{0};
  bool started_{false};
  float temperature_{NAN}, humidity_{NAN};
  bool waitFor(uint8_t level) const {
    const uint32_t start = micros();
    while (digitalRead(pin_) != level) {
      if (micros() - start >= 150UL) return false;
    }
    return true;
  }
public:
  explicit Dht22Driver(uint8_t pin): pin_{pin} {}
  void begin() { if (!started_) { pinMode(pin_, INPUT_PULLUP); last_ = millis(); started_ = true; } }
  void update() {
    const uint32_t now = millis();
    if (now - last_ < 2000UL) return;
    last_ = now;
    temperature_ = humidity_ = NAN;
    uint8_t data[5]{};
    digitalWrite(pin_, LOW);
    pinMode(pin_, OUTPUT);
    delayMicroseconds(1200);
    pinMode(pin_, INPUT_PULLUP);
    if (!waitFor(LOW) || !waitFor(HIGH) || !waitFor(LOW)) return;
    for (uint8_t i = 0; i < 40; ++i) {
      if (!waitFor(HIGH)) return;
      const uint32_t start = micros();
      if (!waitFor(LOW)) return;
      data[i / 8] = (data[i / 8] << 1) | (micros() - start > 48UL);
    }
    if (static_cast<uint8_t>(data[0]+data[1]+data[2]+data[3]) != data[4]) return;
    const float h = ((uint16_t(data[0]) << 8) | data[1]) / 10.0f;
    float t = ((uint16_t(data[2] & 0x7F) << 8) | data[3]) / 10.0f;
    if (data[2] & 0x80) t = -t;
    if (h > 100 || t < -40 || t > 80) return;
    humidity_ = h; temperature_ = t;
  }
  float readTemperature() { update(); return temperature_; }
  float readHumidity() { update(); return humidity_; }
};
class DhtSensor final : public ISensor {
public:
  enum class Channel { Temperature, Humidity };
private:
  Dht22Driver& device_;
  const Channel channel_;
  float value_{NAN};
public:
  DhtSensor(Dht22Driver& device, Channel channel): device_{device}, channel_{channel} {}
  void begin() override { device_.begin(); }
  void update() override {
    value_ = channel_ == Channel::Temperature ? device_.readTemperature() : device_.readHumidity();
  }
  float value() const override { return value_; }
};

// 3. Clock and rule interface.
class IClock {
public:
  virtual void update(uint32_t now) = 0;
  virtual uint16_t minuteOfDay() const = 0;
  virtual ~IClock() = default;
};
class SoftwareClock final : public IClock {
  uint32_t previous_{0}, remainder_{0};
  uint16_t minute_{Config::startMinute};
public:
  void update(uint32_t now) override {
    const uint32_t elapsed = now - previous_;
    previous_ = now;
    const uint32_t total = remainder_ + elapsed % 60000UL;
    minute_ = (minute_ + elapsed / 60000UL + total / 60000UL) % 1440UL;
    remainder_ = total % 60000UL;
  }
  uint16_t minuteOfDay() const override { return minute_; }
  void setTime(uint16_t minute) { minute_ = minute; remainder_ = 0; previous_ = millis(); }
};
class IRule {
public:
  virtual void evaluate(uint32_t now, bool daytime) = 0;
  virtual ~IRule() = default;
};
// Schmitt trigger: separate activation and deactivation thresholds.
class Threshold {
  bool active_{false};
public:
  bool low(float value, float limit, float gap) {
    active_ = isfinite(value) && (active_ ? value < limit + gap : value < limit);
    return active_;
  }
  bool high(float value, float limit, float gap) {
    active_ = isfinite(value) && (active_ ? value > limit - gap : value > limit);
    return active_;
  }
};
class LightRule final : public IRule {
  ISensor& sensor_; IActuator& lamp_; const ClimateProfile& p_; Threshold dark_;
public:
  LightRule(ISensor& s, IActuator& a, const ClimateProfile& p): sensor_{s}, lamp_{a}, p_{p} {}
  void evaluate(uint32_t, bool daytime) override {
    if (dark_.low(sensor_.value(), p_.minLight, p_.percentHysteresis) && daytime) lamp_.request();
  }
};
class TemperatureRule final : public IRule {
  ISensor& sensor_; IActuator& fan_; IActuator& heater_; const ClimateProfile& p_;
  Threshold cold_, hot_;
public:
  TemperatureRule(ISensor& s, IActuator& fan, IActuator& heater, const ClimateProfile& p): sensor_{s}, fan_{fan}, heater_{heater}, p_{p} {}
  void evaluate(uint32_t, bool) override {
    const float t = sensor_.value();
    const bool cold = cold_.low(t, p_.minTemp, p_.tempHysteresis);
    const bool hot = hot_.high(t, p_.maxTemp, p_.tempHysteresis);
    if (cold && !hot) { heater_.request(); fan_.request(); }
    if (hot) fan_.request();
  }
};
class HumidityRule final : public IRule {
  ISensor& sensor_; IActuator& fan_; const ClimateProfile& p_; Threshold humid_;
public:
  HumidityRule(ISensor& s, IActuator& fan, const ClimateProfile& p): sensor_{s}, fan_{fan}, p_{p} {}
  void evaluate(uint32_t, bool) override {
    if (humid_.high(sensor_.value(), p_.maxHumidity, p_.percentHysteresis)) fan_.request();
  }
};
class WateringRule final : public IRule {
  ISensor& sensor_; IActuator& pump_; const ClimateProfile& p_;
  enum class State { Idle, Watering, Soaking };
  State state_{State::Idle}; uint32_t since_{0}; Threshold dry_;
public:
  WateringRule(ISensor& s, IActuator& pump, const ClimateProfile& p): sensor_{s}, pump_{pump}, p_{p} {}
  void evaluate(uint32_t now, bool) override {
    const bool dry = dry_.low(sensor_.value(), p_.minSoil, p_.percentHysteresis);
    if (state_ == State::Watering && (!dry || now - since_ >= p_.wateringMs)) {
      state_ = State::Soaking; since_ = now;
    }
    if (state_ == State::Soaking && now - since_ >= p_.soakMs) state_ = State::Idle;
    if (state_ == State::Idle && dry) { state_ = State::Watering; since_ = now; }
    if (state_ == State::Watering) pump_.request();
  }
};
class VentilationRule final : public IRule {
  IActuator& fan_; const ClimateProfile& p_;
  uint32_t since_{0}; bool running_{false}, wasDay_{false};
public:
  VentilationRule(IActuator& fan, const ClimateProfile& p): fan_{fan}, p_{p} {}
  void evaluate(uint32_t now, bool daytime) override {
    if (!daytime) { running_ = false; wasDay_ = false; return; }
    if (!wasDay_) { since_ = now; wasDay_ = true; }
    if (running_ && now - since_ >= p_.ventDurationMs) { running_ = false; since_ = now; }
    if (!running_ && now - since_ >= p_.ventPeriodMs - p_.ventDurationMs) { running_ = true; since_ = now; }
    if (running_) fan_.request();
  }
};

// 4. Generic controller: independent of concrete hardware and rules.
template <size_t S, size_t A, size_t R>
class Greenhouse final {
  ISensor* const (&sensors_)[S]; IActuator* const (&actuators_)[A]; IRule* const (&rules_)[R];
  IClock& clock_; const ClimateProfile& p_;
  uint32_t lastSample_{0}; bool first_{true};
public:
  Greenhouse(ISensor* const (&s)[S], IActuator* const (&a)[A], IRule* const (&r)[R], IClock& clock, const ClimateProfile& p): sensors_{s}, actuators_{a}, rules_{r}, clock_{clock}, p_{p} {}
  void begin() {
    for (auto* actuator : actuators_) actuator->begin();
    for (auto* sensor : sensors_) sensor->begin();
  }
  void update(uint32_t now) {
    clock_.update(now);
    if (first_ || now - lastSample_ >= Config::sampleMs) {
      first_ = false; lastSample_ = now;
      for (auto* sensor : sensors_) sensor->update();
    }
    const auto minute = clock_.minuteOfDay();
    const bool daytime = p_.dayStart < p_.dayEnd ?
      minute >= p_.dayStart && minute < p_.dayEnd :
      minute >= p_.dayStart || minute < p_.dayEnd;
    for (auto* actuator : actuators_) actuator->reset();
    for (auto* rule : rules_) rule->evaluate(now, daytime);
    for (auto* actuator : actuators_) actuator->apply();
  }
};
// 5. Composition root: all hardware and algorithms are visible here.
Dht22Driver dht{Config::dhtPin};
DhtSensor temperature{dht, DhtSensor::Channel::Temperature};
DhtSensor airHumidity{dht, DhtSensor::Channel::Humidity};
AnalogSensor soilHumidity{Config::soilPin, Config::soilDry, Config::soilWet};
AnalogSensor illumination{Config::lightPin, Config::lightDark, Config::lightBright};
Relay fan{Config::fanPin, Config::activeLow};
Relay heater{Config::heaterPin, Config::activeLow};
Relay lamp{Config::lampPin, Config::activeLow};
Relay pump{Config::pumpPin, Config::activeLow};
LightRule lighting{illumination, lamp, climate};
WateringRule watering{soilHumidity, pump, climate};
TemperatureRule temperatureControl{temperature, fan, heater, climate};
HumidityRule humidityControl{airHumidity, fan, climate};
VentilationRule scheduledVentilation{fan, climate};
SoftwareClock clockSource;
ISensor* const sensors[]{&temperature, &airHumidity, &soilHumidity, &illumination};
IActuator* const actuators[]{&fan, &heater, &lamp, &pump};
IRule* const rules[]{&lighting, &watering, &temperatureControl, &humidityControl, &scheduledVentilation};
Greenhouse<sizeof(sensors)/sizeof(sensors[0]), sizeof(actuators)/sizeof(actuators[0]), sizeof(rules)/sizeof(rules[0])> greenhouse{sensors, actuators, rules, clockSource, climate};
// 6. Serial Monitor interface (9600 baud, Newline).
void printStatus() {
  const uint16_t minute = clockSource.minuteOfDay();
  Serial.print(F("Time: ")); Serial.print(minute / 60); Serial.print(':');
  if (minute % 60 < 10) Serial.print('0');
  Serial.println(minute % 60);
  Serial.print(F("Temperature C: ")); Serial.println(temperature.value());
  Serial.print(F("Air humidity %: ")); Serial.println(airHumidity.value());
  Serial.print(F("Soil %: ")); Serial.println(soilHumidity.value());
  Serial.print(F("Light %: ")); Serial.println(illumination.value());
  Serial.print(F("Fan: ")); Serial.println(fan.isOn());
  Serial.print(F("Heater: ")); Serial.println(heater.isOn());
  Serial.print(F("Lamp: ")); Serial.println(lamp.isOn());
  Serial.print(F("Pump: ")); Serial.println(pump.isOn());
}
void printHelp() {
  Serial.println(F("Commands: help, status, tomato, cucumber, time HH:MM"));
}
void executeCommand(const char* cmd) {
  if (!strcmp(cmd, "status")) printStatus();
  else if (!strcmp(cmd, "help")) printHelp();
  else if (!strcmp(cmd, "tomato")) { climate = tomato; Serial.println(F("Tomato profile")); }
  else if (!strcmp(cmd, "cucumber")) { climate = cucumber; Serial.println(F("Cucumber profile")); }
  else if (strlen(cmd) == 10 && !strncmp(cmd, "time ", 5) && cmd[7] == ':' &&
           cmd[5] >= '0' && cmd[5] <= '9' && cmd[6] >= '0' && cmd[6] <= '9' &&
           cmd[8] >= '0' && cmd[8] <= '9' && cmd[9] >= '0' && cmd[9] <= '9') {
    const int h = (cmd[5]-'0')*10 + cmd[6]-'0';
    const int m = (cmd[8]-'0')*10 + cmd[9]-'0';
    if (h < 24 && m < 60) { clockSource.setTime(h*60+m); Serial.println(F("Time updated")); }
    else Serial.println(F("Invalid time"));
  } else Serial.println(F("Unknown command. Type help."));
}
void readCommands() {
  static char buffer[32]{};
  static uint8_t length = 0;
  static bool overflow = false;
  for (uint8_t i = 0; i < 32 && Serial.available(); ++i) {
    const char c = Serial.read();
    if (c == '\r') continue;
    if (c == '\n') {
      buffer[length] = '\0';
      if (overflow) Serial.println(F("Command too long"));
      else if (length) executeCommand(buffer);
      length = 0; overflow = false;
    } else if (length < sizeof(buffer)-1 && !overflow) buffer[length++] = c;
    else overflow = true;
  }
}
void setup() {
  greenhouse.begin();
  Serial.begin(9600);
  printHelp();
}
void loop() {
  greenhouse.update(millis());
  readCommands();
  static uint32_t lastReport = 0;
  const uint32_t now = millis();
  if (now - lastReport >= 5000UL) { lastReport = now; printStatus(); }
}
