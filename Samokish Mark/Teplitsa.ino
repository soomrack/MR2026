#include <DHT.h>

// ─── Пины ───────────────────────────────────────────────
#define PIN_DHT 12
#define PIN_SOILHUMIDITY A1
#define PIN_PHOTO_SENSOR A0
#define RELAY_HEATER 4
#define RELAY_PUMP 5
#define RELAY_LIGHT 6
#define RELAY_FAN 7

DHT dht(PIN_DHT, DHT11);

// ─── Профиль растения ───────────────────────────────────

struct PlantProfile {
  const char* name;
  float temp_target;      // целевая температура, °C
  float temp_tolerance;   // допуск температуры
  float humidity_target;  
  float humidity_tolerance;
  int soil_target;        // целевая влажность почвы (АЦП)
  int soil_tolerance;     //ну допуск че
  int light_target;       // целевая освещённость (АЦП)
  int light_tolerance;    //ну допуск че
};

// ─── Профили ────────────────────────────────────────────
const PlantProfile PROFILE_TEST = {
  "ТЕСТ (ручная проверка)",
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
  /* temp_tolerance  */  2.0,   // норма 22–26 °C
  /* hum_target      */ 60.0,
  /* hum_tolerance   */  5.0,   // норма 55–65 %
  /* soil_target     */ 350,
  /* soil_tolerance  */ 100,    // норма 250–450
  /* light_target    */ 350,
  /* light_tolerance */ 100     // норма 250–450
};

const PlantProfile PROFILE_CUCUMBER = {
  "Огурец",
  /* temp_target     */ 25.0,
  /* temp_tolerance  */  2.0,   // норма 23–27 °C
  /* hum_target      */ 75.0,
  /* hum_tolerance   */  5.0,   // норма 70–80 %
  /* soil_target     */ 375,
  /* soil_tolerance  */ 100,    // норма 275–475
  /* light_target    */ 300,
  /* light_tolerance */ 100     // норма 200–400
};

const PlantProfile PROFILE_LETTUCE = {
  "Салат",
  /* temp_target     */ 18.0,
  /* temp_tolerance  */  2.0,   // норма 16–20 °C
  /* hum_target      */ 55.0,
  /* hum_tolerance   */  5.0,   // норма 50–60 %
  /* soil_target     */ 300,
  /* soil_tolerance  */ 100,    // норма 200–400
  /* light_target    */ 375,
  /* light_tolerance */ 100     // норма 275–475
};

// ─── Активный профиль ───────────────────────────────────
const PlantProfile& profile = PROFILE_TOMATO;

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

constexpr unsigned long PAUSE_TIME_MS     = 2000;
constexpr unsigned long DEBUG_INTERVAL_MS = 2000;
unsigned long last_debug_ms = 0;

// ─── Инициализация ──────────────────────────────────────
void setup()
{
  Serial.begin(9600);
  dht.begin();

  pinMode(RELAY_HEATER, OUTPUT);
  pinMode(RELAY_PUMP,   OUTPUT);
  pinMode(RELAY_LIGHT,  OUTPUT);
  pinMode(RELAY_FAN,    OUTPUT);

  digitalWrite(RELAY_HEATER, LOW);
  digitalWrite(RELAY_PUMP,   LOW);
  digitalWrite(RELAY_LIGHT,  LOW);
  digitalWrite(RELAY_FAN,    LOW);

  Serial.println(F("=== Теплица запущена ==="));
  Serial.print(F("Профиль: "));
  Serial.println(profile.name);
}

// ─── Чтение датчиков ────────────────────────────────────
void read_sensors()
{
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (!isnan(h)) Parameters.humidity = h;
  if (!isnan(t)) Parameters.temperature = t;

  Parameters.soilhumidity = analogRead(PIN_SOILHUMIDITY);
  Parameters.illumination = analogRead(PIN_PHOTO_SENSOR);
}

// ─── Вспомогательная логика «цель ± допуск» ─────────────
// Возвращает:
//   -1 — ниже нормы (нужно поднять)
//    0 — в норме
//   +1 — выше нормы (нужно опустить)
int deviation_state(float value, float target, float tolerance)
{
  if (value < target - tolerance) return -1;
  if (value > target + tolerance) return +1;
  return 0;
}

// ─── Температура ────────────────────────────────────────
// Возвращает true, если вентилятор нужен для охлаждения.
bool regulate_temperature()
{
  int state = deviation_state(
      Parameters.temperature,
      profile.temp_target,
      profile.temp_tolerance);

  if (state < 0) {
    // Холодно — греть
    heater_on = true;
  } else if (state > 0) {
    // Жарко — охлаждать
    heater_on = false;
  } else {
    // В норме — ничего не трогаем (гистерезис через состояние)
  }

  digitalWrite(RELAY_HEATER, heater_on ? HIGH : LOW);
  return state > 0;
}

// ─── Влажность воздуха ──────────────────────────────────
// Возвращает true, если вентилятор нужен для проветривания.
bool regulate_humidity()
{
  int state = deviation_state(
      Parameters.humidity,
      profile.humidity_target,
      profile.humidity_tolerance);

  return state > 0;  // влажно — нужен вентилятор
}

