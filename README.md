# The Fallen

**Version 0.11 · Unreal Engine 5.9** · Spielbarer Linux-Prototyp in C++.

![Nebelwerder](Bilder/Start05.jpg)

Die Hafenarbeiter sind verschollen. Ihre Löhne werden weiter überwiesen. Finde mit Mara Voss, Niko Orlow und Franklin Salgado heraus, wer in Hamburg noch an der Nachtschicht verdient.

## Version 0.11

Mit **N** direkt in Nordhafen starten. Stimme den Empfänger ab, setze die Lohnkiste mit dem Kran ab und entscheide, ob die Liste sofort an die Öffentlichkeit geht. **Enter** nach dem Ende wechselt zum Osthafen. Hier musst du den Zeugen am Suchscheinwerfer vorbeibringen. [Alle Tasten](Steuerung/Tasten.md)

`./start.sh --plus --fullscreen` öffnet Plus im Vollbild. Der neue Standard ist der Unreal-Client. Siehe [Build, Tasten und automatisierte Tour](Unreal/README.md). Für den neuen Build im Projektordner `./Unreal/build.sh` benutzen.

## Archiv · SDL-Version 0.10

Die folgenden Abschnitte beschreiben die bisherige Fassung. Sie startet mit `./start.sh --legacy`.

## Spieldaten

Neue Oberflächen für Eiche, Beton und Stahl, weiche Kontaktschatten, größere Untertitel und überarbeitete Sturzphysik. Der öffentliche Quellcode lässt sich kompilieren und mit `./start.sh --test` prüfen. Für das Spiel und die Aufnahme benötigt man zusätzlich das private Materialpaket in `Private/`. Das Paket und die ausführbare Datei werden ab 0.8 nicht veröffentlicht. Frühere MIT-Versionen bleiben in der Historie verfügbar. Die Trennung verhindert keinen Umbau mit eigenen Daten.


[Gameplay 0.7](Videos/Gameplay-07.mp4) · [Gameplay 0.6](Videos/Gameplay-06.mp4) · [Werkzeuge und Projektvergleich](Anleitung/Entwicklungsablauf.md)

Im Prolog nach links zur Wohnung oder nach rechts zur Funkwerkstatt gehen. **I** öffnet die Räume. **X** spielt die Nachricht am Radio ab. **G** löst einen Hechtsprung aus. In der freien Fahrt schaltet **K** im Stand zwischen drei Fahrzeugen um. **7** und **8** wählen die beiden neuen Waffen.

Das Spiel spricht Englisch. Für die Vertonung sind weder Anmeldung noch Internetverbindung erforderlich. **F6** schaltet die Stimmen um. Die einzige Ziel-GPU ist Intel Iris im gewünschten ThinkPad-T15-Profil mit Core i5 der 10. Generation und 16 GB RAM. Die Leistung auf der Zielhardware ist noch offen.

[Hardwareziel](Requirements/System%20und%20Grafik.md) · [Automatisierter Spieltest](Tests/Spieltest.md)

**Side B** beginnt in Hamburg. Geh hinter Maras orangefarbenen Wagen, öffne mit **J** den Kofferraum und drücke **X**, um die Kassette abzuspielen. Mit **Enter** untersuchst du das Futter der Tasche. Das gefundene Beweisstück ergänzt den Ausgang in Berlin.

## Inspiration und Credits

