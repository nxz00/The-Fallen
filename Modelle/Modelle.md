---
title: Modelle
tags: [grafik, blender]
---

# Modelle und Materialbibliothek

Im Spiel werden die eigenen Modelle aus `Source Code/models.hpp` gezeichnet. Mara Voss trägt eine rostrote Kurierjacke, Niko Orlow einen dunklen Mantel und Franklin Salgado eine sandfarbene Jacke. Das Coupé Mistral gibt es im Code in vier Lackfarben.

## In Blender öffnen

1. Im Ordner `Modelle` die gleichnamigen OBJ- und MTL-Dateien zusammen lassen.
2. In Blender unter **Datei → Importieren → Wavefront (.obj)** eine der vier OBJ-Dateien auswählen. Die Figuren stehen auf der Y-Achse und schauen in Richtung −Z. Eine Einheit entspricht einem Meter.
3. In der Materialvorschau die Farben prüfen. Die Schattierung ist bereits in die Flächenfarben eingerechnet.

Die Exporte zeigen die Ruhepose ohne Skelett. Bewegungen entstehen im Spiel durch die Gelenkwinkel in `person()`. Der Import ist eine Einbahnstraße. Änderungen in Blender übernimmt das Spiel noch nicht. Nach Änderungen im C++-Modell lassen sich die vier Dateipaare mit diesen Befehlen aus dem Projektordner neu erzeugen. Das überschreibt frühere Exporte.

```bash
cd Modelle
g++ -std=c++17 export.cpp -o /tmp/fallen-export && /tmp/fallen-export
```

## Hafenlaterne im Plus-Profil

