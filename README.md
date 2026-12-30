# Drops und Fussel

Drops und Fussel sind zwei animierte Kater für deinen Desktop. Sie jagen ein Wollknäuel, beobachten einen Schmetterling oder schlafen nebeneinander ein. Auf Wunsch ziehen sie gemeinsam von einem Bildschirm zum nächsten.

![Drops und Fussel nebeneinander auf grünem Hintergrund](docs/Vorschau.png)

[Alle 30 Szenen ansehen](docs/Szenen.png) · [Selbst bauen und testen](docs/Build.md)

## Download und Installation

Lade die Datei für dein System herunter. Alle Versionen und Hinweise dazu stehen unter [Releases](https://github.com/pquandt/dropsFussel/releases).

| System | Download |
| --- | --- |
| Mac mit Apple Silicon (M1 oder neuer) | [Drops-und-Fussel-macOS-arm64.zip](https://github.com/pquandt/dropsFussel/releases/latest/download/Drops-und-Fussel-macOS-arm64.zip) |
| Windows 10 oder 11 (x64) | [Drops-und-Fussel-Setup-x64.exe](https://github.com/pquandt/dropsFussel/releases/latest/download/Drops-und-Fussel-Setup-x64.exe) |

### macOS

1. Entpacke das ZIP per Doppelklick.
2. Ziehe **Drops und Fussel.app** nach **Programme**. Bei einem Update beende zuerst die laufende App über die orange Pfote und ersetze die alte Version.
3. Öffne die App aus **Programme**. Die orange Pfote oben in der Menüleiste öffnet das Menü.

Die App ist lokal signiert und hat keine Apple-Notarisierung. Falls macOS den ersten Start blockiert, öffne **Systemeinstellungen → Datenschutz & Sicherheit** und klicke auf **Dennoch öffnen**.

### Windows

1. Öffne `Drops-und-Fussel-Setup-x64.exe` mit einem Doppelklick.
2. Klicke auf **Installieren**. Du brauchst keine Administratorrechte.
3. Lass **Drops und Fussel jetzt starten** angehakt und klicke auf **Fertigstellen**.

Später kannst du die App über das Startmenü öffnen. Die orange Pfote findest du unten rechts in der Taskleiste, eventuell hinter dem kleinen Pfeil. Zum Beenden klickst du mit der rechten Maustaste auf die Pfote und wählst **Beenden**.

Für ein Update beendest du die App und öffnest das neue Setup. Zum Entfernen suchst du in den Windows-Einstellungen unter **Apps** nach „Drops und Fussel“ und wählst **Deinstallieren**. Persönliche Einstellungen bleiben erhalten.

Das Setup für Windows 10 und 11 (x64) ist ohne Herausgebersignatur. Windows kann beim Öffnen eine Warnung anzeigen.

### Linux

Für KDE Plasma unter Wayland gibt es eine [Bauanleitung](docs/Build.md#linux). Das Menü öffnest du per Rechtsklick auf die Pfote im Systemabschnitt.

## Ein ruhiger Katzenalltag

Zwischen kurzen Spielphasen machen es sich die beiden gemütlich. Sie sitzen zwei bis fünf Minuten zusammen, kuscheln vier bis neun Minuten oder dösen acht bis vierzehn Minuten. Wenn sie sich zum Schlafen einrollen, bleiben sie bis zu 20 Minuten liegen. Wie lange die beiden für einen Spaziergang brauchen, hängt von der Strecke ab.

Über „Szene abspielen“ kannst du die Ruhepause jederzeit unterbrechen. Wenn du sie beim Arbeiten versehentlich aufscheuchst, kannst du „Mit der Maus verscheuchen“ im Pfotenmenü ausschalten.

## Mehrere Bildschirme

Drops und Fussel starten auf dem **Hauptbildschirm** und bleiben standardmäßig dort. Im Pfotenmenü hast du zwei Möglichkeiten.

- **Zum nächsten Bildschirm** schickt beide einmalig weiter. Das funktioniert auch bei ausgeschaltetem automatischem Wechsel.
- **Wechseln (alle 15 Minuten)** schickt die Kater nach etwa 15 Minuten gemeinsam weiter. Dafür stehen sie auch aus einer längeren Schlafpause auf. Nach einem manuellen Wechsel beginnen die 15 Minuten von vorn. Beim Ausblenden pausiert die Zeit.

Die App merkt sich, ob „Wechseln“ eingeschaltet ist. Nach einem Neustart beginnen beide wieder auf dem Hauptbildschirm. Neu angeschlossene Monitore kommen automatisch in die Runde. Ziehst du den gerade genutzten Bildschirm ab, kehren die Kater auf den Hauptbildschirm zurück.

## Bedienung

Klicks gehen durch die Kater hindurch. Über die orange Pfote kannst du beide ausblenden und die Animation pausieren. Unter Windows und KDE geht das auch per Linksklick. Bei Vollbild laufen die Animationen weiter.

| Im Pfotenmenü | Wirkung |
| --- | --- |
| Szene abspielen | Eine der 30 Szenen direkt starten |
| Größe | Zwischen 100 und 240 Prozent wählen, voreingestellt sind 165 Prozent |
| Nur am unteren Rand | Beide Kater am unteren Bildschirmrand halten |
| Mit der Maus verscheuchen | Bei Annäherung weichen die Kater aus. Danach haben sie vier Sekunden Ruhe. |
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

## Lizenz

Der Quellcode steht unter der [MIT-Lizenz](LICENSE). Die fertigen Pakete enthalten außerdem Qt (LGPL 3.0) und LZ4 (BSD 2-Clause), siehe [Hinweise](installer/Lizenzen/Hinweise.txt).
