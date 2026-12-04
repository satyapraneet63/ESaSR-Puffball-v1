// Gaits.h — behaviour library. Edit or add sequences here.
#pragma once
#include "Behaviour.h"

// Leg bits: index matches Config::VALVE_PINS (leg 1 = pin 13, ...)
constexpr LegMask LEG_1 = 1 << 0;
constexpr LegMask LEG_2 = 1 << 1;
constexpr LegMask LEG_3 = 1 << 2;
constexpr LegMask LEG_4 = 1 << 3;
constexpr LegMask NONE  = 0;
constexpr LegMask ALL   = LEG_1 | LEG_2 | LEG_3 | LEG_4;

#define STEPS(arr) arr, (uint8_t)(sizeof(arr) / sizeof(arr[0]))

namespace Gaits {
  //                 mask            pumpMs  holdMs
  const Step RELAX[] = {
    { NONE,                 2000,   0 },
  };

  const Step WALK[] = {
    { LEG_1 | LEG_3,        2000,   500 },
    { LEG_2 | LEG_4,        2000,   500 },
  };

  const Step RIPPLE[] = {
    { LEG_1,                1500,   300 },
    { LEG_2,                1500,   300 },
    { LEG_3,                1500,   300 },
    { LEG_4,                1500,   300 },
  };

  const Step PUFF[] = {
    { ALL,                  2500,  1000 },
    { NONE,                 2500,  1000 },
  };
}
