#include <DHT.h>

// ─── Пины ───────────────────────────────────────────────
#define PIN_DHT          12
#define PIN_SOILHUMIDITY A1
#define PIN_PHOTO_SENSOR A0
#define RELAY_HEATER     4
#define RELAY_PUMP       5
#define RELAY_LIGHT      6
#define RELAY_FAN        7

DHT dht(PIN_DHT, DHT11);

// ─── Профиль растения ───────────────────────────────────
struct PlantProfile {
  const char* name;

  float temp_target;
  float temp_tolerance;

  float humidity_target;
  float humidity_tolerance;

  int soil_target;
  int soil_tolerance;

  int light_target;
  int light_tolerance;
};

// ─── Профили ────────────────────────────────────────────
const PlantProfile PROFILE_TEST = {
  "ТЕСТ",
  /* temp_target     */ 25.0,
  /* temp_tolerance  */  1.0,
  /* hum_target      */ 45.0,
  /* hum_tolerance   */  3.0,
  /* soil_target     */ 512,
  /* soil_tolerance  */ 50,
  /* light_target    */ 512,
  /* light_tolerance */ 50
};

const PlantProfile PROFILE_TOMATO = {
  "Томат",
  /* temp_target     */ 24.0,
  /* temp_tolerance  */  2.0,
  /* hum_target      */ 60.0,
  /* hum_tolerance   */  5.0,
  /* soil_target     */ 350,
  /* soil_tolerance  */ 100,
  /* light_target    */ 350,
  /* light_tolerance */ 100
};

const PlantProfile PROFILE_CUCUMBER = {
  "Огурец",
  /* temp_target     */ 25.0,
  /* temp_tolerance  */  2.0,
  /* hum_target      */ 75.0,
  /* hum_tolerance   */  5.0,
  /* soil_target     */ 375,
  /* soil_tolerance  */ 100,
  /* light_target    */ 300,
  /* light_tolerance */ 100
};

const PlantProfile PROFILE_LETTUCE = {
  "Салат",
  /* temp_target     */ 18.0,
  /* temp_tolerance  */  2.0,
  /* hum_target      */ 55.0,
  /* hum_tolerance   */  5.0,
  /* soil_target     */ 300,
  /* soil_tolerance  */ 100,
  /* light_target    */ 375,
  /* light_tolerance */ 100
};

// ─── Активный профиль ───────────────────────────────────
const PlantProfile& profile = PROFILE_TEST;

// ─── Состояние ──────────────────────────────────────────
struct Data_parameters {
  float humidity;
  float temperature;
  int   soilhumidity;
  int   illumination;
};

Data_parameters Parameters;

bool heater_on = false;
bool pump_on   = false;
bool light_on  = false;
bool fan_on    = false;

int PAUSE_TIME_MS = 2000;

// ─── Часы ───────────────────────────────────────────────
// Стартовое время — задаётся здесь (часы, минуты)
int currentHour   = 17;
int currentMinute = 0;
unsigned long lastClockTick = 0;

// ─── Тайминги помпы ─────────────────────────────────────
const unsigned long PUMP_MAX_ON_MS   = 20000UL;  // максимум 20 сек
const unsigned long PUMP_COOLDOWN_MS = 5000UL;   // пауза 5 сек
unsigned long pumpStartTime = 0;
unsigned long lastPumpStop  = 0;

// ─── Проветривание раз в 2 часа ─────────────────────────
const int VENT_PERIOD_HOURS  = 2;
const int VENT_DURATION_MIN  = 5;   // 5 минут проветривания
int lastVentHour = -1;              // чтобы не запускать дважды в один час

// ─── Ночной режим для лампы ─────────────────────────────
const int NIGHT_START_HOUR = 19;    // 19:00
const int NIGHT_END_HOUR   = 7;     // 07:00

// ─── Инициализация ──────────────────────────────────────
void setup()
{
  Serial.begin(9600);
  dht.begin();

  pinMode(RELAY_HEATER, OUTPUT);
  pinMode(RELAY_PUMP,   OUTPUT);
  pinMode(RELAY_LIGHT,  OUTPUT);
  pinMode(RELAY_FAN,    OUTPUT);

  // Всё выключено при старте (HIGH — если реле активны по LOW,
  // поменяйте на LOW; см. комментарий ниже)
  digitalWrite(RELAY_HEATER, LOW);
  digitalWrite(RELAY_PUMP,   LOW);
  digitalWrite(RELAY_LIGHT,  LOW);
  digitalWrite(RELAY_FAN,    LOW);

  lastClockTick = millis();

  Serial.println(F("=== Теплица запущена ==="));
  Serial.print(F("Профиль: "));
  Serial.println(profile.name);
  Serial.print(F("Стартовое время: "));
  Serial.print(currentHour);
  Serial.print(F(":"));
  if (currentMinute < 10) Serial.print(F("0"));
  Serial.println(currentMinute);
}

// ─── Часы ───────────────────────────────────────────────
void update_clock()
{
  if (millis() - lastClockTick >= 60000UL) {
    lastClockTick += 60000UL;
    currentMinute++;
    if (currentMinute >= 60) {
      currentMinute = 0;
      currentHour++;
      if (currentHour >= 24) currentHour = 0;
    }
  }
}