Unter `CC0/Hafenlaterne.gltf` liegt eine bearbeitete [Laterne der Khronos-Sammlung](https://github.com/KhronosGroup/glTF-Sample-Assets/tree/main/Models/Lantern/glTF) von Microsoft (2017) und Frank Galligan (2018). Für diese Datei gilt ausdrücklich [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/) laut [Lizenzverzeichnis der Sammlung](https://github.com/KhronosGroup/glTF-Sample-Assets/blob/main/REUSE.toml). In Blender über **Datei → Importieren → glTF 2.0** öffnen.

Aus dem Modell wurde der Leuchtenkörper ohne Mast und Kette übernommen, auf 50,6 cm Höhe skaliert und mit einem neuen Bronzematerial ohne Texturen versehen. Identische Punkte sind zusammengeführt. Mit 3.268 Dreiecken eignet sich die Laterne für eine Nahaufnahme am Kai. Im Plus-Profil steht sie auf eigenen Sockeln am Straßenrand. Beim Bauen liest `Source Code/lantern.py` die Geometrie ein. Die Spielversion vergrößert den Leuchtenkörper um den Faktor 1,65 und färbt das Glas warmgelb.

## Kostenlose Kandidaten für spätere Szenen

- [Kenney · Car Kit](https://kenney.nl/assets/car-kit) enthält Fahrzeuge und Trümmer für Verkehr und Unfallszenen. Die einheitlichen Formen passen zur reduzierten Darstellung.
- [Kenney · City Kit Commercial](https://kenney.nl/assets/city-kit-commercial) eignet sich besonders für Hochhäuser am Horizont. Vor dem Einsatz Größen, Silhouetten und Sichtweite vergleichen.
- [Quaternius · Universal Base Characters](https://quaternius.com/packs/universalbasecharacters) bietet Figuren mit Skelett für die nächste Animationsstufe. [Die Standardausgabe](https://quaternius.itch.io/universal-base-characters) ist kostenlos. Die Blender-Quelldateien gehören zur kostenpflichtigen Ausgabe.

Die Anbieter nennen für diese Modelle [CC0](https://creativecommons.org/publicdomain/zero/1.0/). Diese drei Pakete sind nicht enthalten. Die Kenney-Downloads antworteten mit HTTP 403. Vor einem Import die Lizenz der jeweiligen Archivversion mit ablegen und den Einfluss auf die Bildrate messen.

[[Start]]

## Welche Studios veröffentlichen Modelle?

| Quelle | Prüfung für The Fallen |
| --- | --- |
| [Epic Games · City Sample Vehicles](https://www.fab.com/listings/2909157b-ddfa-4cef-a925-69dc2467021f) | 13 Fahrzeuge. Epic beschränkt das Paket auf Unreal-Engine-Produkte. Aus diesem Grund bleibt es außerhalb unseres OpenGL-Projekts. |
| [Crytek · Sponza in der Khronos-Sammlung](https://github.com/KhronosGroup/glTF-Sample-Assets/blob/main/Models/Sponza/LICENSE.md) | Architektur für Lichttests. Für die Modelldateien gilt die Cryengine Limited License. CC BY 4.0 bezieht sich hier auf Metadaten. Keine Übernahme ins Repository. |
| [Microsoft und Frank Galligan · Lantern](https://github.com/KhronosGroup/glTF-Sample-Assets/blob/main/REUSE.toml) | Die Sammlung weist die Laterne als CC0 aus. Die bearbeitete Geometrie ist eingebaut. |

## Figuren ab Version 0.3

**G** im Hauptmenü zeigt alle drei Modelle. Mit den Pfeiltasten die Figuren drehen. Die Blender-Exporte enthalten jeweils eine Ruhepose. Haare, Gesichtszüge und Kleidung wurden für dieses Projekt modelliert. Die Vorversionen von Ivo und Sol sind unter `Archiv-0.2` aufbewahrt.

| Figur | Datei | Dreiecke |
| --- | --- | ---: |
| Mara Voss | Mara.obj | 7.464 |
| Niko Orlow | Niko.obj | 7.332 |
| Franklin Salgado | Franklin.obj | 9.164 |

## Lichtreferenz

Die [Steam-Galerie von Valken](https://store.steampowered.com/app/4619040/Valken/) zeigt unter anderem Gegenlicht über hohen Gräsern und eine kühle, dunstige Wasseroberfläche. Revane Studio nennt Unreal Engine 5 für seine 3D-Darstellung. Bei der Recherche fand sich kein offizielles Paket mit freigegebenen 3D-Quelldateien. Die Demo wurde nicht extrahiert. Farben, Vegetation und Licht von The Fallen entstehen im eigenen OpenGL-Renderer.

[[Drei Perspektiven]] · [[Galerie]]

## Alle vier Modelle gemeinsam öffnen

Auf Arch Linux mit installiertem Blender 4 oder neuer im Projektordner `./blender.sh` ausführen. Fehlt Blender, installiere das Paket mit `sudo pacman -S blender`. Bei der Flatpak-Ausgabe verwendet der Starter die App-ID `org.blender.Blender` und gibt den Projektordner zum Lesen frei.

Das Skript öffnet einen eigenen Prozess mit einer neuen Szene. Speichere sie mit **Strg + Umschalt + S** unter einem eigenen Namen. Es gibt keine automatische Rückübertragung in das Spiel. Der C++-Code zeichnet weiterhin die Figuren. Ein erneuter OBJ-Export aus C++ überschreibt die gleichnamigen OBJ- und MTL-Dateien.

## Rösterei 17 und Funkhaus 09

Aus dem Projektordner öffnet `./blender.sh --welt` die editierbare Datei [[Standorte.blend]]. Bearbeite in „Die Nachtschicht“ die Objekte der zwei Sammlungen. Bremen liegt am Ursprung, Berlin 23 Meter weiter in X. Reihenfolge und Abstände der Sammlungen beibehalten. Der Export übernimmt direkt enthaltene Meshes und Texte mit Materialfarben. Die Kollision bleibt ein vereinfachter Häuserblock.

Mit Strg+S speichern, danach im Terminal `./blender.sh --export` ausführen und das Spiel neu starten. Die Datei `Modelle/Standorte.bin` wird ersetzt. Zum Spielen ist Blender selbst entbehrlich. Der Generator `standorte.py` erzeugt die ursprüngliche Szene neu und überschreibt eigene Änderungen. Nur mit Sicherung ausführen.

Als Anregung dienten die kurzen Stadtwege von [Schedule I](https://store.steampowered.com/app/3164500/Schedule_I/) und die Fahrherausforderungen von [Forza Horizon 5](https://forza.net/forzahorizon5). Die beiden Gebäude sind eigene Entwürfe.

## 0.5 · Fotoquellen und Arsenal

Diese vier Assets stammen von Poly Haven und stehen unter [CC0](https://polyhaven.com/license). Der Build verwendet lokale Dateien und lädt nichts nach.

| Vorlage | Einsatz im Spiel |
| --- | --- |
| [Asphalt 01](https://polyhaven.com/a/asphalt_01) | 1K-Helligkeit für Körnung, Flecken und Glanz der Fahrbahn in Plus |
| [Brick Wall 02](https://polyhaven.com/a/brick_wall_02) | Fotografiertes Mauerwerk auf ausgewählten Fassaden in Plus |
| [Industrial Sunset 02](https://polyhaven.com/a/industrial_sunset_02_puresky) | 2K-Panorama mit angepasster Belichtung für beide Profile und Reflexionen in Plus |
| [Concrete Road Barrier](https://polyhaven.com/a/concrete_road_barrier) | 3D-Absperrungen am Schießstand mit gespeicherten Oberflächenfarben |

Für eine neue Absperrung die glTF-Datei der 1K-Version, den zugehörigen Binärpuffer und die diffuse JPG-Textur direkt nach `.build/` legen. `python3 Modelle/barrier.py` benötigt ImageMagick und erzeugt die Datei `Modelle/CC0/Barrier.bin`.

Die drei eigenen Waffen sind in `Source Code/armory.hpp` modelliert. `./blender.sh --arsenal` öffnet die editierbare Kopie. Änderungen in Blender fließen hier noch nicht zurück ins Spiel. `blender -b --factory-startup --threads 2 --python-exit-code 1 -P Modelle/arsenal.py` ersetzt diese Kopie aus dem C++-Modell.

### Weitere Recherche

[4D-DRESS](https://eth-ait.github.io/4d-dress/) dokumentiert zeitlich aufeinanderfolgende Scans von Menschen und Kleidung. Wir haben keine Scans übernommen. Die Projektseite allein klärt die Weitergabe der Daten im Spiel nicht. Die [Animationsbibliothek von Quaternius](https://quaternius.com/packs/universalanimationlibrary.html) wäre eine CC0-Quelle für spätere Skelettanimationen. Die Spielfiguren nutzen aktuell eigene bewegliche Segmente.

Bei weiteren Modellen prüfen wir die jeweilige Lizenz. Beispielsweise gestattet die [Fab Standard License](https://www.fab.com/eula) den Vertrieb eingebetteter Inhalte, schränkt aber die eigenständige Weitergabe der Quelldateien ein. Solche Dateien gehören ohne zusätzliche Freigabe nicht in den öffentlichen Vault.

## Hafenbild

`Modelle/Hafenbild.png` ist die Wandgrafik beider Innenräume. Erzeugt mit dem integrierten Imagegen-Werkzeug. Verwendeter Prompt im Wortlaut:

> Use case: photorealistic-natural. Original game asset. Straight-on flat scan of a full-bleed vintage landscape art print, atmospheric northern German industrial shipping port in light evening fog, two skeletal loading cranes, rust-red cargo vessel and weathered warehouses reflected in moody blue water, one faded strip of orange sunset. Horizontal 3:2, richly detailed analog documentary photograph, no border, no frame, no lettering or branding, no people. Intended as a wall print in a game apartment.
