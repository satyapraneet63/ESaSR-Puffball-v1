#include "Leg.h"

Leg::Leg(uint8_t valvePin, bool poweredIsInflate)
  : _pin(valvePin), _poweredIsInflate(poweredIsInflate), _state(LegState::Deflate) {}

void Leg::begin() {
  pinMode(_pin, OUTPUT);
  set(LegState::Deflate);
}

void Leg::set(LegState state) {
  _state = state;
  bool inflate = (state == LegState::Inflate);
  digitalWrite(_pin, (inflate == _poweredIsInflate) ? HIGH : LOW);
}
