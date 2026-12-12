#pragma once
#include <stdint.h>

struct ClimateSettings {
  float heat_on_c = 18.0;
  float heat_off_c = 20.0;
  float hot_c = 28.0;
  float humidity_high_pct = 80.0;
  float humidity_low_pct = 40.0;

  uint16_t soil_dry_adc = 400;
  float light_on_adc = 50;
  float light_off_adc = 100;

  uint32_t day_ms = 30000;
  uint32_t night_ms = 30000;

  // Начало отсчитывается от старта цикла. Все значения в реальных мс.
  uint32_t watering_start_ms = 5000;
  uint32_t watering_duration_ms = 2500;
  uint32_t airing_start_ms = 25000;
  uint32_t airing_duration_ms = 5000;

  uint32_t air_read_interval_ms = 8000;
  uint32_t log_interval_ms = 1000;

  uint8_t fan_count = 5;     // Сколько вентиляторов участвует в управлении
  uint8_t heater_count = 5;  // Сколько нагревателей участвует в управлении

  float fan_on_c[5] = {28, 30, 32, 34, 36};

  float heater_on_c[5]  = {18, 16, 14, 12, 10};
  float heater_off_c[5] = {20, 18, 16, 14, 12};
};
