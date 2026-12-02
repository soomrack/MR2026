
#include <DHT.h>

// ==================================================
// 1. НАСТРОЙКИ ПИНОВ
// ==================================================

#define DHTPIN 7
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Реле
const int RELAY_PUMP = 2;
const int RELAY_LED  = 3;
const int RELAY_FAN  = 4;

// Три нагревателя
const int RELAY_HEATER_1 = 5;
const int RELAY_HEATER_2 = 6;
const int RELAY_HEATER_3 = 8;

// Датчики
const int SOIL_PIN = A0;
const int LDR_PIN  = A1;


// ==================================================
// 2. ЛОГИКА РЕЛЕ
// ==================================================

#define RELAY_ON LOW
#define RELAY_OFF HIGH


// ==================================================
// 3. ПОРОГИ
// ==================================================

const float TEMP_MIN = 18.0;
const float TEMP_MAX = 30.0;
const float HUM_MAX = 75.0;

const int SOIL_DRY = 600;
const int SOIL_WET = 400;

const int LDR_DARK = 300;
const int LDR_LIGHT = 500;


// ==================================================
// 4. ВРЕМЕННЫЕ НАСТРОЙКИ
// ==================================================

// Ночное время
const int NIGHT_START_HOUR = 22;
const int NIGHT_END_HOUR = 6;

// Расписание проветривания
const int VENT_HOUR_1 = 12;
const int VENT_HOUR_2 = 15;
const int VENT_DURATION_MIN = 10;

// Тайминги
const unsigned long PUMP_MAX_ON_MS = 20000;
const unsigned long PUMP_COOLDOWN_MS = 10000;
const unsigned long SENSOR_INTERVAL = 2000;


// ==================================================
// 5. ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ
// ==================================================

// Время
int currentHour = 12;
int currentMinute = 0;
unsigned long lastTimeTick = 0;

// Состояния нагревателей
bool heater1On = false;
bool heater2On = false;
bool heater3On = false;

// Состояния устройств
bool pumpOn = false;
bool ledOn = false;
bool fanOn = false;

// Таймеры помпы и датчиков
unsigned long pumpStartTime = 0;
unsigned long lastPumpStop = 0;
unsigned long lastSensorRead = 0;

// Проветривание
bool scheduledVentActive = false;


// ==================================================
// 6. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ
// ==================================================

// Проверка ночного времени
bool isNightTime(int hour) {
  return (hour >= NIGHT_START_HOUR || hour < NIGHT_END_HOUR);
}


// ==================================================
// 7. ФУНКЦИИ РАБОТЫ СО ВРЕМЕНЕМ
// ==================================================

// Обновление времени через millis()
void updateClock() {

  if (millis() - lastTimeTick >= 60000UL) {

    lastTimeTick += 60000UL;
    currentMinute++;

    if (currentMinute >= 60) {

      currentMinute = 0;
      currentHour++;

      if (currentHour >= 24) {
        currentHour = 0;
      }
    }
  }
}


// Разбор команды синхронизации времени
void parseTimeCommand(String cmd) {

  cmd.trim();

  if (cmd.length() == 7 && cmd.charAt(4) == ':') {

    int h = cmd.substring(2, 4).toInt();
    int m = cmd.substring(5, 7).toInt();

    if (h >= 0 && h < 24 && m >= 0 && m < 60) {

      currentHour = h;
      currentMinute = m;
      lastTimeTick = millis();

      Serial.print("Время установлено: ");
      Serial.print(currentHour);
      Serial.print(":");

      if (currentMinute < 10) Serial.print("0");

      Serial.println(currentMinute);

    } else {

      Serial.println("Неправильный ввод! Используйте T=14:32");
    }

  } else {

    Serial.println("Неправильный ввод! Используйте T=14:32");
  }
}


// Чтение команд Serial Monitor
void readSerialCommands() {

  if (Serial.available()) {

    String cmd = Serial.readStringUntil('\n');
    parseTimeCommand(cmd);
  }
}


