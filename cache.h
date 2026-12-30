#pragma once
#include <QCoreApplication>
#include <QFile>
#include <QSaveFile>
#include "regie.h"
#include <lz4.h>

// Two independent, right-facing drawings per frame. Position, facing and
// walking distance remain live so the same drawings work on every screen.
class SpriteCache {
  static constexpr int W = 224, H = 165, bytes = W * 2 * H * 4;
  QImage sheet{2 * W, H, QImage::Format_ARGB32_Premultiplied};
  QByteArray compressed =
      QByteArray(LZ4_compressBound(bytes), Qt::Uninitialized);
#ifdef Q_OS_MACOS
  QFile file{QCoreApplication::applicationDirPath() + "/../Resources/posen.bin"};
#else
  QFile file{QCoreApplication::applicationDirPath() + "/posen.bin"};
#endif
  QList<qint64> offsets;
  static int rate(int i) {
    if (i == Nap || i == Curl || i == Sit || i == Cuddle || i == Guard)
      return 6;
    return i == Scratch || i == Chase ? 20 : 16;
  }
  // Hinter den Szenen liegt ein vollständiger Schrittzyklus für beliebige
  // Laufwege.
  static constexpr int cycle = 64;
  static int count(int i) {
    return i == Count ? cycle : int(scenes[i].seconds * rate(i));
  }

public:
  bool build() {
    QSaveFile out(file.fileName());
    if (!out.open(QIODevice::WriteOnly))
      return false;
    Show s;
    for (int j = 0; j <= Count; j++) {
      s.reset(1552, 873);
      if (j < Count)
        s.start(Scene(j));
      for (int k = 0; k < count(j); k++) {
        s.age = double(k) / rate(j);
        s.time = s.age + 2 * j + .3;
        if (j == Count) {
          s.drops = Pose{0};
          s.fussel = Pose{0};
          s.drops.walks = s.fussel.walks = true;
          s.drops.phase = s.fussel.phase = k * 2 * M_PI / cycle;
          s.time = .5;
        } else
          s.sample();
        sheet.fill(Qt::transparent);
        QPainter p(&sheet);
        p.setRenderHint(QPainter::Antialiasing);
        p.scale(1.65, 1.65);
        s.drops.x = W / 3.3;
        s.fussel.x = 3 * W / 3.3;
        s.drops.dir = s.fussel.dir = 1;
        cat(p, s.drops, false, s.time);
        cat(p, s.fussel, true, s.time);
        p.end();
        qint32 n = LZ4_compress_default(
            reinterpret_cast<const char *>(sheet.constBits()),
            compressed.data(), bytes, compressed.size());
        if (n <= 0 || out.write(reinterpret_cast<char *>(&n), 4) != 4 ||
            out.write(compressed.constData(), n) != n)
          return false;
      }
    }
    return out.commit();
  }
  bool open() {
    if (!file.open(QIODevice::ReadOnly))
      return false;
    for (int j = 0; j <= Count; j++)
      for (int k = 0; k < count(j); k++) {
        qint32 n = 0;
        if (file.read(reinterpret_cast<char *>(&n), 4) != 4 || n <= 0 ||
            n > compressed.size())
          return false;
        offsets.append(file.pos());
        if (!file.seek(file.pos() + n))
          return false;
      }
    offsets.append(file.pos() + 4);
    return file.pos() == file.size();
  }
  bool draw(QPainter &p, const Show &s, int part) {
    // Lange Ruhephasen brauchen eine fortlaufende Uhr für Atmung und Blick.
    if (s.restDuration || s.scene == Flee || offsets.isEmpty() ||
        s.time < s.lookUntil)
      return false;
    int i = std::min(count(s.scene) - 1, int(s.poseAge() * rate(s.scene)));
    for (int j = 0; j < s.scene; j++)
      i += count(j);
    const Pose &pose = part == 1 ? s.drops : s.fussel;
    if (pose.walks) {
      if (pose.hop > 0 || pose.paw > 0 || pose.crouch > 0)
        return false;
      i = offsets.size() - 1 - cycle +
          qRound(pose.phase * cycle / (2 * M_PI)) % cycle;
    } else if (s.route())
      return false;
    int n = offsets[i + 1] - offsets[i] - 4;
    if (!file.seek(offsets[i]) || file.read(compressed.data(), n) != n ||
        LZ4_decompress_safe(compressed.constData(),
                            reinterpret_cast<char *>(sheet.bits()), n,
                            bytes) != bytes)
      return false;
    auto put = [&](const Pose &a, int src) {
      p.save();
      p.translate(a.x, part == 1 ? s.dy : s.fy);
      p.scale(1 / 1.65, 1 / 1.65);
      p.setRenderHint(QPainter::SmoothPixmapTransform);
      p.scale(a.dir, 1);
      p.drawImage(QRect(-W / 2, 0, W, H), sheet, QRect(src, 0, W, H));
      p.restore();
    };
    if (part == 1)
      put(s.drops, 0);
    else
      put(s.fussel, W);
    return true;
  }
};
