#ifndef timesheet_H
#define timesheet_H

#include <Arduino.h>

class Time {
public:
  uint32_t time = 0;  // Время в секундах от запуска Arduino
  bool night = true;  // ДОБАВЛЕНО: при запуске считаем, что ночь

  void timer();

private:
  uint32_t last_update = 0;  // ДОБАВЛЕНО: время предыдущего обновления
};

#endif
