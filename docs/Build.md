# Drops und Fussel selbst bauen

[Zurück zur Projektübersicht](../README.md)

Alle Befehle beginnen im Projektordner. Du kannst den Quellcode über GitHub als ZIP entpacken oder das Repository klonen.

```sh
git clone https://github.com/pquandt/dropsFussel.git
cd dropsFussel
```

CMake ab 3.21, C++20, Qt 6 ab 6.4 mit Widgets und LZ4 werden benötigt. Gib bei Bedarf den Qt- und LZ4-Installationspfad über `CMAKE_PREFIX_PATH` an.

## macOS

Für Apple Silicon mit Xcode Command Line Tools und Homebrew im Projektordner ausführen.

```sh
brew install cmake qt@6 lz4
cmake -S . -B build/macos -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_PREFIX_PATH="$(brew --prefix qt@6);$(brew --prefix lz4)"
cmake --build build/macos
cd build/macos
mkdir -p katzen.app/Contents/Resources
"$(brew --prefix qt@6)/bin/macdeployqt" katzen.app
./katzen.app/Contents/MacOS/katzen --preview
codesign --force --deep --sign - katzen.app
open katzen.app
cd ../..
```

## Windows

Für Windows x64 in der x64 Developer PowerShell mit Visual Studio 2022, CMake und vcpkg ausführen. `VCPKG_ROOT` zeigt auf das vcpkg-Verzeichnis.

```powershell
vcpkg install qtbase:x64-windows lz4:x64-windows
cmake -S . -B build/win -A x64 "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build/win --config Release
$deploy = Get-ChildItem "$env:VCPKG_ROOT/installed/x64-windows/tools" -Recurse -Filter windeployqt.exe | Select-Object -First 1
& $deploy.FullName --release build/win/Release/katzen.exe
Start-Process build/win/Release/katzen.exe -ArgumentList '--preview' -Wait
./build/win/Release/katzen.exe
```

### Windows-Installer aus dem portablen Paket bauen

Das deutsche Setup verwendet NSIS 3. Es übernimmt die Dateien der portablen **LLVM-MinGW**-Version aus `build/Windows`. Entpacke dazu das Windows-ZIP unter `build/`, sodass `build/Windows/Katzen.exe` vorhanden ist. Die obige Visual-Studio-Version hat andere Laufzeitbibliotheken.

```sh
makensis -INPUTCHARSET UTF8 installer/setup.nsi
```

Unter Windows verwende `makensis.exe /INPUTCHARSET UTF8 installer\setup.nsi`. Das Ergebnis ist `build/Drops-und-Fussel-Setup-x64.exe`. Die gemeinsame Dateiliste für Installation und Deinstallation steht in [setup.nsi](../installer/setup.nsi). Prüfe bei einem Wechsel der Laufzeitbibliotheken auch die DLLs, Qt-Plug-ins und Lizenzdateien.

## Linux

Für KDE Plasma unter Wayland brauchst du einen C++20-fähigen g++, pkg-config und die Entwicklungspakete für Qt 6 (Widgets, D-Bus und moc), LayerShellQt für Qt 6 und LZ4.

Führe im Projektordner diese Befehle aus.

```sh
sh build.sh
./katzen
```

Alternativ kannst du unter Linux mit CMake bauen und testen.

```sh
cmake -S . -B build/native -DCMAKE_BUILD_TYPE=Release
cmake --build build/native
./build/native/katzen --preview
./build/native/katzen
```

## Posencache

`--preview` erzeugt das Pfotensymbol, eine Vorschau und rund 116 MiB komprimierte Posen. Das Linux-Skript ruft diesen Schritt automatisch auf. Unter Windows und Linux liegt `posen.bin` neben dem Programm, unter macOS in `Contents/Resources` im App-Paket. Ohne Cache zeichnet die App die Posen live und benötigt mehr CPU-Leistung.

## Tests

Nach einem CMake-Build prüft CTest die Szenen und simuliert den Wechsel zwischen drei unterschiedlich großen Bildschirmen mit und ohne Randmodus. Verwende den Befehl für dein System aus dem Projektordner.

| System | Befehl |
| --- | --- |
| macOS | `ctest --test-dir build/macos --output-on-failure` |
| Windows | `ctest --test-dir build/win -C Release --output-on-failure` |
| Linux | `ctest --test-dir build/native --output-on-failure` |

Unter Linux kannst du nach dem Build mit `build.sh` die Laufbewegungen prüfen und die Szenenübersicht ohne laufenden Desktop erzeugen.

```sh
g++ -std=c++20 -fPIC -O2 gangtest.cpp -o .gangtest $(pkg-config --cflags --libs Qt6Widgets) -llz4
./.gangtest
QT_QPA_PLATFORM=offscreen ./katzen --frames
```

Der Gangtest schreibt `gangprobe.png`. Der Szenentest simuliert vier Bildschirmbreiten und erstellt `Szenen.png`.

Für einen kurzen Test unter Wayland beende die laufende Instanz und starte `./katzen --test`. Der Test endet nach 6,5 Sekunden.

## Quellcode

- [katzen.cpp](../katzen.cpp) steuert Fenster, Menü, Timer und Vorschau.
- [zeichnung.h](../zeichnung.h) zeichnet die Kater und definiert die Körperbewegungen.
- [regie.h](../regie.h) kombiniert die Bewegungen und regelt Reihenfolge, Dauer und Laufwege.
- [buehne.h](../buehne.h) zeichnet die Szene mit Spielzeug und Insekten.
- [wechsel.h](../wechsel.h) koordiniert das Verlassen und Betreten der Bildschirme.
- [maus.h](../maus.h) verbindet die App mit KWin. [desktopmaus.h](../desktopmaus.h) liest unter Windows und macOS den Zeiger über Qt.
- [gang.h](../gang.h) berechnet die Schritte und Pfotenpositionen.
- [cache.h](../cache.h) erzeugt und lädt die komprimierten Posen.
