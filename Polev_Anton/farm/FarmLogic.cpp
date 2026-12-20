#include "FarmController.h"

FarmController::FarmController(const ClimateSettings& settings, AirSensor& air, LightSensor& light, SoilSensor& soil, DigitalOutput& pump,
  VentFan (&fan_group)[5], AirHeater (&heater_group)[5], DigitalOutput& lamp)
  : climate(settings), air_sensor(air), light_sensor(light), soil_sensor(soil), heater_group(heater_group), fans(fan_group), water_pump(pump), plant_light(lamp) {
}

void FarmController::begin() {
  light_sensor.begin();
  soil_sensor.begin();

  water_pump.begin();
  plant_light.begin();

  for (uint8_t i = 0; i < 5; i++) {
    fans[i].begin();
    heater_group[i].begin();
  }

  Serial.begin(9600);
  previous_tick_ms = millis();
  last_log_ms = previous_tick_ms;
}

void FarmController::update() {
  AirReading air = air_sensor.read(millis(), climate.air_read_interval_ms);
  uint16_t soil_adc = soil_sensor.read();
  float light_adc = light_sensor.read();
  uint32_t now_ms = millis();

  advance_clock(now_ms);
  bool daytime = cycle_ms < climate.day_ms;

  update_fans(air);
  update_heaters(air);

  // Как в исходной программе, первый вентилятор обеспечивает обдув при нагреве.
  if (heater_active[0] && climate.fan_count > 0) {
    fans[0].request_on();
  }

  Conditions conditions = evaluate(air, soil_adc, light_adc);

  update_lighting(daytime, conditions.dark);
  update_irrigation(conditions.soil_dry);
  update_humidity(conditions.humidity);
  update_airing(daytime);

  // Сначала собираем все запросы, затем переключаем выходы.
  water_pump.apply();
  plant_light.apply();

  for (uint8_t i = 0; i < 5; i++) {
    fans[i].apply();
    heater_group[i].apply();
  }

  log_changes(conditions);
  log_readings(now_ms, daytime, air, soil_adc, light_adc);
}

void FarmController::update_fans(const AirReading& air) {
  if (!air.valid) {
    return;
  }

  for (uint8_t i = 0; i < climate.fan_count && i < 5; i++) {
    if (air.temperature_c >= climate.fan_on_c[i]) {
      fans[i].request_on();
    }
  }
}

void FarmController::update_heaters(const AirReading& air) {
  for (uint8_t i = 0; i < 5; i++) {
    if (!air.valid || i >= climate.heater_count) {
      heater_active[i] = false;
    } else if (air.temperature_c <= climate.heater_on_c[i]) {
      heater_active[i] = true;
    } else if (air.temperature_c >= climate.heater_off_c[i]) {
      heater_active[i] = false;
    }

    // Между порогами сохраняется прежнее состояние этой ступени.
    if (heater_active[i]) {
      heater_group[i].request_on();
    }
  }
}

void FarmController::advance_clock(uint32_t now_ms) {
  uint32_t elapsed_ms = now_ms - previous_tick_ms;
  uint32_t duration_ms = climate.day_ms + climate.night_ms;
  uint32_t next_ms = cycle_ms + elapsed_ms % duration_ms;

  previous_tick_ms = now_ms;

  if (elapsed_ms >= duration_ms || next_ms >= duration_ms) {
    watered_today = false;
    watering_now = false;
  }

  cycle_ms = next_ms % duration_ms;
}

uint16_t FarmController::display_minute() const {
  const uint16_t minutes_per_day = 1440;
  const uint16_t start_minute = 480;  // 08:00

  uint32_t duration_ms = climate.day_ms + climate.night_ms;
  uint64_t elapsed_minutes = cycle_ms;
  elapsed_minutes = elapsed_minutes * minutes_per_day / duration_ms;

  return (start_minute + elapsed_minutes) % minutes_per_day;
}

bool FarmController::is_in_window(uint32_t start_ms, uint32_t duration_ms) const {
  if (cycle_ms < start_ms) {
    return false;
  }

  return cycle_ms - start_ms < duration_ms;
}

FarmController::Conditions FarmController::evaluate(const AirReading& air, uint16_t soil_adc, float light_adc) {
  Conditions result;
  result.temperature = Level::unavailable;
  result.humidity = Level::unavailable;

  if (air.valid) {
    if (air.temperature_c >= climate.fan_on_c[0]) {
      result.temperature = Level::high;
    } else if (heater_active[0]) {
      result.temperature = Level::low;
    } else {
      result.temperature = Level::normal;
    }

    if (air.humidity_pct >= climate.humidity_high_pct) {
      result.humidity = Level::high;
    } else if (air.humidity_pct <= climate.humidity_low_pct) {
      result.humidity = Level::low;
    } else {
      result.humidity = Level::normal;
    }
  }

  if (light_adc <= climate.light_on_adc) {
    dark_now = true;
  } else if (light_adc >= climate.light_off_adc) {
    dark_now = false;
  }

  result.dark = dark_now;
  result.soil_dry = soil_adc >= climate.soil_dry_adc;
  return result;
}

