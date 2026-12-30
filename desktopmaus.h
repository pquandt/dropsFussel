#pragma once
#include <QCursor>
#include <QTimer>
#include <functional>

class MouseBridge {
  QTimer poll;
  QPoint last;

public:
  bool received = false;
  std::function<void(QPointF)> handle;
  MouseBridge() {
    QObject::connect(&poll, &QTimer::timeout, [&] {
      const auto pos = QCursor::pos();
      if (pos != last && handle) {
        last = pos;
        handle(pos);
      }
    });
  }
  bool enable(bool on) {
    if (on) {
      last = QCursor::pos();
      received = true;
      poll.start(45);
    } else
      poll.stop();
    return true;
  }
};