// ─── Вентилятор: арбитраж ───────────────────────────────
void regulate_fan(bool need_by_temperature, bool need_by_humidity)
{
  fan_on = need_by_temperature || need_by_humidity;
  digitalWrite(RELAY_FAN, fan_on ? HIGH : LOW);
}

// ─── Почва ──────────────────────────────────────────────
void regulate_soil()
{
  int state = deviation_state(
      Parameters.soilhumidity,
      profile.soil_target,
      profile.soil_tolerance);

  if (state < 0) {
    pump_on = true;   // сухо — полить
  } else if (state > 0) {
    pump_on = false;  // мокро — не поливать
  }
  // в норме — не трогаем

  digitalWrite(RELAY_PUMP, pump_on ? HIGH : LOW);
}

// ─── Освещение ──────────────────────────────────────────
void regulate_light()
{
  int state = deviation_state(
      Parameters.illumination,
      profile.light_target,
      profile.light_tolerance);

  if (state < 0) {
    light_on = true;   // темно — включить лампу
  } else if (state > 0) {
    light_on = false;  // светло — выключить
  }
  // в норме — не трогаем

  digitalWrite(RELAY_LIGHT, light_on ? HIGH : LOW);
}

// ─── Отладка ────────────────────────────────────────────
void print_range(const char* label, float value, float target, float tol,
                 const char* unit)
{
  Serial.print(label);
  Serial.print(F(": "));
  Serial.print(value, 1);
  Serial.print(unit);
  Serial.print(F("  норма "));
  Serial.print(target - tol, 1);
  Serial.print(F("–"));
  Serial.print(target + tol, 1);
  Serial.print(unit);
}

void debug_print()
{
  Serial.println(F("──────────────"));
  Serial.print(F("Профиль: "));
  Serial.println(profile.name);

  // Температура
  print_range("T", Parameters.temperature,
              profile.temp_target, profile.temp_tolerance, " C");
  int t_state = deviation_state(Parameters.temperature,
                                profile.temp_target, profile.temp_tolerance);
  if (t_state < 0)      Serial.println(F("  → нужно ТЕПЛЕЕ (обогрев)"));
  else if (t_state > 0) Serial.println(F("  → нужно ХОЛОДНЕЕ (вентилятор)"));
  else                  Serial.println(F("  → норма"));

  // Влажность воздуха
  print_range("H", Parameters.humidity,
              profile.humidity_target, profile.humidity_tolerance, " %");
  int h_state = deviation_state(Parameters.humidity,
                                profile.humidity_target, profile.humidity_tolerance);
  if (h_state > 0)      Serial.println(F("  → нужно СУШЕ (вентилятор)"));
  else if (h_state < 0) Serial.println(F("  → слишком сухо"));
  else                  Serial.println(F("  → норма"));

  // Почва
  Serial.print(F("S: "));
  Serial.print(Parameters.soilhumidity);
  Serial.print(F("  норма "));
  Serial.print(profile.soil_target - profile.soil_tolerance);
  Serial.print(F("–"));
  Serial.print(profile.soil_target + profile.soil_tolerance);
  int s_state = deviation_state(Parameters.soilhumidity,
                                profile.soil_target, profile.soil_tolerance);
  if (s_state < 0)      Serial.println(F("  → нужно ПОЛИТЬ"));
  else if (s_state > 0) Serial.println(F("  → слишком мокро"));
  else                  Serial.println(F("  → норма"));

  // Освещённость
  Serial.print(F("L: "));
  Serial.print(Parameters.illumination);
  Serial.print(F("  норма "));
  Serial.print(profile.light_target - profile.light_tolerance);
  Serial.print(F("–"));
  Serial.print(profile.light_target + profile.light_tolerance);
  int l_state = deviation_state(Parameters.illumination,
                                profile.light_target, profile.light_tolerance);
  if (l_state < 0)      Serial.println(F("  → нужно СВЕТЛЕЕ"));
  else if (l_state > 0) Serial.println(F("  → слишком светло"));
  else                  Serial.println(F("  → норма"));

  // Реле
  Serial.print(F("HEATER: ")); Serial.println(heater_on ? F("ВКЛ") : F("выкл"));
  Serial.print(F("FAN:    ")); Serial.println(fan_on    ? F("ВКЛ") : F("выкл"));
  Serial.print(F("PUMP:   ")); Serial.println(pump_on   ? F("ВКЛ") : F("выкл"));
  Serial.print(F("LIGHT:  ")); Serial.println(light_on  ? F("ВКЛ") : F("выкл"));
}

// ─── Основной цикл ──────────────────────────────────────
void loop()
{
  read_sensors();

  bool need_fan_temp = regulate_temperature();
  bool need_fan_hum  = regulate_humidity();
  regulate_fan(need_fan_temp, need_fan_hum);

  regulate_soil();
  regulate_light();

  unsigned long now = millis();
  if (now - last_debug_ms >= DEBUG_INTERVAL_MS) {
    last_debug_ms = now;
    debug_print();
  }

  delay(PAUSE_TIME_MS);
}
