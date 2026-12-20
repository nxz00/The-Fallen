---
title: Modelle
tags: [grafik, blender]
---

# Modelle und Materialbibliothek

Im Spiel werden die eigenen Modelle aus `Source Code/models.hpp` gezeichnet. Mara trägt eine orange Kurierjacke und einen Rucksack, Ivo eine blaue Kapuzenjacke, Sol einen hellen Anzug mit Aktenkoffer. Das Coupé Mistral gibt es im Code in vier Lackfarben.

## In Blender öffnen

1. Im Ordner `Modelle` die gleichnamigen OBJ- und MTL-Dateien zusammen lassen.
2. In Blender unter **Datei → Importieren → Wavefront (.obj)** eine der vier OBJ-Dateien auswählen. Die Figuren stehen auf der Y-Achse und schauen in Richtung −Z. Eine Einheit entspricht einem Meter.
3. In der Materialvorschau die Farben prüfen. Die Schattierung ist bereits in die Flächenfarben eingerechnet.

Die Exporte zeigen die Ruhepose ohne Skelett. Bewegungen entstehen im Spiel durch die Gelenkwinkel in `person()`. Der Import ist eine Einbahnstraße. Änderungen in Blender übernimmt das Spiel noch nicht. Nach Änderungen im C++-Modell lassen sich die vier Dateipaare mit diesen Befehlen aus dem Projektordner neu erzeugen. Das überschreibt frühere Exporte.

```bash
cd Modelle
g++ -std=c++17 export.cpp -o /tmp/fallen-export && /tmp/fallen-export
```

## Hafenlaterne für spätere Szenen

Unter `CC0/Hafenlaterne.gltf` liegt eine bearbeitete [Laterne der Khronos-Sammlung](https://github.com/KhronosGroup/glTF-Sample-Assets/tree/main/Models/Lantern/glTF) von Microsoft (2017) und Frank Galligan (2018). Für diese Datei gilt ausdrücklich [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) laut [Lizenzverzeichnis der Sammlung](https://github.com/KhronosGroup/glTF-Sample-Assets/blob/main/REUSE.toml). In Blender über **Datei → Importieren → glTF 2.0** öffnen.

Aus dem Modell wurde der Leuchtenkörper ohne Mast und Kette übernommen, auf 50,6 cm Höhe skaliert und mit einem neuen Bronzematerial ohne Texturen versehen. Identische Punkte sind zusammengeführt. Mit 3.268 Dreiecken eignet sich die Laterne für eine Nahaufnahme am Kai. Sie ist noch nicht in der Spielwelt platziert.

## Kostenlose Kandidaten für spätere Szenen

- [Kenney · Car Kit](https://kenney.nl/assets/car-kit) enthält Fahrzeuge und Trümmer für Verkehr und Unfallszenen. Die einheitlichen Formen passen zur reduzierten Darstellung.
- [Kenney · City Kit Commercial](https://kenney.nl/assets/city-kit-commercial) eignet sich besonders für Hochhäuser am Horizont. Vor dem Einsatz Größen, Silhouetten und Sichtweite vergleichen.
- [Quaternius · Universal Base Characters](https://quaternius.com/packs/universalbasecharacters) bietet Figuren mit Skelett für die nächste Animationsstufe. [Die Standardausgabe](https://quaternius.itch.io/universal-base-characters) ist kostenlos. Die Blender-Quelldateien gehören zur kostenpflichtigen Ausgabe.

Die Anbieter nennen für diese Modelle [CC0](https://creativecommons.org/publicdomain/zero/1.0/). Diese drei Pakete sind nicht enthalten. Die Kenney-Downloads antworteten mit HTTP 403. Vor einem Import die Lizenz der jeweiligen Archivversion mit ablegen und den Einfluss auf die Bildrate messen.

[[Start]]
