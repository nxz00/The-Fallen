---
title: Technik für Einsteiger
tags: [the-fallen]
---
# Technik für Einsteiger

Ein Spiel prüft laufend, welche Tasten du drückst, verändert seine Welt und zeichnet anschließend das nächste Bild.

- **SDL2** liefert Fenster und Eingaben.
- **C++** steuert die Darstellung der Stadt, der Figuren und der Fahrzeuge. **OpenGL** zeichnet die dreidimensionale Szene.
- **Rust** verwaltet die Abfolge der Missionsziele. Beim Wechsel der Aufgabe müssen Spielfigur, Ziel und Text zusammenpassen.
- Die Ordner [[Modelle]] und **Bilder** sammeln bearbeitbare Ressourcen und Ansichten. Ein Modell im Ordner erscheint erst im Spiel, wenn die Darstellung es auch verwendet.

## Erste kleine Änderung

Suche in den Quelldateien nach einem bekannten Missionstext. Ändere zuerst nur ein Wort innerhalb der Anführungszeichen. Baue das Spiel nach der Anleitung im Projektstamm neu und prüfe die Zeile in beiden Profilen. Speichere die Änderung zusammen mit einer kurzen Erklärung in Git.

[[Spielversion]] · [[Spieltest]] · [[Online]]

## Abendlicht

`light.hpp` erzeugt eine Tiefenkarte aus Sicht der Sonne. Sie wird für die unbeweglichen Objekte alle 16 Meter erneuert. Plus kopiert diese Tiefenwerte und zeichnet die bewegten Modelle hinzu. Der Fragmentshader mischt die Schattenfarbe mit der Abendsonne und nutzt eine beim Start erzeugte Rauschtextur für den Straßenbelag.

`props.hpp` platziert Laternen und parkende Autos. Beim Bauen übersetzt `lantern.py` die eingebetteten glTF-Daten aus [[Modelle]] in C++-Arrays. Zum Testen im Projektordner `./build.sh` und dann `./start.sh --benchmark --plus` ausführen. Die Ausgabe „Abendlicht: aktiv“ bestätigt den Shaderpfad.

## Bewegung und Fahrwerk in 0.3

`game.hpp` teilt die Bewegung in Schritte von höchstens 1/120 Sekunde auf. Beim Lenken entstehen seitliche Kräfte an beiden Achsen. Beim Bremsen belastet der Wagen die Vorderachse stärker. Mit der Handbremse nimmt die Seitenführung hinten ab. Gedämpfte Federn steuern das Nicken und Wanken der Karosserie. Die Kollision prüft mehrere Punkte am gedrehten Fahrzeug. Das Modell beschreibt ebene Straßen. Es gibt keine Einzelradaufhängung und keine Blechverformung.

Die Kleidung und Körperformen sind in `models.hpp` als Querschnitte mit beweglichen Gelenken beschrieben. Der Renderer speichert die Ruhepose und 48 Bewegungsphasen pro Figur und Haltung bei Bedarf. `atmosphere.hpp` enthält die Himmel- und Bildfilter. `world.hpp` verwaltet 160.000 mögliche Kacheln mit höchstens neun gleichzeitig gespeicherten Listen. Für das komplette Raster ergeben sich 81,92 km × 128 km.

Beim Bauen laufen die Rust-Missionstests und die C++-Tests in `Tests/physics.cpp` und `Tests/world.cpp`. Für den zusammenhängenden Test danach `./start.sh --test` ausführen.
