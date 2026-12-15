#include "timesheet.h"

void Time::timer() {
  uint32_t current_time = millis();
  uint32_t elapsed = current_time - last_update;

  uint32_t seconds = elapsed / 1000;

  if (seconds > 0) {
    time += seconds;

    if (time >= 86400) {
      time %= 86400;
    }

    last_update += seconds * 1000;
  }

  night = (time >= 79200 || time < 21600);
}
