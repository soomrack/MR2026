
#include <DHT.h>

// ==================================================
// 1. ОБОРУДОВАНИЕ
// ==================================================

// Датчик температуры и влажности
#define DHTPIN 7
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Датчики
const int SOIL_PIN = A0;
const int LDR_PIN = A1;

// Исполнительные устройства
const int pump = 2;
const int lamp = 3;
const int fan = 4;

const int heater1 = 5;
const int heater2 = 6;
const int heater3 = 8;

// Логика реле
#define RELAY_ON LOW
#define RELAY_OFF HIGH


// ==================================================
// 2. НАСТРОЙКИ
// ==================================================

// Температура и влажность воздуха
const float TEMP_MIN = 18.0;
const float TEMP_MAX = 30.0;
const float HUM_MAX = 75.0;

// Влажность почвы
const int SOIL_DRY = 600;
const int SOIL_WET = 400;

// Освещённость
const int LDR_DARK = 300;
const int LDR_LIGHT = 500;

// Ночное время
const int NIGHT_START_HOUR = 22;
const int NIGHT_END_HOUR = 6;

// Расписание проветривания
const int VENT_HOUR_1 = 12;
const int VENT_HOUR_2 = 15;
const int VENT_DURATION_MIN = 10;

// Ограничения работы насоса
const unsigned long PUMP_MAX_ON_MS = 20000UL;
const unsigned long PUMP_COOLDOWN_MS = 10000UL;

// Интервал опроса датчиков
const unsigned long SENSOR_INTERVAL = 2000UL;


// ==================================================
// 3. ПЕРЕМЕННЫЕ И СОСТОЯНИЯ
// ==================================================

// Показания датчиков
float temp = 0.0;
float hum = 0.0;

int soil = 0;
int light = 0;

// Состояния устройств
bool pumpOn = false;
bool lampOn = false;
bool fanOn = false;

bool heater1On = false;
bool heater2On = false;
bool heater3On = false;

// Время
int currentHour = 12;
int currentMinute = 0;

unsigned long lastTimeTick = 0;
unsigned long lastSensorRead = 0;

// Таймеры насоса
unsigned long pumpStartTime = 0;
unsigned long lastPumpStop = 0;

// Расписание вентиляции
bool scheduledVentActive = false;


// ==================================================
// 4. РАБОТА СО ВРЕМЕНЕМ
// ==================================================

bool isNightTime(int hour) {

  return (hour >= NIGHT_START_HOUR ||
          hour < NIGHT_END_HOUR);
}


