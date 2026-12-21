#include <DHT.h>

const int minTemp = 20;
const int maxTemp = 27;
const int maxHum = 75;
const int minSoil = 40;
const int minLight = 35;

class Sensor {
public:
  virtual void begin() {}
  virtual void read(unsigned long now) = 0;
  virtual void report() const = 0;
};

class Actuator {
public:
  virtual void begin() = 0;
  virtual void set(bool on) = 0;
  virtual void report() const = 0;
};

class Rule {
public:
  virtual void apply(unsigned long now) = 0;
};

class Led : public Actuator {
  byte pin;
  const char* name;
  bool active = false;
public:
  Led(byte p, const char* label)
    : pin(p), name(label) {}

  void begin() override {
    pinMode(pin, OUTPUT);
    set(false);
  }

  void set(bool on) override {
    active = on;
    digitalWrite(pin, on ? HIGH : LOW);
  }

  void report() const override {
    if (active) {
      Serial.print(' ');
      Serial.print(name);
    }
  }
};

class PercentSensor : public Sensor {
public:
  virtual int value() const = 0;
};

class AnalogSensor : public PercentSensor {
  byte pin;
  const char* label;
  const char* input;
  int lowPoint, highPoint;
  unsigned long period, last = 0;
  int raw = 0, percent = 0;
public:
  AnalogSensor(byte p, const char* text,
               const char* channel, int a, int b,
               unsigned long ms)
    : pin(p), label(text), input(channel),
      lowPoint(a), highPoint(b), period(ms) {}

  void read(unsigned long now) override {
    if (now - last < period) return;
    last = now;
    analogRead(pin);
    raw = analogRead(pin);
    long v = map(raw, lowPoint, highPoint, 0, 100);
    percent = constrain(v, 0, 100);
  }

  int value() const override { return percent; }
  int rawLimit(int percentLimit) const {
    return map(percentLimit, 0, 100, lowPoint, highPoint);
  }

  void report() const override {
    Serial.print(label);
    Serial.print(percent);
    Serial.print(input);
    Serial.print(raw);
  }
};

class Reading {
  float current = NAN;
  byte errors = 0;
public:
  void update(float sample) {
    if (!isnan(sample)) {
      current = sample;
      errors = 0;
    } else {
      if (errors < 5) errors++;
      if (errors >= 5) current = NAN;
    }
  }

  float value() const { return current; }
};

class AirSensor : public Sensor {
public:
  virtual float temperature() const = 0;
  virtual float humidity() const = 0;
};

class DhtAir : public AirSensor {
  DHT dht;
  Reading temp, hum;
  unsigned long last = 0;
public:
  DhtAir(byte pin) : dht(pin, DHT11) {}
  void begin() override { dht.begin(); }

  void read(unsigned long now) override {
    if (now - last < 2100UL) return;
    last = now;
    temp.update(dht.readTemperature());
    hum.update(dht.readHumidity());
  }

  float temperature() const override {
    return temp.value();
  }
  float humidity() const override {
    return hum.value();
  }

  void report() const override {
    Serial.print(F(" t="));
    Serial.print(temperature(), 1);
    Serial.print(F(" hum="));
    Serial.print(humidity(), 1);
    if (isnan(temperature()) || isnan(humidity()))
      Serial.print(F(" DHT_ERROR"));
  }
};

class VirtualSensor {
  float sample = NAN;
public:
  void set(float v) { sample = v; }
  float value() const { return sample; }
};

class SensorGroup {
  VirtualSensor second, third;
  float first = NAN, control = NAN, mean = NAN, deviation = NAN;
  byte count = 0;
public:
  void update(float a, float b, float c) {
    first = a;
    second.set(b);
    third.set(c);
    float samples[] = {first, second.value(), third.value()};
    float valid[3];
    count = 0;
    float sum = 0;
    for (float v : samples) {
      if (isnan(v) || v < 0 || v > 100) continue;
      valid[count++] = v;
      sum += v;
    }
    mean = control = deviation = NAN;
    if (!count) return;
    mean = sum / count;
    control = mean;
    if (count < 2) return;
    float total = 0;
    for (byte i = 0; i < count; i++)
      total += fabs(valid[i] - mean);
    deviation = total / count;
    if (count == 3) {
      float low = min(valid[0], min(valid[1], valid[2]));
      float high = max(valid[0], max(valid[1], valid[2]));
      control = sum - low - high;
    }
  }

