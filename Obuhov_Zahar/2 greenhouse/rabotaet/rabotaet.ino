#include <DHT.h>

// ==================== НАСТРОЙКИ ПИНОВ ====================
#define DHTPIN 7
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Реле (2 двухканальных модуля SONGLE SRD-05VDC-SL-C)
const int RELAY_PUMP   = 2;  // Помпа 12В       — модуль 1, канал 1
const int RELAY_LED    = 3;  // Ленты 2×60 см   — модуль 1, канал 2
const int RELAY_FAN    = 4;  // Вентилятор      — модуль 2, канал 1
const int RELAY_HEATER = 5;  // Пельтье         — модуль 2, канал 2

// Датчики
const int SOIL_PIN = A0; // Щуп влажности почвы (AO)
const int LDR_PIN  = A1; // Фоторезистор

// ==================== ЛОГИКА РЕЛЕ ====================
// SONGLE SRD-05VDC-SL-C — активный LOW (включаются при LOW)
#define RELAY_ON  LOW
#define RELAY_OFF HIGH

// ==================== ПОРОГИ ====================
const float TEMP_MIN  = 18.0;  // Ниже — обогрев + вентилятор
const float TEMP_MAX  = 30.0;  // Выше — вентилятор
const float HUM_MAX   = 75.0;  // Выше — вентилятор (проветривание)
const int   SOIL_DRY  = 600;   // Ниже — почва сухая (АЦП)
const int   SOIL_WET  = 400;   // Выше — почва мокрая (АЦП)
const int   LDR_DARK  = 300;   // Ниже — темно, включить ленту
const int   LDR_LIGHT = 500;   // Выше — светло, выключить ленту

// ==================== НОЧНОЕ ВРЕМЯ ====================
const int NIGHT_START_HOUR = 22; // 22:00
const int NIGHT_END_HOUR   = 6;  // 06:00

// ==================== РАСПИСАНИЕ ПРОВЕТРИВАНИЯ ====================
const int VENT_HOUR_1 = 12;        // 12:00
const int VENT_HOUR_2 = 15;        // 15:00
const int VENT_DURATION_MIN = 10;  // 10 минут

// ==================== ТАЙМИНГИ ====================
const unsigned long PUMP_MAX_ON_MS   = 20000; // Помпа максимум 15 сек
const unsigned long PUMP_COOLDOWN_MS = 10000; // Пауза между поливами 10 сек
const unsigned long SENSOR_INTERVAL  = 2000;  // Опрос датчиков каждые 2 сек

// ==================== ВРЕМЯ (без RTC, из Serial) ====================
int currentHour   = 12;
int currentMinute = 0;
unsigned long lastTimeTick = 0;

// ==================== СОСТОЯНИЯ ====================
bool heaterOn = false;
bool pumpOn   = false;
bool ledOn    = false;
bool fanOn    = false;

unsigned long pumpStartTime  = 0;
unsigned long lastPumpStop   = 0;
unsigned long lastSensorRead = 0;

bool scheduledVentActive = false;

// ==================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====================
bool isNightTime(int hour) {
  return (hour >= NIGHT_START_HOUR || hour < NIGHT_END_HOUR);
}

// Обновление времени через millis()
void updateClock() {
  if (millis() - lastTimeTick >= 60000UL) {
    lastTimeTick += 60000UL;
    currentMinute++;
    if (currentMinute >= 60) {
      currentMinute = 0;
      currentHour++;
      if (currentHour >= 24) currentHour = 0;
    }
  }
}

// Разбор команды синхронизации времени: "T=14:32"
void parseTimeCommand(String cmd) {
  cmd.trim();

  // Ожидаемый формат: T=ЧЧ:ММ (ровно 7 символов)
  if (cmd.length() == 7 && cmd.charAt(4) == ':') {

    int h = cmd.substring(2, 4).toInt();
    int m = cmd.substring(5, 7).toInt();

    if (h >= 0 && h < 24 && m >= 0 && m < 60) {
      currentHour = h;
      currentMinute = m;
      lastTimeTick = millis();

      Serial.print("Время установлено: ");
      Serial.print(currentHour); Serial.print(":");
      if (currentMinute < 10) Serial.print("0");
      Serial.println(currentMinute);
    } else {
      Serial.println("Неправильный ввод! Введите как в примере: T=14:32");
    }
  } else {
    Serial.println("Неправильный ввод! Введите как в примере: T=14:32");
  }
}