void FarmController::update_lighting(bool daytime, bool dark) {
  if (daytime && dark) {
    plant_light.request_on();
  }
}

void FarmController::update_irrigation(bool soil_dry) {
  bool watering_time = is_in_window(climate.watering_start_ms, climate.watering_duration_ms);

  if (!soil_dry || !watering_time) {
    watering_now = false;
    return;
  }

  if (!watered_today) {
    watered_today = true;
    watering_now = true;
  }

  if (watering_now) {
    water_pump.request_on();
  }
}

void FarmController::update_humidity(Level humidity) {
  if (humidity == Level::high && climate.fan_count > 0) {
    fans[0].request_on();
  }
}

void FarmController::update_airing(bool daytime) {
  bool airing_time = is_in_window(climate.airing_start_ms, climate.airing_duration_ms);

  if (daytime && airing_time && climate.fan_count > 0) {
    fans[0].request_on();
  }
}

void FarmController::print_air_level(Level level) const {
  switch (level) {
    case Level::high:
      Serial.print(F(" выше нормы"));
      break;
    case Level::low:
      Serial.print(F(" ниже нормы"));
      break;
    case Level::normal:
      Serial.print(F(" в норме"));
      break;
    case Level::unavailable:
      Serial.print(F(": нет данных AHT21B"));
      break;
  }
}

void FarmController::print_if_on(const DigitalOutput& device) const {
  if (device.is_on()) {
    device.print_status();
  }
}

void FarmController::log_changes(const Conditions& conditions) {
  if (conditions.temperature != previous_conditions.temperature) {
    Serial.print(F("Температура"));
    print_air_level(conditions.temperature);
    fans[0].print_status();
    heater_group[0].print_status();
    Serial.println();
  }

  if (conditions.humidity != previous_conditions.humidity) {
    Serial.print(F("Влажность воздуха"));
    print_air_level(conditions.humidity);
    fans[0].print_status();
    Serial.println();
  }

  if (conditions.soil_dry != previous_conditions.soil_dry) {
    if (conditions.soil_dry) {
      Serial.print(F("Грунт сухой"));
    } else {
      Serial.print(F("Влажность грунта в норме"));
    }
    water_pump.print_status();
    Serial.println();
  }

  if (conditions.dark != previous_conditions.dark) {
    if (conditions.dark) {
      Serial.print(F("Освещённость низкая"));
    } else {
      Serial.print(F("Освещённость в норме"));
    }
    plant_light.print_status();
    Serial.println();
  }

  previous_conditions = conditions;
}

void FarmController::log_readings(uint32_t now_ms, bool daytime, const AirReading& air, uint16_t soil_adc, float light_adc) {
  if (now_ms - last_log_ms < climate.log_interval_ms) {
    return;
  }

  last_log_ms = now_ms;

  uint16_t minute_of_day = display_minute();
  uint8_t hour = minute_of_day / 60;
  uint8_t minute = minute_of_day % 60;

  if (hour < 10) {
    Serial.print('0');
  }
  Serial.print(hour);
  Serial.print(':');

  if (minute < 10) {
    Serial.print('0');
  }
  Serial.print(minute);

  if (daytime) {
    Serial.print(F(" день"));
  } else {
    Serial.print(F(" ночь"));
  }

  Serial.print(F(" | грунт="));
  Serial.print(soil_adc);
  Serial.print(F(" | свет="));
  Serial.print(light_adc);

  if (air.valid) {
    Serial.print(F(" | температура="));
    Serial.print(air.temperature_c);
    Serial.print(F(" °C | влажность="));
    Serial.print(air.humidity_pct);
    Serial.print('%');
  } else {
    Serial.print(F(" | AHT21B error"));
  }

  print_if_on(water_pump);
  print_if_on(plant_light);

  for (uint8_t i = 0; i < 5; i++) {
    if (fans[i].is_on()) {
      Serial.print(F(" | вентилятор "));
      Serial.print(i + 1);
      Serial.print(F(" включён"));
    }

    if (heater_group[i].is_on()) {
      Serial.print(F(" | нагреватель "));
      Serial.print(i + 1);
      Serial.print(F(" включён"));
    }
  }

  Serial.println();
}