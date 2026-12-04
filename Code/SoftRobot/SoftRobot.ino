// SoftRobot.ino — wiring of objects + top-level behaviour selection
//
// Layers:
//   Pump / Leg      hardware: one pump, one valve
//   Pneumatics      control:  set leg pattern, run the right pumps (non-blocking)
//   Behaviour       sequencing: plays a list of Steps
//   Gaits.h         the behaviours themselves
//
// Serial commands (115200 baud): w = walk, r = ripple, p = puff, x = relax, s = stop

#include "Config.h"
#include "Pump.h"
#include "Leg.h"
#include "Pneumatics.h"
#include "Behaviour.h"
#include "Gaits.h"

Pump inflatePump(Config::INFLATE_PIN, Config::INFLATE_SPEED);
Pump deflatePump(Config::DEFLATE_PIN, Config::DEFLATE_SPEED);

Leg legs[Config::NUM_LEGS] = {
  Leg(Config::VALVE_PINS[0], Config::POWERED_IS_INFLATE),
  Leg(Config::VALVE_PINS[1], Config::POWERED_IS_INFLATE),
  Leg(Config::VALVE_PINS[2], Config::POWERED_IS_INFLATE),
  Leg(Config::VALVE_PINS[3], Config::POWERED_IS_INFLATE),
};

Pneumatics pneumatics(legs, Config::NUM_LEGS, inflatePump, deflatePump, Config::VALVE_SETTLE_MS);
Behaviour behaviour(pneumatics);

void handleSerial() {
  if (!Serial.available()) return;
  char c = Serial.read();
  switch (c) {
    case 'w': behaviour.play(STEPS(Gaits::WALK),   true);  Serial.println("walk");   break;
    case 'r': behaviour.play(STEPS(Gaits::RIPPLE), true);  Serial.println("ripple"); break;
    case 'p': behaviour.play(STEPS(Gaits::PUFF),   true);  Serial.println("puff");   break;
    case 'x': behaviour.play(STEPS(Gaits::RELAX),  false); Serial.println("relax");  break;
    case 's': behaviour.stop();                            Serial.println("stop");   break;
  }
}

void setup() {
  Serial.begin(Config::SERIAL_BAUD);
  pneumatics.begin();
  behaviour.play(STEPS(Gaits::RELAX), false);  // start from a known, empty state
}

void loop() {
  handleSerial();
  pneumatics.update();
  behaviour.update();
}
