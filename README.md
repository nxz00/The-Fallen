# The Fallen

**Nullfracht** · Ein spielbarer 3D-Prototyp für Linux x86-64 in Rust und C++.

![Nebelwerder](Bilder/Titel.png)

Die Hafenarbeiter sind verschollen. Ihre Löhne werden weiter überwiesen. Finde mit Mara, Ivo und Sol heraus, wer in Hamburg noch an der Nachtschicht verdient.

## Spielen

Im Projektordner ein Terminal öffnen und `./start.sh` eingeben. Die mitgelieferte Linux-Datei wurde auf Arch Linux gebaut. Für andere Systeme empfiehlt sich ein lokaler Neubau.

- **Enter** startet den kurzen Prolog. Folge dem gelben Ziel. Am Ende wählst du mit **1** oder **2**.
- **F** im Hauptmenü startet die freie Fahrt. **M** öffnet die Deutschlandkarte. Mit **← / →** ein Ziel wählen und mit **Enter** reisen oder mit **M** zur Fahrt zurückkehren. **1 / 2 / 3** wechseln die Figur.
- **WASD** bewegt oder lenkt, **Maus** dreht zu Fuß, **Shift** sprintet, **E** wechselt zwischen Gehen und Fahren.
- **F2** schaltet Lite und Plus um. **Esc** pausiert, danach beendet **Q** das Spiel. **R** startet den Prolog neu.

![Spiel](Bilder/Spiel.png)

## Was die Karte zeigt

Die 16 Landeshauptstädte sind über ein frei befahrbares, stark verkürztes Raster verbunden. Sie verwenden ähnliche generierte Häuserblöcke. Der Prolog hat eine eigene Hafenszene in Hamburg. Reale Straßenzüge, fahrender Verkehr, Ton, Speichern, Server, DLCs und eine realistische High-End-Darstellung fehlen noch. Kollisionen sind für Gebäude und Fahrbereiche vereinfacht, kleinere Dekoration ist durchlässig.

![Testkarte](Bilder/Karte.png)

## Bauen und prüfen

Benötigt werden Bash, Python 3, Rust mit rustc, g++ mit C++17, pkg-config, SDL2, klassisches OpenGL mit GLU (für die neuen Lichteffekte GLSL 1.20 und Framebuffer-Objekte), FreeType und eine Systemschrift wie Noto Sans Bold oder DejaVu Sans Bold. Unter Debian/Ubuntu heißen die Entwicklungspakete u. a. `libsdl2-dev libgl-dev libglu1-mesa-dev libfreetype6-dev fonts-dejavu-core`.

```bash
./build.sh
./start.sh --test
./start.sh --benchmark
./start.sh --benchmark --plus
```

Der Grafiktest speichert BMP-Dateien in `.build` und benötigt eine grafische Sitzung. Beim Entpacken eines ZIP-Archivs gegebenenfalls zuvor `chmod +x build.sh start.sh "Das Spiel selbst/TheFallen"` ausführen.

## Projektbuch

In Obsidian diesen Ordner als Vault öffnen und mit [Start](Start.md) beginnen. [Modellquellen und Import](Modelle/Modelle.md) · [Testwerte](Updates/Änderungen.md) · [Steuerung](Steuerung/Tasten.md).

Eigener Code, Modelle und Dokumentation stehen unter der [MIT-Lizenz](LICENSE). Für die externe Hafenlaterne gilt CC0, siehe Modellquellen. Das Promptarchiv ist öffentlich. Keine Zugangsdaten oder privaten Notizen einchecken.
