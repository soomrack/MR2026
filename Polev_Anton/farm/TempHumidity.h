#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <AHTxx.h>

struct AirReading {
  float temperature_c;
  float humidity_pct;
  bool valid;
};

class AirSensor {
  AHTxx sensor{AHTXX_ADDRESS_X38, AHT2x_SENSOR};
  AirReading last_reading{0.0, 0.0, false};
  uint32_t last_read_ms = 0;
  bool first_read = true;
  bool sensor_ready = false;

public:
  AirReading read(uint32_t now_ms, uint32_t interval_ms) {
    if (not first_read and now_ms - last_read_ms < interval_ms) {
      return last_reading;
    }

    first_read = false;
    last_read_ms = now_ms;
    last_reading.valid = false;

    if (not sensor_ready) {
      sensor_ready = sensor.begin();
      if (not sensor_ready) {
        return last_reading;
      }
    }

    // Оба числа берём из одного замера датчика.
    const float temperature_c = sensor.readTemperature();
    const float humidity_pct = sensor.readHumidity(AHTXX_USE_READ_DATA);

    if (temperature_c == AHTXX_ERROR or humidity_pct == AHTXX_ERROR) {
      sensor_ready = false;
      return last_reading;
    }

    last_reading = {temperature_c, humidity_pct, true};
    return last_reading;
  }
};
