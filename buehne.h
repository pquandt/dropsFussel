#pragma once
#include "regie.h"
inline void paintDuo(QPainter &p, const Show &s, int part = 0) {
  if (part != 2 && part != 3) {
    p.save();
    p.translate(0, s.dy);
    cat(p, s.drops, false, s.time);
    p.restore();
  }
  if (part == 1)
    return;
  if (part != 1 && part != 3) {
    p.save();
    p.translate(0, s.fy);
    cat(p, s.fussel, true, s.time);
    p.restore();
  }
  const double t = s.age;
  p.save();
  p.translate(s.base + 47, s.top);
  p.setOpacity(std::min({1., t * 3, (s.duration() - t) * 3}));
  p.setPen(QPen(QColor("#473145"), 1.15));
  if (s.scene == Yarn) {
    double x = -12 * cos((t - .85) * M_PI / 2);
    p.translate(x, 88 - 3 * std::abs(sin((t - .85) * M_PI / 2)));
    p.rotate(x * 7);
    p.setBrush(QColor("#e27972"));
    p.drawEllipse(QPointF(), 8, 8);
    p.setPen(QPen(QColor("#ffce99"), 1.4));
    p.drawArc(-6, -7, 8, 14, -90 * 16, 180 * 16);
    p.drawLine(-6, -2, 4, 5);
    p.drawLine(-5, -5, 6, 2);
  } else if (s.scene == Butterfly) {
    p.translate(24 * sin(t * 1.6), 16 + 6 * sin(4 * t));
    p.rotate(22 * sin(4 * t));
    p.setBrush(QColor("#ffb75a"));
    for (int i : {-1, 1}) {
      p.save();
      p.scale(i * (.65 + .32 * sin(13 * t)), 1);
      p.drawEllipse(0, -6, 9, 7);
      p.drawEllipse(0, 0, 6, 5);
      p.restore();
    }
    p.drawLine(0, -3, 0, 4);
  } else if (s.scene == Watch) {
    p.translate(35 * sin(t * 2.7), 19 + 9 * sin(t * 4));
    p.setBrush(QColor("#e3f9ff"));
    p.drawEllipse(-4, -3, 4, 3);
    p.drawEllipse(0, -3, 4, 3);
    p.setBrush(QColor("#302437"));
    p.drawEllipse(-2, -1, 4, 4);
  } else if (s.scene == Leaf) {
    p.translate(sin(3 * t) * 18 * std::max(0., 1 - t / 5),
                std::min(91., 8 + 17 * t));
    p.rotate(50 * sin(3 * std::min(t, 5.)));
    p.setBrush(QColor("#d98243"));
    QPainterPath l({-7, 1});
    l.quadTo(0, -9, 8, 0);
    l.quadTo(0, 9, -7, 1);
    p.drawPath(l);
    p.drawLine(-9, 2, 4, 0);
  }
  p.restore();
}
