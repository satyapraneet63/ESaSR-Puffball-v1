#include "Behaviour.h"

Behaviour::Behaviour(Pneumatics& pneumatics) : _pn(pneumatics), _steps(nullptr), _count(0), _index(0), _loop(false), _playing(false), _holding(false), _holdStart(0) {}

void Behaviour::play(const Step* steps, uint8_t count, bool loop) {
  if (steps == nullptr || count == 0) return;
  _steps = steps;
  _count = count;
  _loop = loop;
  _index = 0;
  _playing = true;
  startStep();
}

void Behaviour::stop() {
  _playing = false;
  _pn.stop();
}

void Behaviour::startStep() {
  _holding = false;
  _pn.apply(_steps[_index].mask, _steps[_index].pumpMs);
}

void Behaviour::update() {
  if (!_playing || _pn.busy()) return;

  // Pumping finished: start the hold
  if (!_holding) {
    _holding = true;
    _holdStart = millis();
    return;
  }
  if (millis() - _holdStart < _steps[_index].holdMs) return;

  // Next step
  _index++;
  if (_index >= _count) {
    if (!_loop) { _playing = false; return; }
    _index = 0;
  }
  startStep();
}
