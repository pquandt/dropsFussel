# Drops und Fussel

Zwei animierte Kater für KDE Plasma unter Wayland. Drops und Fussel laufen über den Bildschirm, spielen und schlafen. Die App wählt den breitesten Monitor und läuft lokal ohne Ton oder Autostart.

![Drops und Fussel](docs/Vorschau.png)

## Bauen und starten

Du brauchst einen C++20-fähigen g++, pkg-config und die Entwicklungspakete für Qt 6 (Widgets, D-Bus und moc), LayerShellQt für Qt 6 und LZ4.

Führe im Projektordner diese Befehle aus.

```sh
sh build.sh
./katzen
```

Der Build erzeugt das Programm, das Pfotensymbol, eine Vorschau und rund 116 MiB komprimierte Posen in `posen.bin`. Lass diese Datei neben dem Programm liegen. Ohne sie zeichnet die App die Posen live und benötigt mehr CPU-Leistung.

## Bedienung

Ein Linksklick auf die orange Pfote im Systemabschnitt blendet beide aus und hält den Timer an. Ein weiterer Klick holt sie zurück. Rechtsklick öffnet das Menü mit „Beenden“. Plasma kann das Symbol unter dem Aufklapppfeil sammeln.

## Pfotenmenü

- Unter „Szene abspielen“ lassen sich alle 30 Szenen in drei Gruppen ausprobieren. Hier findest du die [Übersicht aller Szenen](docs/Szenen.png).
- „Größe“ reicht von 100 bis 240 Prozent. Vorgabe sind 165 Prozent.
- „Nur am unteren Rand“ beschränkt die Ausflüge. Bei Vollbild erfolgt keine automatische Pause.
- „Mit der Maus verscheuchen“ lässt die Kater bei Annäherung ausweichen. Nach dem Loslaufen sind vier Sekunden lang keine weiteren Schreckreaktionen möglich. Klicks gehen durch die Katzen hindurch.
- Der Energiesparmodus reduziert die Bildrate für die aktuelle Sitzung. Größe, Mausreaktion und Randmodus bleiben nach dem Neustart erhalten.

Solange Mausreaktion und Anzeige aktiv sind, meldet ein temporäres KWin-Skript Zeigerkoordinaten über den lokalen Sitzungsbus an die App. Es zeichnet keine Wege oder Klicks auf. Ausblenden, Ausschalten der Mausreaktion und reguläres Beenden entladen das Skript. Nach einem Absturz kann es mit folgendem Befehl entfernt werden.

```sh
qdbus6 org.kde.KWin /Scripting org.kde.kwin.Scripting.unloadScript de.patrick.Katzen
```

## Tests

Nach dem Build kannst du die Laufbewegungen prüfen und die Szenenübersicht ohne laufenden Desktop erzeugen.

```sh
g++ -std=c++20 -fPIC -O2 gangtest.cpp -o .gangtest $(pkg-config --cflags --libs Qt6Widgets) -llz4
./.gangtest
QT_QPA_PLATFORM=offscreen ./katzen --frames
```

Der Gangtest schreibt `gangprobe.png`. Der Szenentest simuliert vier Bildschirmbreiten und erstellt `Szenen.png`.

Für einen kurzen Test unter Wayland beende die laufende Instanz und starte `./katzen --test`. Der Test endet nach 6,5 Sekunden.

## Quellcode

- katzen.cpp steuert Wayland-Fenster, Menü, Timer und Vorschau.
- zeichnung.h zeichnet die Kater und definiert die Körperbewegungen.
- regie.h kombiniert die Bewegungen und regelt Reihenfolge, Dauer und Laufwege.
- buehne.h zeichnet die Szene mit Spielzeug und Insekten.
- maus.h verbindet die App mit KWin.
- gang.h berechnet die Schritte und Pfotenpositionen.
- cache.h erzeugt und lädt die komprimierten Posen.
