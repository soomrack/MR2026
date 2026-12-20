#include <Arduino.h>
#include <DHT.h>
#include <Wire.h>
#include <RTClib.h>

class Sensor                                            // SENSORS
{
private:
    float value = NAN;                                  // None для не корректных показаний

public:
    virtual float read() = 0;

    void update()
    {
        value = read();
    }

    float get_value() const
    {
        return value;
    }
};


class TemperatureSensor : public Sensor
{
private:
    DHT& dht;

public:
    TemperatureSensor(DHT& device) : dht(device)
    {
    }

    float read() override
    {
        return dht.readTemperature();
    }
};


class HumiditySensor : public Sensor
{
private:
    DHT& dht;

public:
    HumiditySensor(DHT& device) : dht(device)
    {
    }

    float read() override
    {
        return dht.readHumidity();
    }
};


class AnalogSensor : public Sensor {
private:
    int pin;
    int raw_min;                                            // 0% - показание АЦП
    int raw_max;
public:
    AnalogSensor(int number, int min, int max) : pin(number), raw_min(min), raw_max(max) {}
    float read() override;
};


float AnalogSensor::read()
    {
        int raw = analogRead(pin);

        float percent = 100.0f * (raw_min - raw) / (raw_min - raw_max);

        return constrain(percent, 0.0f, 100.0f);            // ограничение диапазона
    }


class Actuator                                              // ACTUATORS
{
private:
    bool state = false;

public:
    void on() {state = true;}

    void off() {state = false;}

    bool get_state() const {return state;}

    virtual void begin() = 0;                               // иницилизация

    virtual void power() = 0;                               // физ выполнение команды
};

class DigitalActuator : public Actuator
{
private:
    int pin;

public:
    DigitalActuator(int number) : pin(number)
    {
    }

    void begin() override
    {
        pinMode(pin, OUTPUT);                               // настройка выводы
        digitalWrite(pin, LOW);
    }

    void power() override
    {
        digitalWrite(pin, get_state());
    }
};

struct Climate                                              // CLIMATE
{
    float temperature_min = 22.0;
    float temperature_max = 28.0;

    float air_humidity_max = 70.0;
    float soil_moisture_min = 35.0;
    float light_min = 40.0;

    float temperature_hysteresis = 1.0;
    float humidity_hysteresis = 5.0;

    int day_start = 8;
    int day_end = 22;

    unsigned long ventilation_period = 60;
    unsigned long ventilation_duration = 2;

    unsigned long watering_duration = 5000;                 // 5 сек
    unsigned long watering_pause = 30000;                   // 30 сек
};

Climate make_cool_climate()
{
    Climate settings;

    settings.temperature_min = 18.0;
    settings.temperature_max = 25.0;

    settings.air_humidity_max = 80.0;
    settings.soil_moisture_min = 50.0;
    settings.light_min = 30.0;

    settings.day_end = 20;

    return settings;
}

// CLOCK

class Clock
{
private:
    RTC_DS3231 rtc;

    bool valid = false;
    int hour = 0;
    int minute = 0;

public:
    void begin()
    {
        valid = rtc.begin();

        if (valid && rtc.lostPower())                                   // переустанавлием время/дату компиляции
        {
            rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
        }
    }

    void update()
    {
        if (valid)
        {
            DateTime now = rtc.now();

            hour = now.hour();
            minute = now.minute();
        }
    }

    int get_hour() const
    {
        return hour;
    }

    int get_minute() const
    {
        return minute;
    }

    bool is_day(const Climate& climate) const                           // проверка дневного времени
    {
        return valid &&
               hour >= climate.day_start &&
               hour < climate.day_end;
    }
};

class Regulator                                                         // REGULATOR
{
public:
    virtual void update() = 0;
};

class TemperatureControl : public Regulator
{
private:
    const Sensor& thermometer;

    Actuator& fan;
    Actuator& heater;