// Обновление часов
void updateClock() {

  while (millis() - lastTimeTick >= 60000UL) {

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


// Установка времени
void parseTimeCommand(String cmd) {

  cmd.trim();

  if (cmd.length() == 7 &&
      cmd.startsWith("T=") &&
      cmd.charAt(4) == ':') {

    int h = cmd.substring(2, 4).toInt();
    int m = cmd.substring(5, 7).toInt();

    if (h >= 0 && h < 24 &&
        m >= 0 && m < 60) {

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


// Чтение команд пользователя
void readSerialCommands() {

  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    parseTimeCommand(cmd);
  }
}


// ==================================================
// 5. РАСПИСАНИЕ ПРОВЕТРИВАНИЯ
// ==================================================

void updateVentSchedule() {

  scheduledVentActive = false;

  if (!isNightTime(currentHour) &&
      (currentHour == VENT_HOUR_1 ||
       currentHour == VENT_HOUR_2) &&
      currentMinute < VENT_DURATION_MIN) {

    scheduledVentActive = true;
  }
}


// ==================================================
// 6. ЧТЕНИЕ ДАТЧИКОВ
// ==================================================

bool readSensors(unsigned long now) {

  if (now - lastSensorRead < SENSOR_INTERVAL) {
    return false;
  }

  lastSensorRead = now;

  temp = dht.readTemperature();
  hum = dht.readHumidity();

  soil = analogRead(SOIL_PIN);
  light = analogRead(LDR_PIN);

  if (isnan(temp) || isnan(hum)) {
    Serial.println("Ошибка DHT11!");
    return false;
  }

  return true;
}


// Вывод показаний
void printSensorData() {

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
  Serial.println(isNightTime(currentHour) ? "да" : "нет");
}


// ==================================================
// 7. УПРАВЛЕНИЕ ОСВЕЩЁННОСТЬЮ
// ==================================================

void control_light(int light, int lamp) {

  if (!isNightTime(currentHour) &&
      light < LDR_DARK &&
      !lampOn) {

    lampOn = true;
    digitalWrite(lamp, RELAY_ON);

    Serial.println("Лента ВКЛ");
  }

  else if (lampOn &&
           (light > LDR_LIGHT ||
            isNightTime(currentHour))) {

    lampOn = false;
    digitalWrite(lamp, RELAY_OFF);

    Serial.println("Лента ВЫКЛ");
  }
}


// ==================================================
// 8. УПРАВЛЕНИЕ ВЛАЖНОСТЬЮ ПОЧВЫ
// ==================================================

void control_soil_moisture(int soil, int pump,
                           unsigned long now) {

  // Включение насоса при сухой почве
  if (!pumpOn &&
      soil > SOIL_DRY &&
      now - lastPumpStop >= PUMP_COOLDOWN_MS) {

    pumpOn = true;
    pumpStartTime = now;

    digitalWrite(pump, RELAY_ON);

    Serial.println("Помпа ВКЛ");
  }

  // Проверка условий выключения
  if (pumpOn) {

    bool soilWet = soil < SOIL_WET;

    bool timeout =
      now - pumpStartTime >= PUMP_MAX_ON_MS;

    if (soilWet || timeout) {

      pumpOn = false;
      lastPumpStop = now;

      digitalWrite(pump, RELAY_OFF);

      Serial.println(
        soilWet ?
        "Помпа ВЫКЛ (почва влажная)" :
        "Помпа ВЫКЛ (таймаут)"
      );
    }
  }
}


// ==================================================
// 9. УПРАВЛЕНИЕ ТЕМПЕРАТУРОЙ
// ==================================================

void control_temperature(float temp,
                          int heater1,
                          int heater2,
                          int heater3) {

  // Нагреватель 1
  if (temp < 18.0 && !heater1On) {

    heater1On = true;
    digitalWrite(heater1, RELAY_ON);

    Serial.println("Нагреватель 1 ВКЛ");

  } else if (temp > 20.0 && heater1On) {

    heater1On = false;
    digitalWrite(heater1, RELAY_OFF);

    Serial.println("Нагреватель 1 ВЫКЛ");
  }


  // Нагреватель 2
  if (temp < 15.0 && !heater2On) {

    heater2On = true;
    digitalWrite(heater2, RELAY_ON);

    Serial.println("Нагреватель 2 ВКЛ");

  } else if (temp > 17.0 && heater2On) {

    heater2On = false;
    digitalWrite(heater2, RELAY_OFF);

    Serial.println("Нагреватель 2 ВЫКЛ");
  }


  // Нагреватель 3
  if (temp < 10.0 && !heater3On) {

    heater3On = true;
    digitalWrite(heater3, RELAY_ON);

    Serial.println("Нагреватель 3 ВКЛ");

  } else if (temp > 12.0 && heater3On) {

    heater3On = false;
    digitalWrite(heater3, RELAY_OFF);

    Serial.println("Нагреватель 3 ВЫКЛ");
  }
}


// ==================================================
// 10. УПРАВЛЕНИЕ ВЛАЖНОСТЬЮ И ПРОВЕТРИВАНИЕМ
// ==================================================

void control_humidity(float hum, int fan) {

  bool needVentTemp =
    (temp > TEMP_MAX) || (temp < TEMP_MIN);

  bool needVentHum = hum > HUM_MAX;

  bool needVent =
    needVentTemp ||
    needVentHum ||
    scheduledVentActive;

  if (needVent && !fanOn) {

    fanOn = true;
    digitalWrite(fan, RELAY_ON);

    Serial.print("Вентилятор ВКЛ (");

    if (needVentTemp) Serial.print("температура ");

    if (needVentHum) Serial.print("влажность ");

    if (scheduledVentActive) Serial.print("расписание ");

    Serial.println(")");
  }

  else if (!needVent && fanOn) {

    fanOn = false;
    digitalWrite(fan, RELAY_OFF);

    Serial.println("Вентилятор ВЫКЛ");
  }
}


// ==================================================
// 11. НАСТРОЙКА ОБОРУДОВАНИЯ
// ==================================================

void setup() {

  Serial.begin(9600);

  dht.begin();

  pinMode(pump, OUTPUT);
  pinMode(lamp, OUTPUT);
  pinMode(fan, OUTPUT);

  pinMode(heater1, OUTPUT);
  pinMode(heater2, OUTPUT);
  pinMode(heater3, OUTPUT);

  digitalWrite(pump, RELAY_OFF);
  digitalWrite(lamp, RELAY_OFF);
  digitalWrite(fan, RELAY_OFF);

  digitalWrite(heater1, RELAY_OFF);
  digitalWrite(heater2, RELAY_OFF);
  digitalWrite(heater3, RELAY_OFF);

  Serial.println("Теплица запущена!");
  Serial.println("Установите время командой T=14:32");
}


// ==================================================
// 12. ГЛАВНЫЙ ЦИКЛ
// ==================================================

void loop() {

  unsigned long now = millis();

  // Обновление времени и команд
  readSerialCommands();
  updateClock();

  // Проверка расписания проветривания
  updateVentSchedule();

  // Опрос датчиков каждые 2 секунды
  if (readSensors(now)) {

    printSensorData();

    // Влажность почвы -> насос
    control_soil_moisture(soil, pump, now);

    // Освещённость -> светодиодная лента
    control_light(light, lamp);

    // Температура воздуха -> три нагревателя
    control_temperature(temp, heater1, heater2, heater3);

    // Влажность воздуха и температура -> вентилятор
    control_humidity(hum, fan);
  }
}