  float value() const { return control; }

  void report() const {
    Serial.print(first, 0);
    Serial.print('/');
    Serial.print(second.value(), 0);
    Serial.print('/');
    Serial.print(third.value(), 0);
    Serial.print(F(" avg="));
    Serial.print(mean, 1);
    Serial.print(F(" mad="));
    Serial.print(deviation, 1);
    Serial.print(F(" use="));
    Serial.print(control, 1);
  }
};

class Model : public PercentSensor {
  PercentSensor& source;
  AirSensor& air;
  byte scenario = 0;
public:
  Model(PercentSensor& l, AirSensor& a) : source(l), air(a) {}
  SensorGroup lights, humidity;
  int value() const override {
    float v = lights.value();
    return isnan(v) ? 100 : int(v);
  }
  float temperature = NAN;
  void select(byte n) { scenario = n; }
  bool simulated() const { return scenario != 0; }

  void read(unsigned long) override {
    int l = source.value();
    float h = air.humidity(), t = air.temperature();
    temperature = simulated() ? 25 : t;
    switch (scenario) {
      case 1:
        lights.update(65, 66, 64);
        humidity.update(77, 78, 79);
        break;
      case 2:
        lights.update(23, 24, 96);
        humidity.update(82, 83, 84);
        break;
      case 3:
        lights.update(20, 22, 24);
        humidity.update(91, 92, 93);
        break;
      case 4:
        lights.update(70, 72, 0);
        humidity.update(58, 60, 99);
        break;
      case 5:
        lights.update(20, NAN, 24);
        humidity.update(NAN, 80, 84);
        break;
      default:
        lights.update(l, NAN, NAN);
        humidity.update(h, NAN, NAN);
    }
  }

  void report() const override {
    if (!simulated()) {
      Serial.print(F(" LIVE"));
      return;
    }
    Serial.print(F(" SIM="));
    Serial.print(scenario);
    Serial.print(F(" T=25 L="));
    lights.report();
    Serial.print(F(" H="));
    humidity.report();
  }
};

class VirtualFan : public Actuator {
  const char* name;
  bool running = false;
public:
  VirtualFan(const char* label) : name(label) {}
  void begin() override { running = false; }
  void set(bool on) override { running = on; }
  void report() const override {
    if (running) {
      Serial.print(' ');
      Serial.print(name);
    }
  }
};

class Ventilation {
  Actuator& indicator;
  Actuator* fans[3];
  byte lead = 0, active = 0;
public:
  Ventilation(Actuator& led, Actuator& a, Actuator& b, Actuator& c)
    : indicator(led), fans{&a, &b, &c} {}

  void setLevel(byte requested) {
    if (active && !requested) lead = (lead + 1) % 3;
    active = requested;
    for (byte i = 0; i < 3; i++)
      fans[(lead + i) % 3]->set(i < active);
    indicator.set(active > 0);
  }

  void report() const {
    Serial.print(F(" fans="));
    Serial.print(active);
    for (Actuator* fan : fans) fan->report();
  }
};

class Demand {
  byte level = 0;
public:
  byte update(float value, int base, int step, int gap) {
    if (isnan(value)) return level = 0;
    while (level < 3 && value > base + step * level) level++;
    while (level > 0 && value <= base + step * (level - 1) - gap)
      level--;
    return level;
  }
};


class Clock {
public:
  static int minutes(unsigned long now) {
    return (540 + now / 60000UL) % 1440;
  }
  static bool night(unsigned long now) {
    int hour = minutes(now) / 60;
    return hour < 7 || hour >= 22;
  }
};

class Watering : public Rule {
  PercentSensor& soil;
  Actuator& pump;
public:
  Watering(PercentSensor& s, Actuator& p)
    : soil(s), pump(p) {}

  void apply(unsigned long) override {
    pump.set(soil.value() < minSoil);
  }
};