Danke an **Revane Studio** für [VALKEN auf Steam](https://store.steampowered.com/app/4619040/Valken/). Das Spiel hat den Projektgründer inspiriert. Besonders die Perspektivwechsel und die Atmosphäre dienten als Referenz. The Fallen ist ein unabhängiges Projekt. Wir haben keine VALKEN-Assets übernommen.

## Spielen

Im Projektordner ein Terminal öffnen und `./start.sh --legacy` eingeben. Dafür muss das private Paket installiert sein.

- **P** öffnet den Schießstand. **4 / 5 / 6** wählen Komet K4, Donner S8 oder Elbe P9. Linksklick feuert, Rechtsklick zoomt, **R** lädt nach und **T** startet die Zeitrunde. Zu Fuß zieht **Q** die Waffe oder steckt sie weg.
- **G** zeigt im Hauptmenü die Figuren. **F1** zeigt die Steuerung.
- **Enter** startet den kurzen Prolog. Folge dem gelben Ziel. Am Ende wählst du mit **1** oder **2**.
- **Enter** nach dem Prolog führt nach Bremen. **B** im Hauptmenü springt direkt zu Maras Variante. Gehe zu den Markierungen und drücke **X**. **Enter** blättert weiter.
- **Z** lässt die Figur zu Fuß stürzen und wieder aufstehen. Probiere es im Sprung. **T** in der freien Fahrt startet eine Zeitfahrt in der nächsten Stadt und bricht sie bei erneutem Drücken ab.
- **F** im Hauptmenü startet die freie Fahrt. **M** öffnet die Deutschlandkarte. Mit **← / →** ein Ziel wählen und mit **Enter** reisen oder mit **M** zur Fahrt zurückkehren. **1 / 2 / 3** wechseln die Figur.
- **WASD** bewegt oder lenkt, **Maus** dreht zu Fuß, **Shift** sprintet, **E** wechselt zwischen Gehen und Fahren.
- **Strg** duckt die Figur. Die **Leertaste** löst zu Fuß einen Sprung aus und zieht im Wagen die Handbremse. **L** schaltet die Scheinwerfer. Vor dem Aussteigen anhalten.
- **V** ändert den Kameraabstand, **C** halten für den Rückblick. **Pos1** setzt die Neigung zurück.
- **F2** schaltet Lite und Plus um. **F3** blendet die Anzeige aus, **F4** wechselt die Dämmerung, **F11** schaltet Vollbild um.
- **Esc** pausiert, danach öffnet **H** das Hauptmenü und **Q** beendet das Spiel. **R** startet den Prolog neu.

![Komet K4 am Schießstand](Bilder/Komet.jpg)

![Rösterei 17 in Bremen](Bilder/Bremen.jpg)

Die Rösterei und das Berliner Funkhaus lassen sich mit `./blender.sh --welt` öffnen. Nach dem Speichern überträgt `./blender.sh --export` die Änderungen ins Spiel. Danach das Spiel neu starten.

![Franklin Salgado, Niko Orlow und Mara Voss](Bilder/Figuren.jpg)

## Was die Karte zeigt

Die freie Fahrt lädt nahe Kacheln aus einem 320 × 500 Kacheln großen Raster. Mit 256 Metern pro Kante sind das rund 10.486 km² einschließlich der Kulissen. Die 16 Landeshauptstädte sowie Nordhafen und Osthafen sind über ein frei befahrbares, stark verkürztes Raster verbunden. Sie verwenden ähnliche generierte Häuserblöcke. Der Prolog hat eine eigene Hafenszene in Hamburg. Reale Straßenzüge, fahrender Verkehr, Speichern, Server, DLCs und eine realistische High-End-Darstellung fehlen noch. Kollisionen sind für Gebäude und Fahrbereiche vereinfacht, kleinere Dekoration ist durchlässig.

![Testkarte](Bilder/Karte.png)

## Bauen und prüfen

Benötigt werden Bash, Python 3, Rust mit rustc, g++ mit C++17, pkg-config, SDL2, klassisches OpenGL mit GLU (für die neuen Lichteffekte GLSL 1.20 und Framebuffer-Objekte), libpng, FreeType und eine Systemschrift wie Noto Sans Bold oder DejaVu Sans Bold. Unter Debian/Ubuntu heißen die Entwicklungspakete u. a. `libsdl2-dev libgl-dev libglu1-mesa-dev libpng-dev libfreetype6-dev fonts-dejavu-core`.

```bash
./build.sh
./start.sh --test
./start.sh --benchmark
./start.sh --benchmark --plus
```

Der Build prüft Missionen, Fahrphysik und Weltgrenzen. Der Grafiktest speichert BMP-Dateien in `.build` und benötigt eine grafische Sitzung. Beim Entpacken eines ZIP-Archivs gegebenenfalls zuvor `chmod +x build.sh start.sh "Das Spiel selbst/TheFallen"` ausführen.

## Projektbuch

In Obsidian diesen Ordner als Vault öffnen und mit [Start](Start.md) beginnen. [Modellquellen und Import](Modelle/Modelle.md) · [Testwerte](Updates/Änderungen.md) · [Steuerung](Steuerung/Tasten.md).

Im Repository veröffentlichter eigener Code, Modelle und Dokumentation stehen unter der [MIT-Lizenz](LICENSE). Für die externe Hafenlaterne und die Poly-Haven-Assets gilt CC0, siehe Modellquellen. Das Promptarchiv ist öffentlich. Keine Zugangsdaten oder privaten Notizen einchecken.