// ==================================================
// 8. ФУНКЦИЯ РАСПИСАНИЯ ПРОВЕТРИВАНИЯ
// ==================================================

void updateVentSchedule() {

  bool night = isNightTime(currentHour);

  bool ventSchedule = false;

  if (!night) {

    if ((currentHour == VENT_HOUR_1 ||
         currentHour == VENT_HOUR_2) &&
         currentMinute < VENT_DURATION_MIN) {

      ventSchedule = true;
    }
  }

  scheduledVentActive = ventSchedule;
}


// ==================================================
// 9. ФУНКЦИЯ ВЫВОДА ПОКАЗАНИЙ
// ==================================================

void printSensorData(float temp, float hum, int soil, int light) {

  bool night = isNightTime(currentHour);

  Serial.print("T=");
  Serial.print(temp);

  Serial.print(" H=");
  Serial.print(hum);

  Serial.print(" Soil=");
  Serial.print(soil);

  Serial.print(" Light=");
  Serial.print(light);

  Serial.print(" Time=");
  Serial.print(currentHour);
  Serial.print(":");

  if (currentMinute < 10) Serial.print("0");

  Serial.print(currentMinute);

  Serial.print(" Night=");
  Serial.println(night ? "да" : "нет");
}


// ==================================================
// 10. УПРАВЛЕНИЕ ОСВЕЩЕНИЕМ
// ==================================================

void controlLighting(int light) {

  bool night = isNightTime(currentHour);

  if (!night && light < LDR_DARK) {

    if (!ledOn) {

      ledOn = true;
      digitalWrite(RELAY_LED, RELAY_ON);

      Serial.println("Лента ВКЛ");
    }

  } else if (ledOn && (light > LDR_LIGHT || night)) {

    ledOn = false;
    digitalWrite(RELAY_LED, RELAY_OFF);

    Serial.println("Лента ВЫКЛ");
  }
}


// ==================================================
// 11. УПРАВЛЕНИЕ ПОЛИВОМ
// ==================================================

void controlPump(int soil, unsigned long now) {

  if (!pumpOn &&
      soil < SOIL_DRY &&
      (now - lastPumpStop > PUMP_COOLDOWN_MS)) {

    pumpOn = true;
    pumpStartTime = now;

    digitalWrite(RELAY_PUMP, RELAY_ON);

    Serial.println("Помпа ВКЛ");
  }

  if (pumpOn) {

    bool soilWet = (soil > SOIL_WET);
    bool timeout = (now - pumpStartTime > PUMP_MAX_ON_MS);

    if (soilWet || timeout) {

      pumpOn = false;
      lastPumpStop = now;

      digitalWrite(RELAY_PUMP, RELAY_OFF);

      Serial.println(
        soilWet ?
        "Помпа ВЫКЛ (почва мокрая)" :
        "Помпа ВЫКЛ (таймаут)"
      );
    }
  }
}


// ==================================================
// 12. УПРАВЛЕНИЕ ТРЕМЯ НАГРЕВАТЕЛЯМИ
// ==================================================

void controlHeaters(float temp) {

  // Нагреватель №1 — бережный режим
  if (temp < 18.0 && !heater1On) {

    heater1On = true;
    digitalWrite(RELAY_HEATER_1, RELAY_ON);

    Serial.println("Нагреватель 1 ВКЛ (бережный)");

  } else if (temp > 20.0 && heater1On) {

    heater1On = false;
    digitalWrite(RELAY_HEATER_1, RELAY_OFF);

    Serial.println("Нагреватель 1 ВЫКЛ");
  }


  // Нагреватель №2 — средний режим
  if (temp < 15.0 && !heater2On) {

    heater2On = true;
    digitalWrite(RELAY_HEATER_2, RELAY_ON);

    Serial.println("Нагреватель 2 ВКЛ (средний)");

  } else if (temp > 17.0 && heater2On) {

    heater2On = false;
    digitalWrite(RELAY_HEATER_2, RELAY_OFF);

    Serial.println("Нагреватель 2 ВЫКЛ");
  }


  // Нагреватель №3 — быстрый нагрев
  if (temp < 10.0 && !heater3On) {

    heater3On = true;
    digitalWrite(RELAY_HEATER_3, RELAY_ON);

    Serial.println("Нагреватель 3 ВКЛ (быстрый)");

  } else if (temp > 12.0 && heater3On) {

    heater3On = false;
    digitalWrite(RELAY_HEATER_3, RELAY_OFF);

    Serial.println("Нагреватель 3 ВЫКЛ");
  }
}


