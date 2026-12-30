#pragma once
#include "regie.h"

// Die beiden Hälften des Übergangs verwenden dieselbe Gangart wie Walk.
struct Wechsel {
  enum Phase { Normal, Leaving, Arriving };
  Phase phase = Normal;
  int remaining = 2;
  int direction = 1;
  double relativeHeight = 1;

  void leave(Show &s) {
    phase = Leaving;
    s.start(Walk);
    direction = s.base + 47 < s.span / 2 ? -1 : 1;
    relativeHeight = s.top / s.bottom;
    s.goal = {direction > 0 ? s.span + 76 : -170, s.top};
    s.sample();
  }

  template <typename NextScreen>
  void advance(Show &s, double dt, bool multiple, NextScreen nextScreen) {
    if (s.age + dt < s.duration() || s.scene == Flee) {
      s.advance(dt);
      return;
    }
    if (phase == Arriving) {
      phase = Normal;
      remaining = 3;
    } else if (phase == Leaving) {
      phase = Arriving;
      const QSizeF size = nextScreen();
      s.span = size.width();
      s.bottom = Show::floorLevel(size.height());
      s.top = s.floorOnly ? s.bottom : std::max(4., relativeHeight * s.bottom);
      s.base = direction > 0 ? -170 : s.span + 76;
      // start() übernimmt sonst den Endpunkt der vorherigen Route.
      s.scene = Tease;
      s.start(Walk);
      s.goal = {direction > 0 ? std::min(260., s.span - 208)
                              : std::max(70., s.span - 350),
                s.top};
      s.sample();
      return;
    } else if (multiple && --remaining == 0) {
      leave(s);
      return;
    }
    s.advance(dt);
  }
};
