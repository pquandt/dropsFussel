#include "cache.h"
#include <QCoreApplication>
int main(int argc, char **argv) {
  QCoreApplication app(argc, argv);
  SpriteCache c;
  if (!c.open())
    return 2;
  Show s;
  QImage img(750, 780, QImage::Format_RGB32);
  img.fill(QColor("#c6d9cd"));
  QPainter p(&img);
  for (bool f : {false, true})
    for (int dir : {-1, 1}) {
      for (int k = 0; k <= 100; k++) {
        double x = k * schritt(f) / 100;
        auto point = pfote(laufphase(x, f) - (f ? 1.2 : 0.), f);
        if (std::abs(dir * (x + point.vor) - dir * schritt(f) * .5) > 1e-6 ||
            point.hoch > 1e-6)
          return 3;
      }
    }
  for (auto j : {Walk, Stalk, Wander, Diagonal, High, Low, Chase, Flee}) {
    for (int dir : {-1, 1}) {
      s.reset(1552, 873);
      s.base = dir > 0 ? 300 : 1150;
      s.sample();
      if (j == Flee)
        s.pointer({s.drops.x, s.dy + 66});
      else
        s.start(j);
      for (int k = 1; k < s.duration() * 100; k++) {
        auto d = s.drops, f = s.fussel;
        s.age = k * .01;
        s.sample();
        for (auto pair : {std::pair{d, s.drops}, std::pair{f, s.fussel}}) {
          auto [a, b] = pair;
          if (a.walks && b.walks &&
              ((b.x - a.x) * b.dir < -.00001 || b.phase < a.phase - .00001))
            return 4;
        }
      }
    }
  }
  s = Show{};
  s.reset(1552, 873);
  s.start(Walk);
  for (int i = 0; i < 6; i++) {
    s.age = 1. + i * .1;
    s.sample();
    p.save();
    p.translate(0, i * 130);
    p.scale(1.65, 1.65);
    p.translate(0, -24);
    s.dy = s.fy = 0;
    s.drops.x -= 640;
    s.fussel.x -= 575;
    if (!c.draw(p, s, 1) || !c.draw(p, s, 2))
      return 5;
    p.restore();
  }
  p.end();
  return !img.save("gangprobe.png");
}
