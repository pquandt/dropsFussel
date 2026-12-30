#include "wechsel.h"
int main() {
  const QSizeF screens[] = {{1280, 720}, {500, 900}, {2500, 300}};
  for (bool floorOnly : {false, true}) {
    Show s;
    s.floorOnly = floorOnly;
    s.reset(1280, 720);
    Wechsel transition;
    int changes = 0;
    for (int i = 0; i < 20000; i++) {
      transition.advance(s, .1, i >= 500,
                         [&] { return screens[++changes % 3]; });
      if (i < 500 && changes)
        return 1;
      if (s.span != screens[changes % 3].width() ||
          s.bottom != Show::floorLevel(screens[changes % 3].height()))
        return 2;
      if (floorOnly &&
          (std::abs(s.dy - s.bottom) > .01 || std::abs(s.fy - s.bottom) > .01))
        return 3;
      if (transition.phase == Wechsel::Normal &&
          (s.drops.x < 63 || s.fussel.x > s.span - 63))
        return 4;
    }
    if (changes < 10)
      return 5;
  }
}
