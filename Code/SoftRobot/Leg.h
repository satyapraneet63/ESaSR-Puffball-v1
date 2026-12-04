// Leg.h — one leg = one 3-way valve choosing inflate or deflate manifold
#pragma once
#include <Arduino.h>

enum class LegState : uint8_t { Deflate, Inflate };

class Leg {
public:
  Leg(uint8_t valvePin, bool poweredIsInflate);
  void begin();                 // set pin, start on the deflate side
  void set(LegState state);
  LegState state() const { return _state; }

private:
  uint8_t _pin;
  bool _poweredIsInflate;
  LegState _state;
};
