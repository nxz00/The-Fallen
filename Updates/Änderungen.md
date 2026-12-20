---
title: Änderungen
tags: [the-fallen]
---
# Änderungen

## Projektstart · Nullfracht

- Die [[001 - Spielidee|erste Anfrage]] ist im Promptarchiv abgelegt.
- [[Vision]], [[Drei Perspektiven]] und [[Nullfracht]] beschreiben den ersten Handlungsbogen und die offenen Ideen.
- Der [[Drei Monate|Dreimonatsplan]] trennt die spielbare Demo vom späteren [[Online|Serverprojekt]].
- [[Schnellstart]], [[Tasten]] und [[Spieltest]] begleiten den ersten lokalen Prototyp.

## Noch zu prüfen

- [ ] Den Ablauf mit neuen Spielerinnen und Spielern testen.
- [ ] Auf einem konkreten Pentium-System und einer GTX 1060 messen.
- [ ] Für jede öffentliche Version Build, Plattform, bekannte Probleme und getestete Hardware eintragen.

[[Start]]

## 0.1 · Deutschland-Testkarte

Mit **F** startest du die freie Fahrt. Alle 16 Hauptstädte sind als vereinfachte Orte über ein durchgehendes Straßengitter miteinander verbunden. **M** öffnet die Reisekarte. Im Hamburger Prolog wechseln die Rollen nach den Aufträgen. Der Spielstand bleibt nur für die laufende Sitzung erhalten.

### Kurzer Grafiktest

Getestet unter Linux auf Pentium 2020M mit Intel HD Graphics 2500 (Mesa). Verstecktes OpenGL-Fenster, ohne VSync, 179 gemessene Bilder auf der ersten Straße mit Mara. Gemessen wurde bis zum Abschluss der Zeichenbefehle ohne Ausgabe an den Bildschirm.

| Profil | Fenster | mittlere Renderleistung | 95. Perzentil |
| --- | --- | --- | --- |
| Lite | 960 × 540 | 168,9 FPS | 12,84 ms |
| Plus | 1280 × 720 | 109,9 FPS | 17,33 ms |

Keine Aussage über konstante 60 FPS im sichtbaren Fenster, Nachladen bei Fernfahrten oder eine GTX 1060. Die längeren Tests in [[System und Grafik]] bleiben offen.

Der automatische Test prüft die Missionsfolge bis zur Wahl und freie Routen vom Hamburger Zentrum in alle 16 Stadtzentren. Für die Schlusswahl wurden beide Ergebnisbildschirme gerendert. Manuelle Spieltests mit neuen Personen stehen aus.
