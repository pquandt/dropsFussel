#pragma once
#include "regie.h"

// Die beiden Hälften des Übergangs verwenden dieselbe Gangart wie Walk.
struct Wechsel {
  enum Phase { Normal, Leaving, Arriving };
  Phase phase = Normal;
  static constexpr double interval = 15 * 60;
  bool automatic = false;
  double elapsed = 0;
  int direction = 1;
  double relativeHeight = 1;

  void setAutomatic(bool enabled) {
    automatic = enabled;
    elapsed = 0;
  }

  void leave(Show &s) {
    elapsed = 0;
    phase = Leaving;
    s.start(Walk);
    direction = s.base + 47 < s.span / 2 ? -1 : 1;
    relativeHeight = s.top / s.bottom;
    s.goal = {direction > 0 ? s.span + 76 : -170, s.top};
    s.sample();
  }

  template <typename NextScreen>
  void advance(Show &s, double dt, bool multiple, NextScreen nextScreen) {
    if (!multiple)
      elapsed = 0;
    else if (automatic && phase == Normal)
      elapsed += dt;

    // Bei langen Ruhephasen vor dem Bildschirmwechsel sanft aufstehen.
    if (automatic && multiple && elapsed >= interval && s.restDuration > 0 &&
        s.age >= 4)
      s.restDuration = std::min(s.restDuration, s.age + 4);

    if (s.age + dt < s.duration() || s.scene == Flee) {
      s.advance(dt);
      return;
    }
    if (phase == Arriving) {
      phase = Normal;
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
    } else if (automatic && multiple && elapsed >= interval) {
      leave(s);
      return;
    }
    s.advance(dt);
  }
};
