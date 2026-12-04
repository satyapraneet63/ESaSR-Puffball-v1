// Pump.h — one DC pump switched by one low-side MOSFET (PWM on the gate)
#pragma once
#include <Arduino.h>

class Pump {
public:
  Pump(uint8_t pin, uint8_t speed);
  void begin();                 // set pin, pump off
  void on();                    // run at this pump's own speed
  void off();
  bool isRunning() const { return _running; }

private:
  uint8_t _pin;
  uint8_t _speed;               // PWM 0–255; each pump has its own (different supplies)
  bool _running;
};