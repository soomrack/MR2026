#include "timesheet.h"

void Time::timer() {
  // ДОБАВЛЕНО: отсчитываем реальное время через millis()
  uint32_t current_time = millis();
  uint32_t elapsed = current_time - last_update;

  // Переводим миллисекунды в секунды
  uint32_t seconds = elapsed / 1000;

  if (seconds > 0) {
    time += seconds;

    // После 24 часов начинаем условные сутки заново
    if (time >= 86400) {
      time %= 86400;
    }

    // Сохраняем остаток миллисекунд
    last_update += seconds * 1000;
  }

  // ДОБАВЛЕНО: ночь с 22:00 до 06:00
  night = (time >= 79200 || time < 21600);
}
