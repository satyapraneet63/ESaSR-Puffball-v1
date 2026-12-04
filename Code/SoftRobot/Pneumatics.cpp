#include "Pneumatics.h"

Pneumatics::Pneumatics(Leg* legs, uint8_t numLegs, Pump& inflatePump, Pump& deflatePump, unsigned long settleMs): _legs(legs), _numLegs(numLegs), _inflate(inflatePump), _deflate(deflatePump), _settleMs(settleMs), _phase(Phase::Idle), _phaseStart(0), _pumpMs(0), _needInflate(false), _needDeflate(false) {}

void Pneumatics::begin() {
  _inflate.begin();
  _deflate.begin();
  for (uint8_t i = 0; i < _numLegs; i++) _legs[i].begin();
}

void Pneumatics::apply(LegMask mask, unsigned long pumpMs) {
  stop();  // pumps off while valves switch

  _needInflate = false;
  _needDeflate = false;
  for (uint8_t i = 0; i < _numLegs; i++) {
    bool inflate = mask & (1 << i);
    _legs[i].set(inflate ? LegState::Inflate : LegState::Deflate);
    if (inflate) _needInflate = true; else _needDeflate = true;
  }

  _pumpMs = pumpMs;
  _phase = Phase::Settling;
  _phaseStart = millis();
}

void Pneumatics::stop() {
  _inflate.off();
  _deflate.off();
  _phase = Phase::Idle;
}

void Pneumatics::update() {
  unsigned long now = millis();

  switch (_phase) {
    case Phase::Idle:
      break;

    case Phase::Settling:
      if (now - _phaseStart >= _settleMs) {
        // Only run a pump if some leg is on its side (never dead-head)
        if (_needInflate) _inflate.on();
        if (_needDeflate) _deflate.on();
        _phase = Phase::Pumping;
        _phaseStart = now;
      }
      break;

    case Phase::Pumping:
      if (now - _phaseStart >= _pumpMs) stop();
      break;
  }
}
