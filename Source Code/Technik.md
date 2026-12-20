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
