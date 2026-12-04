#include "Pump.h"

Pump::Pump(uint8_t pin, uint8_t speed)
  : _pin(pin), _speed(speed), _running(false) {}

void Pump::begin() {
  pinMode(_pin, OUTPUT);
  off();
}

void Pump::on() {
  analogWrite(_pin, _speed);
  _running = _speed > 0;
}

void Pump::off() {
  analogWrite(_pin, 0);
  _running = false;
}