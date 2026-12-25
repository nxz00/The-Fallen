---
title: Spieltest für Nullfracht
tags: [the-fallen]
---
# Spieltest für Nullfracht

## Ohne Vorwissen

Bitte drei Personen einzeln, die erste Lieferung ohne Hilfe abzuschließen. Gib ihnen nur die [[Tasten]]. Notiere bei jeder Person die Zeit bis zum ersten Ziel, die erste unklare Stelle und jede Nachfrage. Erkläre erst nach dem Versuch, was geplant war.

Frage anschließend, welche drei Leute vorkamen, warum sie zum Hafen wollten und was die letzte Wahl bedeutete. So trennst du Probleme bei der Orientierung von Lücken in der Erzählung.

## Technische Prüfliste pro Version

- [ ] Spiel aus einem Ordner mit Leerzeichen starten.
- [ ] Im Hauptmenü **F** wählen und alle drei Figuren in Nebelwerder ausprobieren.
- [ ] **M** drücken, die Stadt wechseln und die Karte mit **M** ohne Ortswechsel schließen.
- [ ] Alle 16 Städte per Schnellreise besuchen. An jedem Ziel prüfen, ob die Figur auf einer freien Fläche landet und sich bewegen lässt.
- [ ] Zwei Städte ohne Schnellreise verbinden und auf Lücken im Straßennetz achten.
- [ ] Mit **R** die Geschichte neu beginnen und auf das erste Ziel achten.
- [ ] An einer Gebäudeecke entlanglaufen und wieder auf die Straße gelangen.
- [ ] Fahrzeug betreten, bremsen, zurücksetzen und verlassen.
- [ ] Auf dem Weg zu einem Ziel pausieren und fortsetzen.
- [ ] Profil wechseln und dasselbe Ziel erreichen.
- [ ] Neustart während einer Aufgabe prüfen.
- [ ] Beide Schlussentscheidungen in getrennten Durchläufen prüfen.
- [ ] [[System und Grafik#Messfahrt|Messfahrt]] dokumentieren.

## Fahrphysik und Kamera

- [ ] **G** im Hauptmenü öffnen, die drei Figuren mit den Pfeiltasten von beiden Seiten ansehen und mit **Esc** zurückkehren.
- [ ] **F1** während der Fahrt öffnen und schließen. Die Position soll erhalten bleiben.
- [ ] Bei einer Kurvenfahrt kurz die Handbremse ziehen und mit der gleichen Kurve ohne Handbremse vergleichen.
- [ ] Während schneller Fahrt **E** drücken. Die Figur bleibt im Wagen. Erst nach dem Abbremsen und bei freier Tür aussteigen.
- [ ] Mit Anlauf springen. Ein zweiter Tastendruck in der Luft darf keinen zweiten Sprung auslösen.
- [ ] Alle drei Kameraabstände, Rückblick, Neigung und Rückstellung ausprobieren. **F3** zweimal drücken und die Anzeige vergleichen.
- [ ] In beiden Dämmerungsstimmungen die Scheinwerfer testen. In der Pause mit **H** zurück ins Hauptmenü wechseln.

Der Build führt die Bewegungstests automatisch aus. Für einen einzelnen Nachtest im Projektordner genügt der folgende Befehl.

```bash
.build/physics
```

## Protokoll zum Kopieren

| Version und Rechner | Profil und Auflösung | Aufgabe | Beobachtung | Erneut aufgetreten? |
| --- | --- | --- | --- | --- |
| | | | | |

Verhindert ein Fehler den Abschluss, zuerst [[Fehler melden]] und nach einer Korrektur denselben Ablauf wiederholen.

## Gameplay-Review 0.6

Der Test verwendet Chromium mit Playwright. Tastatur und Maus laufen durch die Browserseite. Über die Standardeingabe steuert sie die lokale SDL-Anwendung, die ihr nach jedem Eingabeblock das aktuelle Bild zurückgibt. Kein Netzwerkdienst und kein Web-Port des Spiels. Der Test erwartet Node.js, Playwright mit installiertem Chromium, Python 3, FFmpeg und eine grafische Sitzung.

```bash
mkdir -p .build
SDL_AUDIODRIVER=dummy FALLEN_CAPTURE=1 FALLEN_PLUS=1 node Tests/browser.cjs
python3 Tests/video.py
```

Der Ablauf prüft unter anderem die geöffnete Heckklappe, beide Kassetten-Szenen, Einsteigen, Sprint, Sturz, Aufstehen, Zieloptik und Schussabgabe. Die Rohbilder benötigen rund 2,5 GB in `.build`. Für das Video werden die Dialoge und synthetischen Schüsse nach den Ereignissen im Spiel zugemischt. Die Ausgabe mit 24 Bildern pro Sekunde ist kein Leistungstest.

## Aufnahme 0.7

Aus dem Projektstamm nacheinander `python3 Tests/tour.py` und `python3 Tests/video.py --tour` ausführen. Die Tour steuert den nativen Prozess direkt. Die zweiteilige Prüfung nutzt dieselbe lokale Eingabeschnittstelle wie Playwright. Die Aufnahme überprüft die beiden Raumkennungen und die gesammelten Hinweise zusätzlich zum Fahrzeug- und Waffenwechsel. Den Browser-Test separat mit `Tests/browser.sh` durchführen. Alle drei Läufe verwenden dieselben temporären Pfade und müssen nacheinander laufen.

## Automatisierte Innenräume

Mit `FALLEN_ROOMS=1 Tests/browser.sh` die Wohnung und Funkwerkstatt in Lite prüfen. Mit `FALLEN_ROOMS=1 FALLEN_PLUS=1 Tests/browser.sh` in Plus wiederholen. Die Hinweise müssen nacheinander den Status 1 und 3 liefern. In `.build/apartment.png` und `.build/workshop.png` auf lesbare Schrift und Fensterlicht achten. Der nächste Lauf überschreibt die Bilder.

## 0.10 · Hafen und Kurven

- `./build.sh` prüft unter anderem die 18 Kombinationen aus Anfahrt, Richtung und Bildrate. Bei 36 km/h muss der Wagen die Kreuzung ohne Überlappung verlassen und schneller als 6 m/s bleiben. Frontalkollisionen müssen weiterhin abbremsen. Der Krantest prüft beide Häfen mit 24, 60 und 120 Schritten pro Sekunde.
- `FALLEN_SHIFT=1 Tests/browser.sh` und `FALLEN_SHIFT=1 FALLEN_PLUS=1 Tests/browser.sh` prüfen die Hafenziele, einen Funkfehler, Zeitablauf, Neustart, Pendeln, Absetzen, den Suchscheinwerfer und beide Entscheidungen. Enter darf die Flucht nicht überspringen.
- `SDL_VIDEODRIVER=offscreen SDL_AUDIODRIVER=dummy ./start.sh --test-display` prüft die SDL-Zustände beim Umschalten. Für einen sichtbaren Test in der Desktop-Sitzung zusätzlich F11 im Menü, in der Wohnung und beim Kran drücken.
- `python3 Tests/tour.py && python3 Tests/video.py --tour` erzeugt lokal `Videos/Gameplay-0.10.mp4`. Rund 5 GB freien Platz für die Rohbilder einplanen. Den Videolauf und die Browserläufe nacheinander starten.

## 0.11 · Unreal 5.9

Die Unreal-Tour nach [[Unreal/README|Anleitung]] ausführen. Erst danach mit `FALLEN_UE_FRAMES=1 Tests/browser.sh` 15 Bilder aus der Aufnahme im Browser prüfen. Die Eingaben werden im Unreal-Modul simuliert. Die Prüfung umfasst keine physische Tastatur und keine Messung der Monitorfrequenz.
