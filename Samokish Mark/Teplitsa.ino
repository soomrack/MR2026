#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>

#define SOILSENSOR A0 //датчик влажности для земли

#define DHTPIN 8 //подключение DHT 11 к цифровому 2, этот для воздуха
#define DHTTYPE    DHT11

#define CONTROLBUTTON 3

#define PHOTORESISTOR A1 //фоторезистор на А1 - датчик освещения
#define LAMP 6 //просто светодиод. сейчас заменяет лампочку


DHT_Unified dht(DHTPIN, DHTTYPE);

int delayMS; // - ограничимся 32 секундами максимум

void setup() {
// put your setup code here, to run once:
   Serial.begin(9600);
  // Initialize device.

  // - Датчики:
//  1. температура воздуха - конкретный датчик
  //2. влажность воздуха - конкретный датчик - 2 в 1 DHT11

  
  dht.begin();
  
   Serial.println(F("DHT 11. Запуск"));
     sensor_t sensor;
     sensors_event_t event;
      
     
     dht.temperature().getSensor(&sensor);
     dht.temperature().getEvent(&event);
     
  Serial.println(F("------------------------------------"));
  Serial.println(F("Temperature Sensor DHT11 for air"));
  Serial.print  (F("Sensor Type: ")); Serial.println(sensor.name);
  Serial.print  (F("Driver Ver:  ")); Serial.println(sensor.version);
  Serial.print  (F("Unique ID:   ")); Serial.println(sensor.sensor_id);
  Serial.print  (F("Max Value:   ")); Serial.print(sensor.max_value); Serial.println(F("°C"));
  Serial.print  (F("Min Value:   ")); Serial.print(sensor.min_value); Serial.println(F("°C"));
  Serial.print  (F("Resolution:  ")); Serial.print(sensor.resolution); Serial.println(F("°C"));
  Serial.println(F("------------------------------------"));
  if (isnan(event.temperature)) {
    Serial.println(F("DHT11 Точно подключен? Температуру не прочитать"));
  }
  else {
    Serial.print(F("Температура в момент старта:"));
    Serial.print(event.temperature);
    Serial.println(F("°C"));
  }


     dht.humidity().getSensor(&sensor);
     dht.humidity().getEvent(&event);
  Serial.println(F("Humidity Sensor DHT11 for air"));
  Serial.print  (F("Sensor Type: ")); Serial.println(sensor.name);
  Serial.print  (F("Driver Ver:  ")); Serial.println(sensor.version);
  Serial.print  (F("Unique ID:   ")); Serial.println(sensor.sensor_id);
  Serial.print  (F("Max Value:   ")); Serial.print(sensor.max_value); Serial.println(F("%"));
  Serial.print  (F("Min Value:   ")); Serial.print(sensor.min_value); Serial.println(F("%"));
  Serial.print  (F("Resolution:  ")); Serial.print(sensor.resolution); Serial.println(F("%"));
  Serial.println(F("------------------------------------"));
  if (isnan(event.relative_humidity)) {
    Serial.println(F("DHT11 Точно подключен? Влажность не прочитать"));
  }
  else {
    Serial.println(F("Влажность в момент старта: "));
    Serial.print(event.relative_humidity);
    Serial.println(F("%"));
  }
  // Set delay between sensor readings based on sensor details.
  delayMS = sensor.min_delay / 1000;

  int val = analogRead(PHOTORESISTOR);
  Serial.println(F("Яркость в момент старта:"));
  Serial.println(val);
  if (val < 300) {
    Serial.print(F("Ярко"));
  } else {
    Serial.print(F("Темно"));
  }

int vlag = analogRead(SOILSENSOR);
Serial.println (F("Влажность ЗЕМЛИ в момент старта"));
Serial.println (vlag);





digitalWrite(LAMP, HIGH);
Serial.println("Лампочка зажглась?");
delay(5000);
digitalWrite(LAMP, LOW);
Serial.println("Лампочка погасла?");


Serial.println(F("Нажми кнопку для запуска основного кода"));

  while (digitalRead(CONTROLBUTTON) == HIGH) {
    // таинственное ожидание старта...
  }
  // для избежания дребезга контакта
  Serial.println(F("Запуск основного кода"));
}

     
   
  //3. влажность почвы - опять
 // 4. освещенность - фоторезистор лол
//- Актуаторы:
  //1. вентилятор - мотор и вероятно контроллер мотора, скорее всего PWM
  //2. нагреватель - ну... медная труба-короткое замыкание?
  //3. лампа - светодиод
  //4. помпа - просто модуль ведь, да? 
  
  // старт - снятие занчений со всех датчиков - проверка на адеватность, какой-то способ визуальнтго подтверждения значений.

  
  // 


void loop() {
// put your main code here, to run repeatedly:
 // Delay between measurements.
  delay(delayMS);
  // Get temperature event and print its value.
  sensors_event_t event;
  dht.temperature().getEvent(&event);
  if (isnan(event.temperature)) {
    Serial.println(F("Error reading temperature!"));
  }
  else {
    Serial.print(F("Temperature: "));
    Serial.print(event.temperature);
    Serial.println(F("°C"));
  }
  // Get humidity event and print its value.
  dht.humidity().getEvent(&event);
  if (isnan(event.relative_humidity)) {
    Serial.println(F("Error reading humidity!"));
  }
  else {
    Serial.print(F("Humidity: "));
    Serial.print(event.relative_humidity);
    Serial.println(F("%"));
  }






//int val = analogRead(PIN_PHOTO_SENSOR);
  //Serial.println(val);

  //int ledPower = map(val, 0, 1023, 0, 255); // Преобразуем полученное значение в уровень PWM-сигнала. Чем меньше значение освещенности, тем меньше мощности мы должны подавать на светодиод через ШИМ.

  //analogWrite(PIN_LED, ledPower); // Меняем яркость

int Photopower = analogRead(A1);
int Lamppower =  Photopower / 4;
digitalWrite (LAMP,Lamppower) ;






  
// в зависимости от того или иного ввода меняется значение актуатора.
}