// ==================================================
// 13. УПРАВЛЕНИЕ ВЕНТИЛЯЦИЕЙ
// ==================================================

void controlFan(float temp, float hum) {

  bool needVentTemp =
    (temp > TEMP_MAX) || (temp < TEMP_MIN);

  bool needVentHum = (hum > HUM_MAX);

  bool needVent =
    needVentTemp ||
    needVentHum ||
    scheduledVentActive;


  if (needVent && !fanOn) {

    fanOn = true;

    digitalWrite(RELAY_FAN, RELAY_ON);

    Serial.print("Вентилятор ВКЛ (");

    if (needVentTemp) Serial.print("темп. ");

    if (needVentHum) Serial.print("влажн. ");

    if (scheduledVentActive) Serial.print("расписание ");

    Serial.println(")");
  }

  else if (!needVent && fanOn) {

    fanOn = false;

    digitalWrite(RELAY_FAN, RELAY_OFF);

    Serial.println("Вентилятор ВЫКЛ");
  }
}


// ==================================================
// 14. АВАРИЙНОЕ ОТКЛЮЧЕНИЕ ПОМПЫ
// ==================================================

void checkPumpTimeout(unsigned long now) {

  if (pumpOn &&
      (now - pumpStartTime > PUMP_MAX_ON_MS)) {

    pumpOn = false;
    lastPumpStop = now;

    digitalWrite(RELAY_PUMP, RELAY_OFF);

    Serial.println("Помпа ВЫКЛ (аварийный таймаут)");
  }
}


// 
// 15. ОПРОС И ОБРАБОТКА ДАТЧИКОВ
// 

void readAndProcessSensors(unsigned long now) {

  if (now - lastSensorRead >= SENSOR_INTERVAL) {

    lastSensorRead = now;

    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    int soil = analogRead(SOIL_PIN);
    int light = analogRead(LDR_PIN);


    // Проверка DHT11
    if (isnan(temp) || isnan(hum)) {

      Serial.println("Ошибка DHT11!");
      return;
    }


    // Вывод показаний
    printSensorData(temp, hum, soil, light);

    // Управление устройствами
    controlLighting(light);
    controlPump(soil, now);
    controlHeaters(temp);
    controlFan(temp, hum);
  }
}


// 
// 16. SETUP
// 

void setup() {

  Serial.begin(9600);

  dht.begin();

  // Настройка реле
  pinMode(RELAY_PUMP, OUTPUT);
  pinMode(RELAY_LED, OUTPUT);
  pinMode(RELAY_FAN, OUTPUT);

  pinMode(RELAY_HEATER_1, OUTPUT);
  pinMode(RELAY_HEATER_2, OUTPUT);
  pinMode(RELAY_HEATER_3, OUTPUT);


  // Всё выключено при запуске
  digitalWrite(RELAY_PUMP, RELAY_OFF);
  digitalWrite(RELAY_LED, RELAY_OFF);
  digitalWrite(RELAY_FAN, RELAY_OFF);

  digitalWrite(RELAY_HEATER_1, RELAY_OFF);
  digitalWrite(RELAY_HEATER_2, RELAY_OFF);
  digitalWrite(RELAY_HEATER_3, RELAY_OFF);


  Serial.println("Теплица запущена!");
  Serial.println("Установите время командой T=ЧЧ:ММ");
  Serial.println("Пример: T=14:32");
}


// 
// 17. LOOP
// 

void loop() {

  unsigned long now = millis();

  readSerialCommands();

  updateClock();

  updateVentSchedule();

  readAndProcessSensors(now);

  checkPumpTimeout(now);
}