    const Climate& climate;

    bool heating = false;
    bool cooling = false;

public:
    TemperatureControl(const Sensor& sensor, Actuator& fan_device,
                       Actuator& heater_device, const Climate& settings)
        : thermometer(sensor),
          fan(fan_device),
          heater(heater_device),
          climate(settings)
    {
    }

    void update() override
    {
        float t = thermometer.get_value();                                          // запрос температуры

        if (isnan(t))
        {
            heating = false;
            cooling = false;
            return;
        }

        // Heating

        if (t < climate.temperature_min)
        {
            heating = true;
        }
        else if (t >= climate.temperature_min + climate.temperature_hysteresis)
        {
            heating = false;
        }

        // Cooling

        if (t > climate.temperature_max)
        {
            cooling = true;
        }
        else if (t <= climate.temperature_max - climate.temperature_hysteresis)
        {
            cooling = false;
        }

        // Actuator requests

        if (heating)
        {
            heater.on();
            fan.on();
        }

        if (cooling)
        {
            fan.on();
        }
    }
};

class HumidityControl : public Regulator
{
private:
    const Sensor& humidity;
    Actuator& fan;
    const Climate& climate;

    bool ventilation = false;

public:
    HumidityControl(const Sensor& sensor,
                    Actuator& fan_device,
                    const Climate& settings)
        : humidity(sensor),
          fan(fan_device),
          climate(settings)
    {
    }

    void update() override
    {
        float h = humidity.get_value();

        if (isnan(h))
        {
            ventilation = false;
            return;
        }

        if (h > climate.air_humidity_max)
        {
            ventilation = true;
        }
        else if (h <= climate.air_humidity_max - climate.humidity_hysteresis)
        {
            ventilation = false;
        }

        if (ventilation)
        {
            fan.on();
        }
    }
};

class LightControl : public Regulator
{
private:
    const Sensor& light;
    Actuator& lamp;

    const Clock& clock;
    const Climate& climate;

public:
    LightControl(const Sensor& sensor, Actuator& lamp_device, 
                const Clock& time, const Climate& settings)
        : light(sensor),
          lamp(lamp_device),
          clock(time),
          climate(settings)
    {
    }

    void update() override
    {
        float l = light.get_value();

        if (clock.is_day(climate) && l < climate.light_min)
        {
            lamp.on();}
    }
};


class WateringControl : public Regulator
{
private:
    const Sensor& soil;
    Actuator& pump;
    const Climate& climate;

    bool watering = false;
    bool waiting = false;

    unsigned long changed_at = 0;

public:
    WateringControl(const Sensor& sensor, Actuator& pump_device, const Climate& settings)
        : soil(sensor),
          pump(pump_device),
          climate(settings)
    {
    }

    void update() override
    {
        float s = soil.get_value();
        unsigned long now = millis();

        if (watering)
        {
            if (now - changed_at >= climate.watering_duration
                || s >= climate.soil_moisture_min || isnan(s))
            {
                watering = false;
                waiting = true;
                changed_at = now;
            }
        }
        else                                                                // проверка окончания паузы
        {
            if (waiting &&
                now - changed_at >= climate.watering_pause)
            {
                waiting = false;
            }

            if (!waiting && !isnan(s) && s < climate.soil_moisture_min)
            {
                watering = true;
                changed_at = now;
            }
        }

        if (watering)
        {
            pump.on();
        }
    }
};


class VentilationControl : public Regulator
{
private:
    Actuator& fan;

    const Clock& clock;
    const Climate& climate;

public:
    VentilationControl(Actuator& fan_device,
                       const Clock& time,
                       const Climate& settings)
        : fan(fan_device),
          clock(time),
          climate(settings)
    {
    }

