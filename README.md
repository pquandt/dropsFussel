# Drops und Fussel

Drops und Fussel sind zwei animierte Kater für deinen Desktop. Sie jagen ein Wollknäuel, beobachten einen Schmetterling oder schlafen nebeneinander ein. Wenn du mehrere Bildschirme nutzt, ziehen sie gemeinsam von einem zum nächsten.

![Drops und Fussel nebeneinander auf grünem Hintergrund](docs/Vorschau.png)

[Alle 30 Szenen ansehen](docs/Szenen.png) · [Selbst bauen und testen](docs/Build.md)

## Loslegen

| System | Aus dem Quellcode bauen | Pfotenmenü öffnen |
| --- | --- | --- |
| macOS auf Apple Silicon | [Anleitung für macOS](docs/Build.md#macos) | Orange Pfote in der Menüleiste anklicken |
| Windows 10 oder 11, x64 | [Anleitung für Windows](docs/Build.md#windows) | Rechtsklick auf die Pfote im Infobereich |
| Linux mit KDE Plasma unter Wayland | [Anleitung für Linux](docs/Build.md#linux) | Rechtsklick auf die Pfote im Systemabschnitt |

GitHubs **Code → Download ZIP** enthält den Quellcode. Wenn du bereits ein fertiges App-Paket hast, kannst du direkt starten.

- **macOS** – Entpacke das ZIP, ziehe `Drops und Fussel.app` nach „Programme“ und öffne die App. Das Paket für Apple Silicon ab macOS 12 ist lokal signiert. Da es keine Apple-Notarisierung hat, kann macOS den Start blockieren.
- **Windows** – Entpacke das gesamte ZIP und starte `Windows/Katzen.exe`. Lass die DLLs, den Ordner `platforms` und `posen.bin` neben der EXE. Das Programm hat keine Herausgebersignatur.

## Mehrere Bildschirme

Das Duo startet auf dem breitesten Bildschirm. Nach den ersten zwei Szenen laufen beide über den Rand hinaus und auf dem nächsten Bildschirm von der Gegenseite wieder herein. Danach wechseln sie alle drei Szenen. Die Reihenfolge folgt der Monitorliste von Qt.

Mit **„Zum nächsten Bildschirm“** im Pfotenmenü kannst du den Wechsel jederzeit selbst starten. Während des Übergangs pausiert die Mausreaktion.

Neue Bildschirme kommen automatisch in die Runde. Ziehst du den gerade genutzten Monitor ab, starten die Kater auf dem Hauptbildschirm neu. Auf einem einzelnen Bildschirm bleiben sie dort. Gespiegelte Anzeigen zeigen dasselbe Bild.

## Bedienung

Klicks gehen durch die Kater hindurch. Über die orange Pfote kannst du beide ausblenden und die Animation pausieren. Unter Windows und KDE geht das auch per Linksklick. Bei Vollbild laufen die Animationen weiter.

| Im Pfotenmenü | Wirkung |
| --- | --- |
| Szene abspielen | Eine der 30 Szenen direkt starten |
| Größe | Zwischen 100 und 240 Prozent wählen, voreingestellt sind 165 Prozent |
| Nur am unteren Rand | Beide Kater am unteren Bildschirmrand halten |
| Mit der Maus verscheuchen | Bei Annäherung weichen die Kater aus. Danach haben sie vier Sekunden Ruhe. |
| Energiesparmodus | Die Bildrate für die aktuelle Sitzung reduzieren |
| Beenden | Die App schließen |

Größe, Mausreaktion und Randmodus bleiben nach dem Neustart erhalten.

## Maus und Datenschutz

Die App läuft lokal, ohne Ton oder Autostart. Sie speichert weder Mauswege noch Klicks. Die Zeigerposition wird nur abgefragt, wenn die Kater sichtbar sind und die Mausreaktion eingeschaltet ist. Windows und macOS nutzen dafür Qt, KDE ein temporäres KWin-Skript und den lokalen Sitzungsbus.

<details>
<summary>KWin-Skript nach einem Absturz entfernen</summary>

Beim Ausblenden, Ausschalten der Mausreaktion oder regulären Beenden entlädt die App das Skript automatisch. Nach einem Absturz kannst du es selbst entfernen.

```sh
qdbus6 org.kde.KWin /Scripting org.kde.kwin.Scripting.unloadScript de.patrick.Katzen
```

</details>
