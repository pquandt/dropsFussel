#pragma once
#include <QTemporaryFile>
#include <QtDBus>
class MouseBridge : public QObject {
  Q_OBJECT
  Q_CLASSINFO("D-Bus Interface", "de.patrick.Katzen")
  const QString name = "de.patrick.Katzen";
  QDBusConnection bus = QDBusConnection::sessionBus();
  bool loaded = false;
  QTemporaryFile js;
  QDBusMessage invoke(QString method, QVariantList args) {
    auto m = QDBusMessage::createMethodCall("org.kde.KWin", "/Scripting",
                                            "org.kde.kwin.Scripting", method);
    m.setArguments(args);
    return bus.call(m, QDBus::Block, 1500);
  }

public:
  bool ready = false, received = false;
  std::function<void(QPointF)> handle;
  MouseBridge() {
    ready =
        bus.registerService(name) &&
        bus.registerObject("/Katzen", this, QDBusConnection::ExportAllSlots);
    if (!ready || !js.open()) {
      ready = false;
      return;
    }
    js.write(R"JS(
let last=0;
function sendPosition(){
    const now=Date.now();
    if(now-last<42)return;
    last=now;
    const pos=workspace.cursorPos;
    callDBus("de.patrick.Katzen","/Katzen","de.patrick.Katzen","position",Math.round(pos.x),Math.round(pos.y));
}
workspace.cursorPosChanged.connect(sendPosition);
sendPosition();
)JS");
    js.flush();
  }
  bool enable(bool on) {
    if (!ready)
      return false;
    if (!on) {
      if (loaded)
        invoke("unloadScript", {name});
      loaded = false;
      return true;
    }
    if (loaded)
      return true;
    received = false;
    invoke("unloadScript", {name});
    QDBusReply<int> id = invoke("loadScript", {js.fileName(), name});
    if (!id.isValid() || id.value() < 0)
      return false;
    loaded = true;
    auto m = QDBusMessage::createMethodCall(
        "org.kde.KWin", "/Scripting/Script" + QString::number(id.value()),
        "org.kde.kwin.Script", "run");
    return bus.call(m, QDBus::Block, 1800).type() != QDBusMessage::ErrorMessage;
  }
  ~MouseBridge() { enable(false); }
public slots:
  void position(int x, int y) {
    if (loaded && received && handle)
      handle({double(x), double(y)});
    received = true;
  }
};