    void update() override
    {
        if (!clock.is_day(climate)) return;

        if (climate.ventilation_period == 0)
        {
            return;
        }

        unsigned long minutes =
            clock.get_hour() * 60UL
            + clock.get_minute()
            - climate.day_start * 60UL;

        if (minutes % climate.ventilation_period                // проветриваю каждый час первые 2 минуты
            < climate.ventilation_duration)
        {
            fan.on();
        }
    }
};


// OBJECTS

DHT dht(2, DHT22);

TemperatureSensor thermometer(dht);
HumiditySensor air_humidity(dht);

AnalogSensor soil_moisture(A0, 550, 361);
AnalogSensor light(A1, 1011, 76);

DigitalActuator fan(5);
DigitalActuator heater(6);
DigitalActuator lamp(7);
DigitalActuator pump(8);

const Climate climate_warm{};
const Climate climate_cool = make_cool_climate();

Climate climate = climate_warm;                                 // выбираю климат

Clock clock;

TemperatureControl temperature_control(
    thermometer, fan, heater, climate
);

HumidityControl humidity_control(
    air_humidity, fan, climate
);

LightControl light_control(
    light, lamp, clock, climate
);

WateringControl watering_control(
    soil_moisture, pump, climate
);

VentilationControl ventilation_control(
    fan, clock, climate
);

Sensor* sensors[] =
{
    &thermometer,
    &air_humidity,
    &soil_moisture,
    &light
};

Actuator* actuators[] =
{
    &fan,
    &heater,
    &lamp,
    &pump
};

Regulator* regulators[] =
{
    &temperature_control,
    &humidity_control,
    &light_control,
    &watering_control,
    &ventilation_control
};


// FUNCTIONS

void print_sensor(const char* name, const Sensor& sensor)
{
    Serial.print(name);
    Serial.print(": ");
    Serial.println(sensor.get_value());
}

void print_actuator(const char* name, const Actuator& actuator)
{
    Serial.print(name);
    Serial.print(": ");

    if (actuator.get_state()) {Serial.println("ON");}

    else {Serial.println("OFF");}
}

// MAIN

void setup()
{
    Serial.begin(9600);

    dht.begin();

    pinMode(A0, INPUT);
    pinMode(A1, INPUT);

    for (Actuator* actuator : actuators)
    {actuator->begin();}

    clock.begin();
}




void loop()
{
    static unsigned long last_update = 0;
    static bool first_update = true;

    unsigned long now = millis();

    bool new_measurement = first_update || now - last_update >= 2500;                   // опрос каждые 2,5 с

    if (new_measurement)                                                                // Читаю показания
    {
        first_update = false;
        last_update = now;

        for (Sensor* sensor : sensors)
        {
            sensor->update();
        }

        clock.update();
    }

    for (Actuator* actuator : actuators)                                                // сбрасываю
    {
        actuator->off();
    }


    for (Regulator* regulator : regulators)
    {
        regulator->update();
    }

    if (pump.get_state()) {heater.off();}

    // Applying states

    for (Actuator* actuator : actuators)
    {
        actuator->power();
    }

    // Printing measurements

    if (new_measurement)
    {
        Serial.println("--------------------");

        Serial.print("Time: ");
        Serial.print(clock.get_hour());
        Serial.print(":");
        Serial.println(clock.get_minute());

        Serial.print("Day mode: ");
        Serial.println(clock.is_day(climate));

        print_sensor("Temperature C", thermometer);
        print_sensor("Air humidity %", air_humidity);
        print_sensor("Soil moisture %", soil_moisture);
        print_sensor("Light %", light);

        print_actuator("Fan", fan);
        print_actuator("Heater", heater);
        print_actuator("Lamp", lamp);
        print_actuator("Pump", pump);
    }
}


/*
#include <Arduino.h>

int pins[] = {5, 6, 7, 8};

void setup()
{
    for (int pin : pins)
    {
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);
    }
}

void loop()
{
    for (int pin : pins)
    {
        digitalWrite(pin, HIGH);
        delay(1000);
        digitalWrite(pin, LOW);
    }
}
*/