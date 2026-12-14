#pragma once
#include <Arduino.h>

// Настройки микроклимата для выбранного растения.
struct ClimateProfile {
  float minTemp, maxTemp, maxHumidity;
  int drySoil, darkLight;
  uint8_t nightStart, nightEnd;
  uint16_t ventilationStart, ventilationDuration;
};

// Показания и состояние датчиков.
struct Readings {
  float temperature, humidity;
  int soil, light;
  bool airValid, soilValid, lightValid;
};

// Текущее время, полученное от часов реального времени.
struct TimeData {
  uint8_t hour, minute;
  bool valid;
};

// Запросы алгоритмов на включение или выключение актуаторов.
struct Requests {
  bool fan, heater, lamp, pump;
  void clear() { fan = heater = lamp = pump = false; }
};
