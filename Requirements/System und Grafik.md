---
title: System und Grafik
tags: [the-fallen]
---
# System und Grafik

## Erster Prototyp

Für die lokale Linux-Version werden eine grafische Sitzung, ein OpenGL-Treiber mit Unterstützung für klassische OpenGL-Aufrufe, SDL2, libpng, Maus und Tastatur benötigt. Für den Quellcode kommen Python 3 zum Einlesen der Laterne, Rust und ein C++-Compiler sowie die zum Build passenden Entwicklungsbibliotheken hinzu. Beachte die Build-Hinweise im Projektstamm.

## Zielwerte für spätere Tests

| Profil | Testvorschlag | Ziel |
| --- | --- | --- |
| Lite | 1280 × 720, konkretes Pentium-Modell mit dokumentierter Grafikeinheit | Stilisierte Darstellung bei möglichst konstanten 60 Bildern pro Sekunde |
| Plus | 1920 × 1080, GeForce GTX 1060 mit Angabe des Grafikspeichers | Detailliertere Umgebung, bessere Beleuchtung und gleichmäßige Bildzeiten |

Diese Werte sind **unbestätigte Ziele**. Die Bezeichnung Pentium alleine reicht für eine Leistungszusage nicht aus. Prozessor, Grafikchip, Speicher, Auflösung und Treiber müssen gemeinsam angegeben werden. Eine GTX 1060 ist ein geplanter Referenzrechner für Plus. Die tatsächliche Untergrenze ist offen.

## Messfahrt

1. Im Hauptmenü mit **F** die freie Erkundung von Nebelwerder öffnen. Beide Profile getrennt starten oder mit **F2** wechseln. Jede Messung nach 30 Sekunden Aufwärmzeit beginnen.
2. Dieselbe Strecke 60 Sekunden lang abfahren, dabei am Hafen einmal zur Stadt zurückblicken. Pro Profil drei Durchläufe durchführen.
3. Bildzeiten mit einem geeigneten Messwerkzeug aufzeichnen. Für jeden Lauf Durchschnitts-FPS, 99. Perzentil der Bildzeiten und längsten Aussetzer erfassen. Bei 60 FPS stehen im Mittel rund 16,67 ms pro Bild zur Verfügung.
4. Bei Aussetzern die Szene, Position und Aktion ergänzen. Ungetestete Hardware ausdrücklich als offen markieren.

[[Spieltest]] · [[Fehler melden]] · [[Tasten]]

## Profilwahl in 0.3

Das Spiel startet im Fenster mit Lite bei 864 × 486 Pixeln. Plus nutzt 1280 × 720, zusätzliche Bildfilter, Gras am Straßenrand und Schatten bewegter Modelle. Mit **F11** richtet sich das Vollbild nach dem Desktop. Dadurch kann der Grafikaufwand steigen. Für aktuelle Messwerte siehe [[Änderungen]].
