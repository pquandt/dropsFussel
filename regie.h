#pragma once
#include <QRandomGenerator>
#include <QLineF>
#include "zeichnung.h"

enum Scene {
  Tease,
  Wash,
  Watch,
  Blink,
  Stalk,
  Stretch,
  Rally,
  Yawn,
  Nap,
  Walk,
  Scratch,
  Face,
  Curl,
  Roll,
  Arch,
  Sniff,
  Sit,
  Cuddle,
  Guard,
  Wander,
  Chase,
  Bound,
  Diagonal,
  High,
  Low,
  Yarn,
  Butterfly,
  Leaf,
  Knead,
  Boop,
  Count,
  Flee
};
struct Cue {
  const char *name;
  double seconds;
};
constexpr Cue scenes[Count] = {{"Pfotenstreich", 5},
                               {"Katzenwäsche", 6},
                               {"Fliege beobachten", 6},
                               {"Langsam blinzeln", 5},
                               {"Anschleichen und springen", 6},
                               {"Aufwachen und strecken", 6},
                               {"Zusammenhalten", 6},
                               {"Ansteckendes Gähnen", 6},
                               {"Gemeinsam dösen", 19},
                               {"Spaziergang", 6},
                               {"Hinterm Ohr kratzen", 6},
                               {"Gesicht putzen", 7},
                               {"Eingerollt schlafen", 48},
                               {"Auf dem Rücken spielen", 6},
                               {"Katzenbuckel", 5},
                               {"Eine Spur wittern", 7},
                               {"Aussicht genießen", 36},
                               {"Aneinander kuscheln", 30},
                               {"Fussel hält Wache", 28},
                               {"Fussels Erkundungstour", 13},
                               {"Wettlauf", 7},
                               {"Freudensprünge", 5},
                               {"Quer über den Bildschirm", 13},
                               {"Zum oberen Rand", 12},
                               {"Zurück nach unten", 12},
                               {"Wollknäuel", 8},
                               {"Schmetterling", 7},
                               {"Herbstblatt", 7},
                               {"Milchtritt", 7},
                               {"Nasenstups", 5}};
double ease(double u) {
  u = std::clamp(u, 0., 1.);
  return u * u * (3 - 2 * u);
}
struct Show {
  Pose drops{0}, fussel{0};
  double base = 0, span = 0, time = 0, age = 0;
  double top = 0, bottom = 0, dy = 0, fy = 0;
  QPointF fromD, fromF, goal;
  double lookUntil = -1, cooldown = -1;
  QPointF mouse;
  bool floorOnly = false;
  bool route() const {
    return scene == Walk || scene == Diagonal || scene == High ||
           scene == Low || scene == Chase || scene == Flee;
  }
  double restDuration = 0;
  double duration() const {
    if (restDuration > 0)
      return restDuration;
    if (scene == Flee)
      return 2.45;
    if (route()) {
      // Gleiche Schrittlänge und Geschwindigkeit auch bei kurzen Wegen.
      const double distance = std::hypot(goal.x() - base, goal.y() - top);
      const double speed = scene == Chase ? 155. : 88.;
      return std::max(1.4, .56 + distance / speed);
    }
    return scenes[scene].seconds;
  }

  // Nur die Haltung verlängern. Blick, Atmung und Ohren laufen in Echtzeit.
  double poseAge() const {
    if (!restDuration)
      return age;
    const double length = scenes[scene].seconds;
    const double remaining = duration() - age;
    if (remaining <= 4)
      return length - remaining;
    return std::min(age, length - 4);
  }