bool is_night()
{
  return (currentHour >= NIGHT_START_HOUR || currentHour < NIGHT_END_HOUR);
}

// ─── Чтение датчиков ────────────────────────────────────
void read_sensors()
{
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h)) {
    Serial.println(F("Ошибка: DHT11 не вернул влажность"));
  } else {
    Parameters.humidity = h;
  }

  if (isnan(t)) {
    Serial.println(F("Ошибка: DHT11 не вернул температуру"));
  } else {
    Parameters.temperature = t;
  }

  int soil = analogRead(PIN_SOILHUMIDITY);
  if (soil == 0 || soil == 1023) {
    Serial.println(F("Предупреждение: датчик почвы на краю диапазона"));
  }
  Parameters.soilhumidity = soil;

  int light = analogRead(PIN_PHOTO_SENSOR);
  if (light == 0 || light == 1023) {
    Serial.println(F("Предупреждение: фотосенсор на краю диапазона"));
  }
  Parameters.illumination = light;
}

// ─── Вспомогательная логика «цель ± допуск» ─────────────
int deviation_state(float value, float target, float tolerance)
{
  if (value < target - tolerance) return -1;
  if (value > target + tolerance) return +1;
  return 0;
}

// ─── Температура ────────────────────────────────────────
bool regulate_temperature()
{
  int state = deviation_state(
      Parameters.temperature,
      profile.temp_target,
      profile.temp_tolerance);

  if (state < 0) {
    heater_on = true;
  } else if (state > 0) {
    heater_on = false;
  }

  if (heater_on) {
    digitalWrite(RELAY_HEATER, HIGH);
  } else {
    digitalWrite(RELAY_HEATER, LOW);
  }

  if (state > 0) {
    return true;
  } else {
    return false;
  }
}

// ─── Влажность воздуха ──────────────────────────────────
bool regulate_humidity()
{
  int state = deviation_state(
      Parameters.humidity,
      profile.humidity_target,
      profile.humidity_tolerance);

  if (state > 0) {
    return true;
  } else {
    return false;
  }
}

// ─── Вентилятор ─────────────────────────────────────────
void regulate_fan(bool need_by_temperature, bool need_by_humidity)
{
  // Проветривание по расписанию: раз в 2 часа, первые VENT_DURATION_MIN минут
  bool need_by_schedule = false;
  if (!is_night() && (currentHour % VENT_PERIOD_HOURS == 0)
      && (currentMinute < VENT_DURATION_MIN)
      && (lastVentHour != currentHour)) {
    need_by_schedule = true;
  }

  fan_on = need_by_temperature || need_by_humidity || need_by_schedule;

  if (fan_on) {
    digitalWrite(RELAY_FAN, HIGH);
    if (need_by_schedule && lastVentHour != currentHour) {
      lastVentHour = currentHour;
      Serial.println(F("Вентилятор ВКЛ (проветривание по расписанию)"));
    }
  } else {
    digitalWrite(RELAY_FAN, LOW);
  }
}

// ─── Почва ──────────────────────────────────────────────
void regulate_soil()
{
  unsigned long now = millis();

  int state = deviation_state(
      Parameters.soilhumidity,
      profile.soil_target,
      profile.soil_tolerance);

  // Включение помпы: сухо + прошла пауза
  if (!pump_on && state < 0 && (now - lastPumpStop >= PUMP_COOLDOWN_MS)) {
    pump_on = true;
    pumpStartTime = now;
    digitalWrite(RELAY_PUMP, HIGH);
    Serial.println(F("Включилась помпа"));
  }

  // Выключение помпы: почва мокрая ИЛИ таймаут 20 сек
  if (pump_on) {
    bool soil_wet = (state > 0);
    bool timeout  = (now - pumpStartTime >= PUMP_MAX_ON_MS);

    if (soil_wet || timeout) {
      pump_on = false;
      lastPumpStop = now;
      digitalWrite(RELAY_PUMP, LOW);
      if (timeout) {
        Serial.println(F("Помпа ВЫКЛ (таймаут 20 сек)"));
      } else {
        Serial.println(F("Помпа ВЫКЛ (почва мокрая)"));
      }
    }
  }
}

// ─── Освещение ──────────────────────────────────────────
void regulate_light()
{
  int state = deviation_state(
      Parameters.illumination,
      profile.light_target,
      profile.light_tolerance);

  // Ночью свет не включаем
  if (is_night()) {
    if (light_on) {
      light_on = false;
      digitalWrite(RELAY_LIGHT, LOW);
    }
    return;
  }

  if (state < 0) {
    light_on = true;
  } else if (state > 0) {
    light_on = false;
  }

  if (light_on) {
    digitalWrite(RELAY_LIGHT, HIGH);
  } else {
    digitalWrite(RELAY_LIGHT, LOW);
  }
}

// ─── Основной цикл ──────────────────────────────────────
void loop()
{
  update_clock();
  read_sensors();

  bool need_fan_temp = regulate_temperature();
  bool need_fan_hum  = regulate_humidity();
  regulate_fan(need_fan_temp, need_fan_hum);

  regulate_soil();
  regulate_light();

  delay(PAUSE_TIME_MS);
}
