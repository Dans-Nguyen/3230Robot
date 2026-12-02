// component class for the ship button
// uno pin 13
// when button pressed = 0
// when button not pressed = 1

#ifndef BUTTON_H
#define BUTTON_H

class Button {
  public:
  Button(uint8_t pin) : _pin(pin) {}

  void begin() {
    pinMode(_pin, INPUT_PULLUP);
  }

  bool state() {
    return digitalRead(_pin);
  }

  private:
  uint8_t _pin;

};

#endif