#include <csignal>
static volatile std::sig_atomic_t stopping = 0;
#include <LayerShellQt/Window>
#include <QRasterWindow>
#include <QtWidgets>
#include <cmath>

#include "buehne.h"
#include "cache.h"
#include "maus.h"
class CatWindow : public QRasterWindow {
public:
  SpriteCache cache;
  bool cached = cache.open();
  Show *state = nullptr;
  int part = 0;
  double zoom = 1;
  QPoint pos;
  void render(Show &s, int which, double k) {
    state = &s;
    part = which;
    zoom = k;
    double x = which == 1 ? s.drops.x : s.fussel.x;
    double y = which == 1 ? s.dy : s.fy;
    QPoint origin(qRound((x - (which == 1 ? 66 : 92)) * k), qRound(y * k));
    if (pos != origin) {
      pos = origin;
      LayerShellQt::Window::get(this)->setMargins({pos.x(), pos.y(), 0, 0});
    }
    update();
  }
  void paintEvent(QPaintEvent *e) override {
    QPainter p(this);
    p.setCompositionMode(QPainter::CompositionMode_Source);
    p.fillRect(e->rect(), Qt::transparent);
    p.setCompositionMode(QPainter::CompositionMode_SourceOver);
    p.setRenderHint(QPainter::Antialiasing);
    p.translate(-pos);
    p.scale(zoom, zoom);
    if (cached && cache.draw(p, *state, part)) {
      if (part == 2)
        paintDuo(p, *state, 3);
    } else
      paintDuo(p, *state, part);
  }
};
class Duo : public CatWindow {
public:
  Show showtime;
  CatWindow second;
  QTimer tick;
  QElapsedTimer clock;
  bool eco = false;
  void advance() {
    if (stopping) {
      QCoreApplication::quit();
      return;
    }

    showtime.advance(std::min(.6, clock.restart() / 1000.));
    int interval = showtime.delay();
    if (eco)
      interval = std::max(interval, 145);
    if (tick.interval() != interval)
      tick.setInterval(interval);
    redraw();
  }
  double scale = 1.65;
  double sizeFactor() const {
    return std::max(.01, std::min({screen()->size().width() / 500.,
                                   screen()->size().height() / 240., scale}));
  }
  void redraw() {
    render(showtime, 1, sizeFactor());
    second.render(showtime, 2, sizeFactor());
  }
};
int frames() {
  Show s;
  for (int width : {500, 1280, 1920, 3840}) {
    s.reset(width, width * .56);
    for (int i = 0; i < 30000; i++) {
      s.advance(.05);
      if (i % 1243 == 0 && !s.pointer({s.drops.x, s.dy + 66}))
        return 7;
      if (s.drops.x < 63 || s.fussel.x > width - 63 || s.drops.x > width - 63 ||
          s.fussel.x < 63 || std::min(s.dy, s.fy) < 0 ||
          std::max(s.dy, s.fy) > s.bottom + .01) {
        qWarning() << width << s.scene << s.drops.x << s.fussel.x << s.dy
                   << s.fy;
        return 4;
      }
    }
  }
  QImage sheet(1350, 1440, QImage::Format_RGB32);
  sheet.fill(QColor("#c6d9cd"));
  QPainter p(&sheet);
  p.setRenderHint(QPainter::Antialiasing);
  for (int j = 0; j < Count; j++) {
    s.reset(900);
    s.start(Scene(j));
    for (int i = 0; i < scenes[j].seconds * 15; i++) {
      s.age = i / 15.;
      s.time = s.age;
      s.sample();
      if (i == int(std::min(3.5, scenes[j].seconds * .47) * 15)) {
        double k = std::min({1.35, 410. / (s.fussel.x - s.drops.x + 145),
                             114. / (std::abs(s.fy - s.dy) + 100)});
        p.save();
        p.translate(j % 3 * 450 + 225, j / 3 * 144 + 57);
        p.scale(k, k);
        p.translate(-(s.drops.x + s.fussel.x) / 2, -(s.dy + s.fy) / 2 - 50);
        paintDuo(p, s);
        p.restore();
        p.drawText(QRect(j % 3 * 450, j / 3 * 144 + 114, 450, 26),
                   Qt::AlignCenter, QString::fromUtf8(scenes[j].name));
      }
    }
  }
  p.end();
  return !sheet.save("Szenen.png");
}
int main(int argc, char **argv) {
  QApplication app(argc, argv);
  app.setApplicationName("Drops und Fussel");
  app.setQuitOnLastWindowClosed(false);
  if (app.arguments().contains("--frames"))
    return frames();
  QPixmap icon(64, 64);
  icon.fill(Qt::transparent);
  {
    QPainter p(&icon);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(QColor("#302537"), 3));
    p.setBrush(QColor("#ffbc87"));
    p.drawEllipse(13, 27, 38, 31);
    for (auto q :
         {QPoint(9, 24), QPoint(24, 12), QPoint(41, 12), QPoint(55, 24)})
      p.drawEllipse(q, 7, 9);
  }
  if (app.arguments().contains("--preview")) {
    icon.save("pfote.png");
    if (!SpriteCache().build())
      return 6;
    QImage img(900, 380, QImage::Format_ARGB32);
    img.fill(QColor("#c6d9cd"));
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing);
    p.translate(45, 0);
    p.scale(3.6, 3.6);
    cat(p, {68, 0, 0, 0, 0, 1}, false, 1);
    cat(p, {153, 0, 0, 1, 0, -1}, true, 1);
    p.end();
    return !img.save("Vorschau.png");
  }
  if (app.platformName() != "wayland")
    return 2;
  QLockFile lock(
      QStandardPaths::writableLocation(QStandardPaths::RuntimeLocation) +
      "/drops-fussel.lock");
  if (!lock.tryLock())
    return 0;
  Duo w;
  MouseBridge bridge;
  QSettings prefs("Patrick", "DropsUndFussel");
  w.scale = prefs.value("scale", 1.65).toDouble();
  w.showtime.floorOnly = prefs.value("floor", false).toBool();
  QScreen *target = w.screen();
  for (auto sc : app.screens())
    if (sc->size().width() > target->size().width())
      target = sc;
  for (CatWindow *c : {static_cast<CatWindow *>(&w), &w.second}) {
    c->setScreen(target);
    QSurfaceFormat fmt;
    fmt.setAlphaBufferSize(8);
    c->setFormat(fmt);
    c->setFlags(Qt::FramelessWindowHint | Qt::WindowTransparentForInput |
                Qt::WindowDoesNotAcceptFocus);
    using L = LayerShellQt::Window;
    auto layer = L::get(c);
    layer->setScreen(target);
    layer->setScope("drops-fussel");
    layer->setAnchors(L::Anchors(L::AnchorTop) | L::AnchorLeft);
    layer->setLayer(L::LayerTop);
    layer->setExclusiveZone(-1);
    layer->setKeyboardInteractivity(L::KeyboardInteractivityNone);
  }
  auto reset = [&] {
    double k = w.sizeFactor();
    w.resize(qCeil(134 * k), qCeil(102 * k));
    w.second.resize(qCeil(160 * k), qCeil(102 * k));
    w.showtime.reset(w.screen()->size().width() / k,
                     w.screen()->size().height() / k);
    w.redraw();
  };
  reset();
  QObject::connect(target, &QScreen::geometryChanged, &w, reset);
  QObject::connect(&w.tick, &QTimer::timeout, &w, &Duo::advance);
  bridge.handle = [&](QPointF global) {
    if (!w.isVisible())
      return;

    if (w.showtime.pointer((global - w.screen()->geometry().topLeft()) /
                           w.sizeFactor())) {
      w.redraw();
      w.clock.start();
      w.tick.start(50);
    }
  };
  QSystemTrayIcon tray{QIcon(icon)};
  QMenu menu;
  auto hide = menu.addAction("Ausblenden");
  auto mouse = menu.addAction("Mit der Maus verscheuchen");
  mouse->setCheckable(true);
  mouse->setChecked(prefs.value("mouse", true).toBool());
  auto syncMouse = [&] {
    bool use = w.isVisible() && mouse->isChecked();
    bool ok = bridge.enable(use);
    if (use)
      QTimer::singleShot(1500, &app, [&, ok] {
        if (w.isVisible() && mouse->isChecked() && (!ok || !bridge.received)) {
          mouse->setChecked(false);
          bridge.enable(false);
          tray.showMessage("Drops und Fussel",
                           "KWin hat keine Zeigerposition gemeldet. Die "
                           "Mausreaktion ist aus.");
        }
      });
  };
  QObject::connect(mouse, &QAction::triggered, [&](bool on) {
    prefs.setValue("mouse", on);
    std::signal(SIGTERM, w.isVisible() ? +[](int) { stopping = 1; } : SIG_DFL);
    syncMouse();
  });
  auto toggle = [&] {
    if (w.isVisible()) {
      w.tick.stop();
      w.second.hide();
      w.hide();
      hide->setText("Einblenden");
    } else {
      w.show();
      w.second.show();
      w.clock.start();
      w.tick.start(50);
      hide->setText("Ausblenden");
    }
    std::signal(SIGTERM, w.isVisible() ? +[](int) { stopping = 1; } : SIG_DFL);
    syncMouse();
  };
  QObject::connect(hide, &QAction::triggered, toggle);
  auto sizes = menu.addMenu("Größe");
  auto group = new QActionGroup(sizes);
  for (int percent : {100, 135, 165, 200, 240}) {
    auto action = sizes->addAction(QString::number(percent) + " %");
    group->addAction(action);
    action->setCheckable(true);
    action->setChecked(qRound(w.scale * 100) == percent);
    QObject::connect(action, &QAction::triggered, [&, percent] {
      w.scale = percent / 100.;
      prefs.setValue("scale", w.scale);
      reset();
    });
  }
  auto floor = menu.addAction("Nur am unteren Rand");
  floor->setCheckable(true);
  floor->setChecked(w.showtime.floorOnly);
  QObject::connect(floor, &QAction::triggered, [&](bool on) {
    w.showtime.floorOnly = on;
    prefs.setValue("floor", on);
    reset();
  });
  auto list = menu.addMenu("Szene abspielen");
  QMenu *scenesMenu = nullptr;
  for (int j = 0; j < Count; j++) {
    if (j % 10 == 0)
      scenesMenu = list->addMenu(j == 0    ? "Das vertraute Duo"
                                 : j == 10 ? "Katzenalltag"
                                           : "Ausflüge und Spiele");
    scenesMenu->addAction(QString::fromUtf8(scenes[j].name), [&, j] {
      if (!w.isVisible())
        toggle();
      w.showtime.start(Scene(j));
      w.showtime.sample();
      w.redraw();
      w.clock.start();
      w.tick.start(60);
    });
  }
  auto low = menu.addAction("Energiesparmodus");
  low->setCheckable(true);
  QObject::connect(low, &QAction::toggled, [&](bool on) { w.eco = on; });
  menu.addSeparator();
  QObject::connect(&tray, &QSystemTrayIcon::activated, [&](auto reason) {
    if (reason == QSystemTrayIcon::Trigger)
      toggle();
  });
  menu.addAction("Beenden", &app, &QApplication::quit);
  tray.setContextMenu(&menu);
  tray.setToolTip("Drops und Fussel");
  tray.show();
  if (!QSystemTrayIcon::isSystemTrayAvailable())
    return 3;
  toggle();
  if (app.arguments().contains("--test")) {
    bool static escaped = false;
    QTimer::singleShot(800, &app, [&] {
      auto &s = w.showtime;
      bridge.handle(w.screen()->geometry().topLeft() +
                    QPointF(s.drops.x, s.dy + 66) * w.sizeFactor());
      escaped = s.scene == Flee;
    });
    QTimer::singleShot(2500, &app, toggle);
    QTimer::singleShot(3000, &app, toggle);
    QTimer::singleShot(6500, &app, [&] {
      qInfo() << w.isExposed() << w.size() << w.showtime.time;
      fprintf(stderr, "KDE %dx%d visible=%d mouse=%d flee=%d\n", w.width(),
              w.height(), w.isExposed(), bridge.received, escaped);
      app.exit(!w.isExposed() || !w.second.isExposed() || !bridge.received ||
               !escaped);
    });
  }
  return app.exec();
}
