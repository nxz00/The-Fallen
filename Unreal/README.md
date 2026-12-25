# The Fallen 0.11 · Unreal Engine 5.9

Der Standardstart unter Linux nutzt ein C++-Modul im Spielmodus von UnrealEditor. Der Editor rendert mit Vulkan. Kamera, Eingaben, Ton, Spielzustände und Anzeige laufen in Unreal. Das Spiel erzeugt die Geometrie im Speicher aus eigenen Dreiecksdaten. Die Fahrphysik und die Gelenke der Figuren verwenden den bisherigen C++-Solver. Die beiden gespeicherten Karten sind weiterhin Studien. Die Laufzeit lädt Entry und baut die Spielwelt auf.

## Entwicklung

Im Projektstamm mit installiertem Unreal 5.9 für Linux und dem privaten Materialpaket arbeiten. `UE_ROOT` zeigt auf den Installationsordner mit Unterordner Engine. `FALLEN_PROJECT` bezeichnet den Unreal-Arbeitsordner, standardmäßig FallenUE neben dem Vault. Für ein neues Projekt einen eigenen Ordner verwenden. Das Build-Skript aktualisiert dort die Modulquellen und den Projektdeskriptor. Vor manuellen Änderungen im Editor sichern.

```bash
./Unreal/build.sh
./start.sh --fullscreen
./start.sh --lite
```

Der Build erzeugt Simulation.inl aus den Geometrie- und Simulationsfunktionen unter Source Code. Anpassungen an diesen Funktionen dort oder in prepare.py vornehmen. Unreal kompiliert das Modul ohne SDL, Rust und OpenGL. Der Prolog hat eine eigene C++-Umsetzung der Wegpunkte aus story.rs. Nach Gameplay-Änderungen die Übereinstimmung prüfen.

Die Poller mit `blender -b --factory-startup --python-exit-code 1 -P Modelle/berth.py` neu erzeugen. Das überschreibt Berth.blend und Berth.bin. Für die Oberflächen erzeugt surface.py beim ersten lokalen Build das Material FallenSteel aus dem privaten Stahlbild und den Scheitelpunktfarben. Generierte Material- und Audiodaten bleiben lokal.

## Spielen

| Taste | Aktion |
|---|---|
| Enter / B | Prolog / Bremen |
| N | Nachtschicht starten |
| A und D / W und S / Leertaste | Kanal / Verstärkung / bestätigen |
| A und D / Leertaste | Kran fahren / Last absetzen |
| D im Osthafen | Zeugenschutz. Zum Verstecken loslassen |
| 1 oder 2 / Enter | Entscheiden / Hafen wechseln |
| F / M / Pfeile und Enter | Freie Fahrt / Reiseziel / bestätigen |
| E / K / T | Einsteigen oder aussteigen / Fahrzeug wechseln / Zeitfahrt |
| WASD / Maus / Umschalt | Bewegen / Blick / Sprint |
| G / Z | Hechtsprung / aufstehen |
| I / J / X | Raum betreten oder verlassen / Kofferraum / untersuchen |
| P / 4 bis 8 / Linksklick / R | Schießstand / Modell wählen / schießen / nachladen |
| F6 / F11 | Ton für folgende Ereignisse umschalten / Vollbild |
| Esc / Q im Menü | Raum verlassen oder Hauptmenü / beenden |

## Tests und Video

```bash
mkdir -p .build
./start.sh --tour > .build/unreal.log 2>&1
python3 Tests/unreal.py .build/unreal.log
```

Die Tour steuert die native Spiellogik über festgelegte Tastenereignisse. Beim Start prüft sie Kurven, Ziele, Wegpunkte und den Ablauf im Osthafen. Der Test zeichnet den Spielbildschirm ohne Desktop auf. Die Audiospur setzt sich aus zeitlich protokollierten Spielgeräuschen und Dialogen zusammen. Die 24 Bilder pro Sekunde des Videos sind kein Leistungswert.

Die alte Version bleibt mit `./start.sh --legacy` zur Gegenprobe erhalten. `./build.sh`, `--test`, `--benchmark` und die bisherigen Playwright-Eingabetests betreffen diese Version. Der Unreal-Client ist ein Entwicklungsbuild. Einige Ansichten wie die Figurenübersicht, das alte Pausenmenü und die grafische Reisekarte fehlen noch. Der Zielwechsel erfolgt über eine Liste.