  void play(Scene next) {
    start(next);
    auto *rng = QRandomGenerator::global();
    switch (next) {
    case Sit:
    case Guard:
      restDuration = rng->bounded(120, 301);
      break;
    case Cuddle:
      restDuration = rng->bounded(240, 541);
      break;
    case Nap:
      restDuration = rng->bounded(480, 841);
      break;
    case Curl:
      restDuration = 20 * 60;
      break;
    default:
      break;
    }
  }
  int direction = 1;
  Scene scene = Tease;
  QList<Scene> queue;
  static double floorLevel(double height) { return height - 104 - 52 * height / 1440; }
  void reset(double width, double height = 600) {
    bottom = floorLevel(height);
    top = bottom;
    dy = fy = top;
    span = width;
    base = span * .46;
    queue = {Sit, Face, Walk, Yawn, Curl, Stretch, Blink, Cuddle};
    scene = Tease;
    start(Tease);
    sample();
  }
  void start(Scene next) {
    fromD = {drops.x, dy};
    fromF = {fussel.x, fy};
    if (route()) {
      base = std::clamp(drops.x, 70., span - 208);
      top = std::clamp(dy, 4., bottom);
    }
    scene = next;
    restDuration = 0;
    age = 0;
    direction = base < (span - 140) / 2 ? 1 : -1;
    double distance = scene == Walk       ? 235
                      : scene == Chase    ? 510
                      : scene == Diagonal ? span
                                          : 320;
    double y = top;
    if (scene == High)
      y = 8;
    if (scene == Low)
      y = bottom;
    if (scene == Diagonal)
      y = top > bottom * .5 ? bottom * .18 : bottom * .84;
    goal = {std::clamp(base + distance * direction, 70., span - 208),
            floorOnly ? bottom : y};
  }
  bool pointer(QPointF point) {
    if (time < cooldown || scene == Flee)
      return false;
    auto dist = [&](Pose a, double y) {
      return QLineF(point, {a.x, y + 66 - a.hop}).length();
    };
    double distanceToMouse = std::min(dist(drops, dy), dist(fussel, fy));
    mouse = point;
    lookUntil = time + .5;
    if (distanceToMouse > 155)
      lookUntil = -1;
    if (distanceToMouse > 50)
      return false;
    start(Flee);
    cooldown = time + 4;
    direction = point.x() < base + 47 ? 1 : -1;
    if (base + direction * 230 < 70 || base + direction * 230 > span - 208)
      direction = -direction;
    goal = {std::clamp(base + direction * 290., 70., span - 208),
            floorOnly ? bottom
                      : std::clamp(top + (top > bottom / 2 ? -125 : 125), 4.,
                                   bottom)};
    sample();
    return true;
  }
  void advance(double dt) {
    time += dt;
    age += dt;
    if (age >= duration()) {
      if (queue.isEmpty()) {
        QList<Scene> games = {Wash,    Watch, Blink,     Stalk, Rally, Tease,
                             Scratch, Face,  Roll,      Arch,  Sniff, Wander,
                             Bound,   Yarn,  Butterfly, Leaf,  Knead, Boop};
        auto &rng = *QRandomGenerator::global();
        std::shuffle(games.begin(), games.end(), rng);
        QList<Scene> moves = {Walk, Diagonal, Chase, High, Low};
        std::shuffle(moves.begin(), moves.end(), rng);
        // Zehn kurze Spielphasen mit je ein bis drei Aktionen.
        for (int round = 0; round < 2; ++round) {
          QList<Scene> rests = {Sit, Guard, Nap, Curl, Cuddle};
          std::shuffle(rests.begin(), rests.end(), rng);
          for (int i = 0; i < 5; ++i) {
            queue << games.takeFirst();
            if (i != 0)
              queue << games.takeFirst();
            if (i % 2 == round)
              queue << moves.takeFirst();
            if (rests[i] == Curl)
              queue << Yawn;
            queue << rests[i];
            if (rests[i] == Curl)
              queue << Stretch;
          }
        }
        if (queue.first() == scene)
          queue.swapItemsAt(0, 1);
      }
      play(queue.takeFirst());
    }
    sample();
  }
  void sample() {
    auto &d = drops;
    auto &f = fussel;
    dy = fy = top;
    d = Pose{base};
    f = Pose{base + 94};
    f.dir = -1;
    double u = poseAge();
    auto pulse = [&](double begin, double end, double edge) {
      return ease((u - begin) / edge) * ease((end - u) / edge);
    };
    auto jump = [&](double at, double length) {
      double v = std::clamp((u - at) / length, 0., 1.);
      return 4 * v * (1 - v);
    };
    auto step = [](Pose &p, double delta, int face) {
      p.x += delta;
      p.phase = std::abs(delta) * M_PI / 28;
      p.walks = true;
      p.dir = face;
    };
    double room = std::min(100., span - base - 160);
    switch (scene) {
    case Tease:
      f.tilt = pulse(.1, 1.3, .4);
      f.x -= 8 * pulse(.4, 2.1, .45);
      f.paw = pulse(.8, 1.33, .24) + pulse(1.46, 2, .22);
      d.ears = pulse(1, 2.9, .26);
      d.tilt = -.8 * pulse(1.55, 2.65, .3);
      d.paw = pulse(2, 2.65, .23);
      f.hop = 17 * jump(2.15, .62);
      f.x += 31 * pulse(2.15, 4.7, .74);
      d.soft = pulse(3.2, 4.45, .42);
      break;
    case Wash:
      d.sit = pulse(0, 6, .68);
      f.sit = pulse(0, 5.9, .51);
      f.lick = pulse(.25, 3.8, .4) * (.94 + .06 * cos(8 * u));
      d.lick = pulse(2, 5.75, .65) * (.94 + .06 * sin(6 * u));
      break;
    case Watch:
      f.gaze = sin(2.7 * u) * pulse(0, 6, .45);
      d.gaze = -sin(2.7 * (u - .25)) * pulse(.25, 6, .5);
      f.tilt = .85 * f.gaze;
      d.tilt = .48 * d.gaze;
      f.paw = pulse(3.3, 4, .27);
      d.ears = pulse(4.1, 4.8, .25);
      break;
    case Blink:
      d.soft = pulse(.45, 2.35, .67);
      f.soft = pulse(1.75, 3.65, .56);
      d.tilt = .38 * pulse(.15, 4, .9);
      f.tilt = -.6 * pulse(1.2, 4.7, .8);
      d.x += 4 * pulse(.5, 4.6, 1);
      f.x -= 4 * pulse(.9, 4.55, 1);
      break;
    case Stalk: {
      double dist = room * pulse(.12, 4.48, 1.3);
      if (u > .12 && u < 1.42)
        step(f, dist, 1);
      else if (u > 3.18 && u < 4.48) {
        step(f, dist, -1);
        f.phase = laufphase(room - dist, true);
      } else
        f.x += dist;
      f.crouch = pulse(1.55, 3.34, .4) * (.88 + .12 * sin(14 * u));
      f.hop = 21 * jump(3.35, .78);
      f.paw = pulse(3.58, 4.37, .3);
      d.crouch = .6 * pulse(4, 4.8, .25);
      d.ears = pulse(4.1, 5.45, .25);
      break;
    }
    case Stretch:
      f.stretch = pulse(.2, 2.85, .82);
      d.stretch = pulse(2, 5.76, 1.2);
      f.soft = f.stretch;
      d.soft = d.stretch;
      break;
    case Rally:
      f.hop = 12 * jump(.55, .5);
      d.ears = pulse(.55, 1.65, .25);
      f.x -= 8 * pulse(.65, 5.45, .65);
      d.crouch = .65 * pulse(1, 4.55, .55);
      f.crouch = .65 * pulse(1.25, 4.65, .55);
      d.gaze = pulse(.5, 4.5, .4);
      f.gaze = -d.gaze;
      d.soft = f.soft = pulse(4.5, 5.8, .43);
      break;
    case Yawn:
      d.yawn = pulse(.33, 3, 1.12);
      f.yawn = pulse(2.55, 5.4, 1);
      f.tilt = pulse(.4, 2.4, .65);
      break;
    case Nap:
      d.nap = pulse(0, 18.86, 1.55);
      f.nap = pulse(.8, 18.55, 1.1);
      break;
    case Scratch:
      d.sit = pulse(0, 6, .65);
      d.scratch = pulse(.8, 5, .3);
      f.tilt = pulse(.4, 2, .4);
      f.ears = pulse(3, 3.8, .26);
      break;
    case Face:
      f.sit = pulse(0, 7, .6);
      f.washFace = pulse(.8, 6, .4);
      d.yawn = pulse(2, 5, 1.3);
      break;
    case Curl:
      d.curl = pulse(.2, 47.8, .65);
      f.curl = pulse(2.2, 46, .65);
      break;
    case Roll:
      f.roll = pulse(.5, 5, .52);
      d.tilt = pulse(1, 4, .65);
      d.ears = pulse(3.2, 3.9, .32);
      break;
    case Arch:
      d.arch = pulse(.5, 3.8, .85);
      f.hop = 14 * jump(1, .62);
      f.crouch = pulse(1.7, 4.7, .45);
      break;
    case Sniff:
      d.sniff = pulse(2.8, 6.6, .86);
      f.sniff = pulse(.1, 2.7, .6);
      f.tilt = pulse(3.1, 5.3, .65);
      break;
    case Sit:
      d.sit = pulse(.1, 35.9, .85);
      f.sit = pulse(1.5, 35, .75);
      f.gaze = sin(age * .52);
      d.soft = pulse(8, 21, 1);
      break;
    case Cuddle:
      d.curl = pulse(0, 29.8, .65);
      f.x -= 26 * pulse(.85, 29, 1.1);
      f.curl = pulse(2, 27.75, .65);
      break;
    case Guard:
      d.nap = pulse(.1, 27.8, 1.3);
      f.sit = pulse(.6, 27, .7);
      f.gaze = sin(age * .8);
      f.tilt = .35 * f.gaze;
      break;
    case Wander: {
      d.curl = pulse(0, 12.95, .65);
      double v = pulse(.7, 12.45, 4.6),
             x = std::min(span - base - 163, 310.) * v;
      fy += floorOnly ? 0
                      : v * (top > bottom * .5 ? -1 : 1) *
                            std::min(250., bottom * .46);
      if (v > 0 && v < 1) {
        step(f, x, u < 6 ? 1 : -1);
        double length = hypot(std::min(span - base - 163, 310.),
                              floorOnly ? 0. : std::min(250., bottom * .46));
        f.phase = laufphase(length * (u < 6 ? v : 1 - v), true);
      } else {
        f.x += x;
        f.sniff = pulse(5.35, 7.8, .5);
      }
      break;
    }
    case Bound:
      f.hop = 21 * jump(.6, .65) + 15 * jump(1.36, .55) + 12 * jump(2, .5);
      d.hop = 10 * jump(3, .6);
      f.tilt = pulse(3, 4.8, .45);
      break;
    case Yarn:
      d.paw = pulse(.45, 1.25, .25) + pulse(4.35, 5.25, .28);
      f.paw = pulse(2.35, 3.25, .3) + pulse(6.3, 7.25, .3);
      d.gaze = f.gaze = .7;
      break;
    case Butterfly:
      d.sit = pulse(.1, 6.85, .7);
      f.hop = 18 * jump(3.12, .8);
      f.paw = pulse(3.2, 4.2, .25);
      f.tilt = -.8 * sin(u * 1.6);
      d.gaze = sin(u * 1.6);
      break;
    case Leaf:
      f.tilt = sin(3 * u) * pulse(.3, 5, .65);
      f.sniff = pulse(5.1, 6.9, .45);
      d.paw = pulse(3.8, 4.64, .35);
      break;
    case Knead:
      d.soft = pulse(.6, 6.5, .7);
      d.paw = .35 * (1 + sin(7 * u)) * pulse(.45, 6.4, .6);
      d.crouch = .38 * pulse(.2, 6.7, .45);
      f.nap = pulse(.5, 6.8, 1);
      break;
    case Boop:
      f.x -= 10 * pulse(.3, 4, .95);
      d.tilt = .5 * pulse(.8, 4, .6);
      f.tilt = -.55 * pulse(.5, 4, .7);
      d.soft = f.soft = pulse(1.45, 3.5, .57);
      break;
    case Flee:
    case High:
    case Low:
    case Diagonal:
    case Chase:
    case Walk: {
      bool flee = scene == Flee;
      const double seconds = duration();
      const bool right = goal.x() > base;
      auto move = [&](Pose &a, double &y, bool black) {
        QPointF src = flee ? (black ? fromF : fromD) : QPointF(a.x, y);
        double delay = flee ? (black == (direction > 0) ? .11 : .35)
                            : (black == right ? .08 : .38);
        double z = std::clamp((u - delay) / (seconds - delay - .18), 0., 1.);
        double v = flee ? 1 - pow(1 - z, 2) : z - .08 * sin(2 * M_PI * z);
        QPointF diff = goal + QPointF(black ? 94 : 0, 0) - src;
        a.x = src.x() + diff.x() * v;
        y = src.y() + diff.y() * v;
        if (z > 0 && z < 1) {
          a.dir = diff.x() < 0 ? -1 : 1;
          a.walks = true;
          a.phase = laufphase(hypot(diff.x(), diff.y()) * v, black);
        }
      };
      move(d, dy, false);
      move(f, fy, true);
      if (flee) {
        d.ears = pulse(0, 1, .23);
        f.hop = 16 * jump(.12, .48);
      } else {
        if (seconds >= 2.55)
          f.hop = 9 * jump(1.8, .55);
        if (seconds >= 3.15)
          f.hop += 8 * jump(2.45, .51);
      }
      break;
    }
    default:
      break;
    }
    if (time < lookUntil && scene != Flee) {
      for (Pose *a : {&drops, &fussel})
        if (!a->walks)
          a->gaze = std::clamp((mouse.x() - a->x) * a->dir / 80., -1., 1.);
    }
  }
  int delay() const {
    if (route() || drops.walks || fussel.walks)
      return 33;
    if (restDuration && age > 3 && age < duration() - 3)
      return scene == Sit || scene == Guard ? 80 : 125;
    return scene == Scratch ? 50 : 60;
  }
};
