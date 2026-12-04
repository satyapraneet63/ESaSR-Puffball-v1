// Config.h — every pin and tuning value lives here
#pragma once
#include <Arduino.h>

namespace Config {
  // ----- Legs / valves -----
  constexpr uint8_t NUM_LEGS = 4;
  constexpr uint8_t VALVE_PINS[NUM_LEGS] = {13, 12, 11, 10};
  // true  = energised valve connects the leg to the INFLATE manifold
  // false = energised valve connects the leg to the DEFLATE manifold
  constexpr bool POWERED_IS_INFLATE = false;   // set from the SingleLegTest

  // ----- Pumps (IRL540N low-side MOSFETs, PWM on the gate) -----
  constexpr uint8_t INFLATE_PIN   = 6;    // inflate pump, on the 12 V supply
  constexpr uint8_t DEFLATE_PIN   = 5;    // deflate pump, on the 5 V supply
  constexpr uint8_t INFLATE_SPEED = 96;   // 12 V x 96/255 ≈ 4.5 V average (CHECK pump rating)
  constexpr uint8_t DEFLATE_SPEED = 230;  // 5 V x 230/255 ≈ 4.5 V average

  // ----- Timing -----
  constexpr unsigned long VALVE_SETTLE_MS = 30;  // valve switch time before pumps start

  constexpr unsigned long SERIAL_BAUD = 115200;
}
