# Entwicklungsablauf

## Schnell arbeiten

1. Im Projektordner mit `codium .` öffnen. Strg+Umschalt+B baut und prüft das Spiel. Weitere Aufgaben stehen unter „Terminal → Aufgabe ausführen“.
2. Für kurze Tests `./start.sh --test` und `Tests/browser.sh` verwenden. Der Browser-Test überspringt das Rendern zwischen Prüfpunkten. Nur für einen fertigen Review eine ganze Sequenz aufzeichnen.
3. Neue Schauplätze erst als einzelne Zelle testen. Bei Fahrzeugen und Figuren immer nur einen Profilwert pro Vergleich ändern. Für Sturztests genügen die simulierten Bewegungen. Keine Stürze selbst nachstellen.
4. Bei jedem größeren Schritt den Stand, offene Fehler und Messgerät ins Projektbuch schreiben. Git hält die Historie, AGENTS.md die Projektvorgaben. Der lokale Befehl `.tools/extensions/bin/graphify update "Source Code" --no-cluster` erstellt den Quellcodegraphen ohne externes Sprachmodell.

## Lokale Werkzeuge

- `./blender.sh --welt`, `--arsenal` und `--beweis` öffnen die Blender-Dateien. Die zwei neuen Innenräume entstehen in `Source Code/rooms.hpp`. Der Bilddruck ist eine eigene Spieltextur.
- In `Werkzeuge` installiert `npm ci --ignore-scripts` die festgeschriebenen Abhängigkeiten. `python3 -m http.server 8123 --bind 127.0.0.1` startet das Labor lokal unter http://127.0.0.1:8123. G löst einen Sprung aus. Z richtet die Figur auf. Die 11 verbundenen Körper simuliert Rapier, Three.js stellt sie dar. Im Hauptspiel bleibt die native C++-Physik aktiv.
- `node session.mjs` prüft Beitritt, Bereitschaft und Verlassen eines lokalen Colyseus-Raums. Es gibt keinen öffentlichen Spielserver.
- In `Werkzeuge` öffnet `npx --no-install remotion studio review.jsx --public-dir=../Videos` die Komposition. Mit `npx --no-install remotion still review.jsx GameplayReview ../.build/review.png --public-dir=../Videos --frame=150 --scale=0.5` lässt sich ein einzelnes Bild prüfen. Die Aufnahmen selbst stammen aus dem OpenGL-Framebuffer. Remotion ist ein eigenständiges Werkzeug mit eigener Lizenz.
- Die lokalen Zusatzpakete in `.tools` sind von der Veröffentlichung ausgeschlossen. Keine API-Schlüssel im Vault ablegen.

## Last auslagern

Der Workflow „The Fallen review“ ist für Ubuntu-Runner auf GitHub Actions ausgelegt. Er baut die Stadtmodelle in einer temporären Kopie, rendert das Beweisstück in Blender mit zwei CPU-Threads und prüft den öffentlichen Code. Seit 0.8 läuft die Gameplay-Aufnahme lokal mit dem privaten Paket. Läufe sind auf 22 Minuten begrenzt. Alte Läufe für denselben Branch werden abgebrochen. Die erzeugten Dateien sind sieben Tage als Artefakte vorgesehen. Zeiten von Cloud-Rechnern sind kein Iris-Benchmark.

### Blender und Unreal Engine 5.9

Der Portalkran stammt aus `Modelle/Portico.blend`. Zur Neuerzeugung in einer Arbeitskopie `blender -b --factory-startup --python-exit-code 1 -P Modelle/gantry.py` ausführen. Das Skript überschreibt die Blender-Datei und beide Exporte. Änderungen von Hand vorher separat sichern.

`UE_EDITOR=/pfad/zu/UnrealEditor ./Unreal/import.sh` erzeugt aus den Modellen die separaten Editor-Karten Hafenprobe und Nordhafen. Bereits gespeicherte Karten bleiben erhalten. Anschließend `Unreal/FallenUE.uproject` öffnen und im Inhaltsbrowser unter Maps die gewünschte Szene wählen. Die Szenenstudien sind vom neuen Spielmodus getrennt. Der Standardstart nutzt das Unreal-Modul im Arbeitsprojekt. Siehe [[Unreal/README|Unreal 5.9]].

## Projektvergleich

- [OpenMW, scene.cpp](https://github.com/OpenMW/openmw/blob/master/apps/openmw/mwworld/scene.cpp) trennt Innen- und Außenbereiche. In The Fallen bleibt die Außenposition erhalten, während ein eigener Raum die Bewegung und die Kamera führt.
- [SuperTuxKart, kart.cpp](https://github.com/supertuxkart/stk-code/blob/master/src/karts/kart.cpp) trennt Fahrparameter und visuelle Reaktionen. In unserem Fahrzeugmodell unterscheiden sich Federung, Masse, Haftung und Bremsen je Wagen.
- [Jolt, VehicleTest.cpp](https://github.com/jrouwe/JoltPhysics/blob/master/Samples/Tests/Vehicle/VehicleTest.cpp) diente als Vergleich für die Fahrzeugtests. Der Code dieser Projekte wurde nicht kopiert.
- [ROB RUN auf Steam](https://store.steampowered.com/app/4262460/ROB_RUN/) von Kefir ist eine Referenz für physikbetonte Bewegung. Für The Fallen haben wir eigene Stürze, eine Aufstehbewegung und das Treppenlabor gebaut.
