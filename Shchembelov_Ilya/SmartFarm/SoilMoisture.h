class SoilSensor {                                                // Creating class for soil moisture sensor
private:
  uint8_t pin;                                                    // Attribute for pin number of the sensor
  uint16_t m_value;                                               // Last raw value from the sensor
  uint16_t air_soil = 400;                                        // Border between air and dry soil
  uint16_t wet_dry = 200;                                         // Border between wet and dry soil
public:
  SoilSensor(uint8_t pin)                                         // Creates object and configures sensors pin to input
    : pin(pin) {
    pinMode(pin, INPUT);
  }
  void set_air_soil_border(uint16_t value);                       // Method to set up border between air and dry soil
  void set_wet_dry_border(uint16_t value);                        // Method to set up border between wet and dry soil
  uint16_t get_raw_moisture();                                    // Method returns raw value from soil moisture sensor
  uint8_t get_moisture_level();                                   // Method returns soil moisture level
};

void SoilSensor::set_air_soil_border(uint16_t value) {
  air_soil = value;
#ifdef DEBUG
  Serial.print("New value for border between air and dry soil is set to ");
  Serial.println(air_soil);
#endif
}

void SoilSensor::set_wet_dry_border(uint16_t value) {
  wet_dry = value;
#ifdef DEBUG
  Serial.print("New value for border between wet and dry soil is set to ");
  Serial.println(wet_dry);
#endif
}

uint16_t SoilSensor::get_raw_moisture() {
  m_value = analogRead(pin);
#ifdef DEBUG
  Serial.print("Raw moisture value ");
  Serial.println(m_value);
#endif
  return m_value;
}

uint8_t SoilSensor::get_moisture_level(){
  get_raw_moisture();
  if (m_value < wet_dry) return 0;
  else if (m_value < air_soil) return 1;
  else return 2;
}
