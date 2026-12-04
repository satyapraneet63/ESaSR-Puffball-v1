// Behaviour.h — plays a sequence of Steps on the Pneumatics layer
#pragma once
#include <Arduino.h>
#include "Pneumatics.h"

struct Step {
  LegMask mask;          // which legs inflate (bit set) vs deflate
  unsigned long pumpMs;  // how long pumps run
  unsigned long holdMs;  // pause after pumping, before next step
};

class Behaviour {
public:
  explicit Behaviour(Pneumatics& pneumatics);

  void play(const Step* steps, uint8_t count, bool loop);
  void stop();
  void update();          // call every loop()
  bool isPlaying() const { return _playing; }

private:
  void startStep();

  Pneumatics& _pn;
  const Step* _steps;
  uint8_t _count, _index;
  bool _loop, _playing, _holding;
  unsigned long _holdStart;
};
