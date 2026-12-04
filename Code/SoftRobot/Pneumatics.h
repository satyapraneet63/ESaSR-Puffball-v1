// Pneumatics.h — control layer: legs + pumps, non-blocking
#pragma once
#include <Arduino.h>
#include "Leg.h"
#include "Pump.h"

// Bit i set = leg i on the inflate side, clear = deflate side
typedef uint8_t LegMask;

class Pneumatics {
public:
    Pneumatics(Leg* legs, uint8_t numLegs, Pump& inflatePump, Pump& deflatePump, unsigned long settleMs);
    
  void begin();
  void apply(LegMask mask, unsigned long pumpMs); // set valves, then pump for pumpMs
  void stop();                                    // pumps off now, valves unchanged
  void update();                                  // call every loop()
  bool busy() const { return _phase != Phase::Idle; }

private:
  enum class Phase : uint8_t { Idle, Settling, Pumping };

  Leg* _legs;
  uint8_t _numLegs;
  Pump& _inflate;
  Pump& _deflate;
  unsigned long _settleMs;

  Phase _phase;
  unsigned long _phaseStart;
  unsigned long _pumpMs;
  bool _needInflate, _needDeflate;
};
