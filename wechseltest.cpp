#include "wechsel.h"
int main() {
  // Kurze Wege dürfen keine volle Bildschirmüberquerung dauern.
  Show moving;
  moving.reset(500, 280);
  moving.start(Low);
  if (moving.duration() >= 3 || moving.delay() > 40)
    return 11;
  double walk = moving.duration();
  moving.start(Chase);
  if (moving.duration() >= walk)
    return 12;
  // Die Blickrichtung soll beim Wechsel zum Aufstehen stetig bleiben.
  moving.play(Guard);
  moving.age = moving.duration() - 4.01;
  moving.sample();
  double gaze = moving.fussel.gaze;
  moving.advance(.02);
  if (std::abs(gaze - moving.fussel.gaze) > .02 || moving.delay() > 100)
    return 13;

  Show resting;
  resting.reset(1280, 720);
  resting.play(Curl);
  for (int i = 1; i < 2400; ++i) {
    resting.advance(.5);
    if (resting.scene != Curl || resting.poseAge() >= scenes[Curl].seconds)
      return 7;
    if (i >= 8 && i <= 2392 &&
        (resting.drops.curl != 1 || resting.fussel.curl != 1))
      return 8;
  }
  resting.advance(.5);
  if (resting.scene == Curl)
    return 9;

  // Mehrere zufällig gemischte Durchläufe mit langen Ruhephasen.
  for (int i = 0; i < 500; ++i) {
    resting.advance(resting.duration());
    if (resting.restDuration > 0 && resting.duration() < 120)
      return 10;
  }
  const QSizeF screens[] = {{1280, 720}, {500, 900}, {2500, 300}};
  for (bool floorOnly : {false, true}) {
    Show s;
    s.floorOnly = floorOnly;
    s.reset(1280, 720);
    Wechsel transition;
    int changes = 0;
    auto run = [&](int seconds, bool multiple = true) {
      for (int i = 0; i < seconds * 4; i++) {
        transition.advance(s, .25, multiple,
                           [&] { return screens[++changes % 3]; });
        if (s.span != screens[changes % 3].width() ||
            s.bottom != Show::floorLevel(screens[changes % 3].height()))
          return false;
        if (floorOnly && (std::abs(s.dy - s.bottom) > .01 ||
                          std::abs(s.fy - s.bottom) > .01))
          return false;
        if (transition.phase == Wechsel::Normal &&
            (s.drops.x < 63 || s.fussel.x > s.span - 63))
          return false;
      }
      return true;
    };
    if (!run(1800) || changes != 0 || transition.automatic)
      return 1;
    transition.leave(s);
    if (!run(1200) || changes != 1)
      return 2;
    transition.setAutomatic(true);
    if (!run(1000, false) || !run(899) || changes != 1 ||
        transition.phase != Wechsel::Normal)
      return 3;
    // Ein manueller Wechsel kurz vor Ablauf startet die Wartezeit neu.
    transition.leave(s);
    for (int i = 0; i < 30 && transition.phase != Wechsel::Normal; ++i)
      if (!run(1))
        return 4;
    if (!run(899) || changes != 2 || transition.phase != Wechsel::Normal)
      return 4;
    // Ein langer Schlaf darf den Monitorwechsel nicht um 20 Minuten verzögern.
    s.play(Curl);
    if (!run(70) || changes != 3 || !run(960) || changes != 4)
      return 5;
    transition.setAutomatic(false);
    if (!run(1800) || changes != 4)
      return 6;
  }
}
