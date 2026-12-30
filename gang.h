#pragma once
#include <cmath>

inline double schritt(bool fussel) { return fussel ? 23. : 26.; }
inline double laufphase(double strecke, bool fussel) {
  return strecke * M_PI / schritt(fussel) + (fussel ? 1.2 : 0.);
}
struct Pfote {
  double vor, hoch;
};
inline Pfote pfote(double phase, bool fussel) {
  const double u = std::fmod(phase / M_PI, 2.);
  const double l = schritt(fussel);
  // Standphase: die Körperbewegung am Boden genau ausgleichen.
  if (u < 1.)
    return {l * (.5 - u), 0.};
  // Schwungphase: in einem flachen Bogen wieder nach vorn.
  const double v = u - 1., b = std::sin(M_PI * v);
  return {l * (v * v * (3. - 2. * v) - .5), 7. * b * b};
}