class Lighting : public Rule {
  PercentSensor& light;
  Actuator& lamp;
  int threshold = minLight;
  bool on = false;
public:
  Lighting(PercentSensor& s, Actuator& a)
    : light(s), lamp(a) {}

  void command(char key) {
    if (key == '+') threshold += 5;
    if (key == '-') threshold -= 5;
    threshold = constrain(threshold, 5, 75);
  }

  int limit() const { return threshold; }

  void apply(unsigned long now) override {
    int level = light.value();
    if (Clock::night(now) || level >= threshold + 5)
      on = false;
    else if (level < threshold)
      on = true;
    lamp.set(on);
  }
};

class AirControl : public Rule {
  Model& model;
  Ventilation& fans;
  Actuator& heater;
  Demand heatDemand, humidityDemand;
  bool cold = false;
public:
  AirControl(Model& m, Ventilation& f, Actuator& h)
    : model(m), fans(f), heater(h) {}

  void apply(unsigned long now) override {
    float t = model.temperature;
    float h = model.humidity.value();
    if (t < minTemp) cold = true;
    if (isnan(t) || t >= minTemp + 1) cold = false;
    byte hot = heatDemand.update(t, maxTemp, 2, 1);
    byte damp = humidityDemand.update(h, maxHum, 5, 5);
    bool airing = !Clock::night(now) &&
                  Clock::minutes(now) % 60 < 10;
    byte level = max(hot, damp);
    if (cold || airing) level = max(level, 1);
    fans.setLevel(level);
    heater.set(cold || (damp && t < maxTemp - 2));
  }
};
DhtAir air(2);
AnalogSensor soil(A0, " soil=", " A0=", 157, 120, 2100);
AnalogSensor light(A1, " light=", " A1=", 320, 520, 0);

Led fan(5, "fan");
Led heater(6, "heater");
Led lamp(7, "lamp");
Led pump(8, "pump");

Model model(light, air);
VirtualFan fan1("F1"), fan2("F2"), fan3("F3");
Ventilation ventilation(fan, fan1, fan2, fan3);
Lighting lighting(model, lamp);
Watering watering(soil, pump);
AirControl climate(model, ventilation, heater);

Sensor* sensors[] = {&air, &soil, &light, &model};
Actuator* devices[] = {&fan, &heater, &lamp, &pump};
Rule* rules[] = {&lighting, &watering, &climate};

void setup() {
  Serial.begin(9600);
  Serial.println(F("teplica start"));
  for (Sensor* sensor : sensors)
    sensor->begin();
  for (Actuator* device : devices)
    device->begin();

  for (Actuator* device : devices) {
    Serial.print(F("LED test"));
    device->set(true);
    device->report();
    Serial.println();
    delay(1000);
    device->set(false);
  }
  Serial.println(F("test complete"));
  Serial.println(F("0=LIVE 1/2/3=fan stages 4=outlier 5=missing"));
}

void printState(unsigned long now) {
  int m = Clock::minutes(now);
  Serial.print(m / 60);
  Serial.print(':');
  if (m % 60 < 10) Serial.print('0');
  Serial.print(m % 60);
  Serial.print(Clock::night(now) ? " night HW" : " day HW");
  for (Sensor* sensor : sensors)
    sensor->report();
  ventilation.report();
  Serial.print(F(" light<"));
  Serial.print(lighting.limit());
  Serial.print(F("% A1<"));
  Serial.print(light.rawLimit(lighting.limit()));
  Serial.print(F(" |"));
  for (Actuator* device : devices)
    device->report();
  Serial.println();
}

void loop() {
  static unsigned long lastPrint = 0;
  unsigned long now = millis();
  if (Serial.available() > 0) {
    char key = Serial.read();
    if (key >= '0' && key <= '5') model.select(key - '0');
    else lighting.command(key);
  }

  for (Sensor* sensor : sensors)
    sensor->read(now);
  for (Rule* rule : rules)
    rule->apply(now);

  if (now - lastPrint >= 500UL) {
    lastPrint = now;
    printState(now);
  }
  delay(100);
}
