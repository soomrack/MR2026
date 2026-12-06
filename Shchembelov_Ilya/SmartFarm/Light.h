class LightSensor {                                                 // Creating class for light sensor
private:
  uint8_t pin;                                                      // Attribute for pin number of the sensor
  uint16_t average_quantity = 250;                                  // Amount of read iterations to calculate average value
  uint32_t summary = 0;                                             // Attribute for calculating average value
  float value;                                                      // Last calculated sensor value (raw)
  float mamps;                                                      // Last calculated value from the sensor in milliamperes
  float lumens;                                                     // Last calculated value from the sensor in lumens
public:
  LightSensor(uint8_t pin) : pin(pin){pinMode(pin, INPUT);}         // Creates object and configures sensors pin to input.
  float get_raw_value();                                            // Method returns raw value from light sensor (0 - 1023)
  float get_lumen_value();                                          // Method returns calculated value from light sensor in lumens
  void set_average(uint16_t quantity);                              // Method to set up iteration quantity for average value calculation
};


void LightSensor::set_average(uint16_t quantity){
  average_quantity = quantity;
  #ifdef DEBUG
    Serial.print("New iteration number is ");
    Serial.println(average_quantity);
  #endif
}

float LightSensor::get_raw_value(){
  for (uint16_t i = 0; i < average_quantity; i++){
    summary += analogRead(pin);
  }
  value = (float)summary / average_quantity;
  summary = 0;
  return value;
}


float LightSensor::get_lumen_value(){
  value = get_raw_value();
  mamps = value * 5 / 1024 * 100;
  lumens = mamps * 2;
  return lumens;

}
