class Fan {                                                       // Creating class for ventilation fan
private:
  uint8_t pin;                                                    // Attribute for pin number of the fan
  uint8_t state;                                                  // Current fan state
public:
  Fan(uint8_t pin) : pin(pin) { pinMode(pin, OUTPUT); off(); }    // Creates object and configures fan pin to output
  virtual ~Fan() {}                                               // Virtual destructor for correct inheritance
  virtual void on();                                              // Method to turn the fan on
  virtual void off();                                             // Method to turn the fan off
  virtual uint8_t get_state();                                    // Method returns current fan state
  virtual void set_level(uint8_t level);                          // One fan: any level above 0 turns it on
};


void Fan::on(){
  digitalWrite(pin, HIGH);
  state = 1;
  #ifdef DEBUG
    Serial.println("Fan is turned on");
  #endif
}

void Fan::off(){
  digitalWrite(pin, LOW);
  state = 0;
  #ifdef DEBUG
    Serial.println("Fan is turned off");
  #endif
}

uint8_t Fan::get_state(){
  #ifdef DEBUG
    Serial.print("Fan state is ");
    Serial.println(state);
  #endif
  return state;
}


void Fan::set_level(uint8_t level){
  if (level > 0) on(); else off();
}


class Fan_x3 : public Fan {
private:
  Fan fans[3];
public:
  Fan_x3(uint8_t pin1, uint8_t pin2, uint8_t pin3);
  void on() override;
  void off() override;
  uint8_t get_state() override;
  void set_level(uint8_t level) override;                         // Level sets how many fans work
};


Fan_x3::Fan_x3(uint8_t pin1, uint8_t pin2, uint8_t pin3)
  : Fan(pin1), fans{Fan(pin1), Fan(pin2), Fan(pin3)} {}

void Fan_x3::on() {
  for (uint8_t i = 0; i < 3; i++) {
    fans[i].on();
  }
}

void Fan_x3::off() {
  for (uint8_t i = 0; i < 3; i++) {
    fans[i].off();
  }
}

uint8_t Fan_x3::get_state() {
  uint8_t s = 0;
  for (uint8_t i = 0; i < 3; i++) {
    s |= fans[i].get_state();
  }
  return s;
}

void Fan_x3::set_level(uint8_t level) {
  for (uint8_t i = 0; i < 3; i++) {
    if (i < level) fans[i].on(); else fans[i].off();
  }
}
