#pragma once

#include "ClimateSettings.h"
#include "TempHumidity.h"
#include "LightSensor.h"
#include "SoilSensor.h"
#include "WaterPump.h"
#include "VentFan.h"
#include "AirHeater.h"
#include "PlantLight.h"

class FarmController {
public:
  FarmController(const ClimateSettings& settings, AirSensor& air, LightSensor& light, SoilSensor& soil, DigitalOutput& pump,
      VentFan (&fan_group)[5], AirHeater (&heater_group)[5], DigitalOutput& lamp);

  void begin();
  void update();

private:
  enum class Level : uint8_t { unavailable, low, normal, high };

  struct Conditions {
    Level temperature;
    Level humidity;
    bool soil_dry;
    bool dark;
  };

  const ClimateSettings& climate;
  AirSensor& air_sensor;
  LightSensor& light_sensor;
  SoilSensor& soil_sensor;
  AirHeater (&heater_group)[5];
  VentFan (&fans)[5];
  DigitalOutput& water_pump;
  DigitalOutput& plant_light;

  uint32_t previous_tick_ms = 0;
  uint32_t cycle_ms = 0;
  uint32_t last_log_ms = 0;

  bool watered_today = false;
  bool watering_now = false;
  bool heater_active[5] = {};
  bool dark_now = false;

  Conditions previous_conditions{
    Level::unavailable, Level::unavailable, false, false
  };

  void advance_clock(uint32_t now_ms);
  uint16_t display_minute() const;
  bool is_in_window(uint32_t start_ms, uint32_t duration_ms) const;

  Conditions evaluate(const AirReading& air, uint16_t soil_adc, float light_adc);

  void update_fans(const AirReading& air);
  void update_heaters(const AirReading& air);
  void update_lighting(bool daytime, bool dark);
  void update_irrigation(bool soil_dry);
  void update_humidity(Level humidity);
  void update_airing(bool daytime);

  void print_air_level(Level level) const;
  void print_if_on(const DigitalOutput& device) const;
  void log_changes(const Conditions& conditions);
  void log_readings(uint32_t now_ms, bool daytime, const AirReading& air, uint16_t soil_adc, float light_adc);
};