// ==================== SETUP ====================
void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(RELAY_PUMP,   OUTPUT);
  pinMode(RELAY_LED,    OUTPUT);
  pinMode(RELAY_FAN,    OUTPUT);
  pinMode(RELAY_HEATER, OUTPUT);

  // Всё выключено при старте
  digitalWrite(RELAY_PUMP,   RELAY_OFF);
  digitalWrite(RELAY_LED,    RELAY_OFF);
  digitalWrite(RELAY_FAN,    RELAY_OFF);
  digitalWrite(RELAY_HEATER, RELAY_OFF);

  Serial.println("Теплица запущена (без RTC, время из Serial)");
  Serial.println("Для установки времени отправьте: T=ЧЧ:ММ (например T=14:32)");
}

// ==================== LOOP ====================
void loop() {
  unsigned long now = millis();

  // Чтение команд из Serial Monitor
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    parseTimeCommand(cmd);
  }

  updateClock();

  bool night = isNightTime(currentHour);

  // ---------- ПРОВЕТРИВАНИЕ ПО РАСПИСАНИЮ ----------
  bool ventSchedule = false;
  if (!night) {
    if ((currentHour == VENT_HOUR_1 || currentHour == VENT_HOUR_2) &&
        currentMinute < VENT_DURATION_MIN) {
      ventSchedule = true;
    }
  }
  scheduledVentActive = ventSchedule;

  // Опрос датчиков раз в SENSOR_INTERVAL
  if (now - lastSensorRead >= SENSOR_INTERVAL) {
    lastSensorRead = now;

    float temp = dht.readTemperature();
    float hum  = dht.readHumidity();
    int soil   = analogRead(SOIL_PIN);
    int light  = analogRead(LDR_PIN);

    if (isnan(temp) || isnan(hum)) {
      Serial.println("Ошибка DHT11!");
      return;
    }

    Serial.print("T="); Serial.print(temp);
    Serial.print(" H="); Serial.print(hum);
    Serial.print(" Soil="); Serial.print(soil);
    Serial.print(" Light="); Serial.print(light);
    Serial.print(" Time="); Serial.print(currentHour); Serial.print(":");
    if (currentMinute < 10) Serial.print("0");
    Serial.print(currentMinute);
    Serial.print(" Night="); Serial.println(night ? "да" : "нет");

    // ---------- 1. СВЕТОДИОДНАЯ ЛЕНТА ----------
    // Включается при недостатке света, но НЕ ночью
    if (!night && light < LDR_DARK) {
      if (!ledOn) { ledOn = true; digitalWrite(RELAY_LED, RELAY_ON); Serial.println("Лента ВКЛ"); }
    } else if (ledOn && (light > LDR_LIGHT || night)) {
      ledOn = false; digitalWrite(RELAY_LED, RELAY_OFF); Serial.println("Лента ВЫКЛ");
    }

    // ---------- 2. ПОЛИВ ----------
    if (!pumpOn && soil < SOIL_DRY && (now - lastPumpStop > PUMP_COOLDOWN_MS)) {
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
        Serial.println(soilWet ? "Помпа ВЫКЛ (почва мокрая)" : "Помпа ВЫКЛ (таймаут)");
      }
    }

    // ---------- 3+4+5. ОБОГРЕВ И ВЕНТИЛЯЦИЯ ----------
    // Нагреватель (Пельтье): при пониженной температуре
    if (temp < TEMP_MIN) {
      if (!heaterOn) { heaterOn = true; digitalWrite(RELAY_HEATER, RELAY_ON); Serial.println("Нагреватель ВКЛ"); }
    } else if (temp > TEMP_MIN + 2.0) {
      if (heaterOn) { heaterOn = false; digitalWrite(RELAY_HEATER, RELAY_OFF); Serial.println("Нагреватель ВЫКЛ"); }
    }

    // Вентилятор: жара / холод / высокая влажность / расписание
    bool needVentTemp = (temp > TEMP_MAX) || (temp < TEMP_MIN);
    bool needVentHum  = (hum > HUM_MAX);
    bool needVent     = needVentTemp || needVentHum || scheduledVentActive;

    if (needVent && !fanOn) {
      fanOn = true;
      digitalWrite(RELAY_FAN, RELAY_ON);
      Serial.print("Вентилятор ВКЛ (");
      if (needVentTemp) Serial.print("темп. ");
      if (needVentHum)  Serial.print("влажн. ");
      if (scheduledVentActive) Serial.print("расписание ");
      Serial.println(")");
    } else if (!needVent && fanOn) {
      fanOn = false;
      digitalWrite(RELAY_FAN, RELAY_OFF);
      Serial.println("Вентилятор ВЫКЛ");
    }
  }

  // Аварийная остановка помпы по таймауту
  if (pumpOn && (now - pumpStartTime > PUMP_MAX_ON_MS)) {
    pumpOn = false;
    lastPumpStop = now;
    digitalWrite(RELAY_PUMP, RELAY_OFF);
    Serial.println("Помпа ВЫКЛ (аварийный таймаут)");
  }
}