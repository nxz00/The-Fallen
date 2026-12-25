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

## 0.2 · Abendlicht in Nebelwerder

- Alle drei Figuren und der Mistral haben neue Geometrie und aktuelle OBJ-Exporte. Die [[Galerie]] zeigt die Änderungen im Spiel.
- Schaufenster, Schilder, Dächer, Linden, Bänke und parkende Wagen ergänzen die Straßen. Die parkenden Autos haben einfache Kollisionsflächen. Nur das persönliche Missionsfahrzeug lässt sich fahren.
- Sonnenlicht und Schatten, feuchter Asphalt mit Reifenspuren und ein neuer Himmel sind in beiden Profilen aktiv, sofern der Treiber die Shader unterstützt. Plus zeigt zusätzlich mitlaufende Schatten für die Spielfigur und den Wagen sowie [[Modelle|Hafenlaternen]].
- Für einen Neubau ist jetzt Python 3 erforderlich. Das fertige Spiel startet wie bisher mit `./start.sh`.

### Messung mit aktivem Abendlicht

Dieselbe kurze Messstrecke wie in Version 0.1 auf dem Pentium 2020M mit Intel HD Graphics 2500. Der Test erfasst 179 Bilder ohne Bildschirmausgabe. Die Werte hängen auch von der aktuellen Systemlast ab.

| Profil | Fenster | mittlere Renderleistung | 95. Perzentil |
| --- | --- | --- | --- |
| Lite | 960 × 540 | 103,1 FPS | 15,54 ms |
| Plus | 1280 × 720 | 51,3 FPS | 24,68 ms |

Für diesen Laptop empfiehlt sich Lite. Plus liegt unter dem 60-FPS-Ziel. Auf einer GTX 1060 wurde bisher kein Test durchgeführt. Beim Nachladen und an den Grenzen der Schattenkarte können Details sichtbar wechseln. Die kurzen Messungen ersetzen keine längere Testfahrt.

[[003 - Grafik]] · [[Technik]] · [[Spieltest]]

## 0.3 · Freie Fahrt und drei neue Figuren

- **G** zeigt Franklin Salgado, Niko Orlow und Mara Voss. In [[Drei Perspektiven]] stehen ihre Vorgeschichten. Die neuen Aufträge und Texte gehören zum spielbaren Prolog. Die Kapitel in Bremen und Berlin sind [[Nullfracht|Drehbuchentwürfe]].
- **F1** öffnet die [[Tasten]]. Neu sind Ducken, Sprung, Handbremse, Rückblick, drei Kameradistanzen, Vollbild, Scheinwerfer und der Wechsel der Dämmerung.
- Die freie Fahrt umfasst 133.000 Kacheln mit je 256 m Kantenlänge. Die Rasterfläche beträgt 8.716,288 km² einschließlich Kulissen. Die 16 Stadtkerne sind schematisch. Der Prolog bleibt in Hamburg.
- Das Auto kann seitlich ausbrechen, auf Hindernisse reagieren und beim Bremsen nach vorn nicken. Die Räder rollen, die Vorderräder lenken. Weitere Grenzen stehen in [[Technik]].
- Himmel, Lichtstreuung, Klinker, Straßenränder, Windräder und Kleidung wurden überarbeitet. Das Plus-Profil ergänzt einen Bildfilter. Die Darstellung bleibt stilisiert. Die [[Galerie]] zeigt Bilder aus dem Spiel.

### Tests des Linux-Builds

Der Rust-Test, die C++-Physiktests und der Test bis zur Entscheidung im Prolog liefen durch. Die Stichprobenprüfung umfasste 6.052.224 Dreiecke. Alle 133.000 Kacheln wurden an ihren Grenzen geprüft. Die 16 Stadtzentren sind per Straße erreichbar.

Messung ohne VSync im versteckten Fenster auf dem Pentium 2020M mit Intel HD Graphics 2500. Pro Lauf wurden 179 Bilder auf der ersten Straße gemessen. Keine Messung einer vollständigen Fernfahrt oder auf einer GTX 1060.

| Profil | Fenster | mittlere Renderleistung | 95. Perzentil |
| --- | --- | --- | --- |
| Lite · Lauf 1 | 864 × 486 | 55,7 FPS | 24,04 ms |
| Lite · Lauf 2 | 864 × 486 | 71,9 FPS | 24,96 ms |
| Plus | 1280 × 720 | 23,7 FPS | 52,64 ms |

**60 FPS sind auf diesem Laptop nicht durchgehend erreicht.** Lite ist die empfohlene Einstellung. Die höhere Qualität von Plus kostet vor allem bei der Beleuchtung und der Nachbearbeitung Zeit. Die automatische Messung ersetzt keine manuelle Prüfung aller Tasten.

[[004 - Physik und Spielwelt]] · [[Spieltest]] · [[Modelle]]

## 0.4 · Die Nachtschicht

- Die Entscheidung aus [[Nullfracht]] bestimmt, wer in Bremen ermittelt. Acht Stationen, Lesepausen und zwei neue Schlussbilder führen durch [[Kanal 09]].
- [[Modelle|Blender 5.3.1]] exportiert die Rösterei mit 5.540 und das Funkhaus mit 6.599 Dreiecken. Der erneute Export aus der gespeicherten Szene war bytegleich. Die beiden Häuser ersetzen generische Blöcke in der bestehenden Welt. Die Kartengrenzen bleiben gleich.
- [[Spielablauf|Stürze und Zeitfahrten]] funktionieren über die neuen [[Tasten]]. Die Kamera lässt sich zum Mast hochschwenken. Hamburger Häuser außerhalb des Blickfelds werden beim Zeichnen übersprungen. Der Himmel wird nur in der sichtbaren Tiefe gezeichnet.
- Der Build prüft Physik, 133.000 Kacheln, beide Einstiege in Bremen, Zielpositionen und Tore. Der Missionstest setzt die Figur direkt an die neuen Ziele. Die [[Galerie]] zeigt Bilder aus dem Grafiktest.

### Vergleich auf Intel HD Graphics 2500 mit Mesa

| Profil | 0.3 FPS | 0.4 FPS | 0.4 Bildzeit p95 |
|---|---:|---:|---:|
| Lite, 864 × 486 | 42,1 | 53,2 | 26,19 ms |
| Plus, 1280 × 720 | 18,6 | 20,5 | 51,02 ms |

Je ein Durchlauf der Hamburger Testsequenz pro Version und Profil. Die Last des Rechners beeinflusst die Messung. Die später aufgenommenen Stadtbilder sind außerhalb der Zeitmessung. Stabile 60 FPS und die Leistung auf einer GTX 1060 sind offen.

## 0.5 · Schießstand am Hafen

- Drei eigene Waffenmodelle, Ich-Perspektive, Zoom, Rückstoß, synthetische Schussgeräusche, Trefferanzeige und Zeitrunde. Siehe [[Tasten]].
- [[Modelle|Abendpanorama, fotografierte Materialien und Betonbarrieren]]. In Plus wachsen stärker verzweigte Bäume an den Straßen. Für PNG-Texturen braucht der Build libpng.
- Der Testlauf auf Intel HD Graphics 2500 ergab 52,0 FPS in Lite und 19,4 bis 20,5 FPS in Plus. Diese Werte betreffen die Hamburger Testfahrt. Die späteren Aufnahmen des Schießstands zählen nicht zur Messung.
- Die Tests prüfen unter anderem Magazinwechsel, das Zeitlimit, Zielreihenfolge und deaktivierte Scheiben außerhalb des Schießstands.

## 0.6 · Side B

Englische Spieloberfläche und 22 vorproduzierte Dialogabschnitte. Animierter Kofferraum, Seitentür, Blinklicht, Zielfernrohr und Aufstehen. Die optionalen Beweisstücke erweitern beide Enden. [[Spieltest]] beschreibt die Browsersteuerung.

## 0.7 · Hafenwohnung und Werkstatt

- Zwei wiederverwendbare Innenräume mit Möbelkollisionen und zwei abspielbaren Nachrichten. Die Testfahrt prüft beide Raumkennungen und gesammelten Hinweise.
- Drei Fahrzeugvarianten, fünf Waffen, ein Hechtsprung und neue Aufprallreaktionen. [[Tasten]] enthält die Bedienung.
- Die native Aufnahme umfasst 884 gerenderte Bilder bei 24 Bildern pro Sekunde. Der separate Playwright-Test hat 916 Simulationsschritte durchlaufen. Die Grafik ist weiterhin stilisiert. Das Leistungsziel auf Intel Iris wurde nicht gemessen.
- [[Entwicklungsablauf]] erklärt das Browserlabor, die Projektwerkzeuge und den Vergleich mit anderen Open-Source-Spielen. Das Promptarchiv ist um [[010 - Räume und Plugins]] und die vorherigen Ergänzungen gewachsen.

## 0.8 · Licht und Bewegung

- Neue Blender-Materialien, Schreibtischleuchte, Kontaktschatten und detailliertere Einrichtung. Größere Untertitel und weniger Hinweise bei Sprachausgabe.
- Gewichtsabhängige Gelenke, Körperkontakte, Wandgleiten und Bodenreibung. Tests für Kopfkontakt und Rückprall.
- Öffentliche Builds enthalten keine privaten Materialkarten. GitHub Actions prüft den Code ohne diese Daten. Der lokale Aufnahmebefehl ist `python3 Tests/tour.py && python3 Tests/video.py --tour`.

## 0.8 · T15, 22. Dezember 2026

- [[012 - Umzug auf den T15]] und [[T15]] dokumentieren die Übergabe. Das Projekt läuft lokal mit dem privaten Materialpaket.
- Sturzphysik verwendet die Abwärtsgeschwindigkeit vor dem Bodenkontakt. Bei 8 m/s prüfen zwei Startabstände den Rückprall beider Knöchel. Fahrzeugkontakt und Aufstehen bleiben Teil des Tests.
- Playwright hat in Lite und Plus je 36 Zustände erfasst. Die native Tour mit Wohnung, Funkwerkstatt, Fahrt und Hechtsprung lief bis zum Ende.
- Kurzer Render-Test auf i5-1145G7 mit Iris Xe nach der Physikänderung. Lite 367,6 FPS bei 6,31 ms p95, Plus 228,0 FPS bei 7,70 ms p95. Die längere Messfahrt und die Messung auf dem ursprünglichen Zielgerät bleiben offen.
- GLB-Export der beiden Blender-Schauplätze strukturell geprüft. Import und Kollisionen in Unreal bleiben offen.

## 0.9 · Fensterlicht und Fahrzeugkontakt

- [[013 - Grafik und Werkzeuge]] dokumentiert den Auftrag. In Plus fällt Abendlicht durch die Fensterstreben auf den Boden. Streiflicht folgt Blickrichtung und Material.
- Beim Kontakt mit einem Fahrzeug bleibt die Bewegung entlang der Karosserie erhalten. Die Positionskorrektur erzeugt keinen zusätzlichen Rückstoß. Tests prüfen drei Fahrzeugwinkel.
- Die Innenraumtexte verwenden wieder Transparenz. Playwright hat in beiden Profilen jeweils 36 Zustände im Hauptlauf und zehn im Raumtest erfasst. Die Aufnahmen zeigen in beiden Räumen wieder lesbare Schrift.
- Kurzer Render-Test auf Iris Xe. Lite 493,9 FPS bei 5,31 ms p95, Plus 206,5 FPS bei 9,24 ms p95. Die längere Messfahrt bleibt offen.
- Lokale Gameplay-Tour mit zwei Hinweisen, Kurvenfahrt, Bremsung und Hechtsprung. 1.018 Bilder bei 24 Bildern pro Sekunde mit Ton unter `Videos/Gameplay-09.mp4`.

## 0.10 · Nachtschicht in Nordhafen und Osthafen

[[014 - Nordhafen]] · [[Tasten]] · [[Spieltest]]

- Zwei Hafenaufträge mit Funkabgleich, pendelnder Kranlast und zwei Ausgängen. In Osthafen folgt die Flucht zum Anleger. Das Raster wuchs von 133.000 auf 160.000 Felder. 18 Ziele sind anwählbar.
- Blender liefert den Portalkran für das laufende Spiel und für die separate Unreal-Szene. Die Plus-Darstellung nutzt Wasserreflexe, gefilterte Schatten und einen beweglichen Lichtkegel. Der Editor hat Nordhafen gespeichert und die beiden Kräne nach erneutem Laden erkannt.
- Beim Abbiegen bleibt mehr Haftung zum Lenken übrig. Die Karosserie kann sich bei leichtem Kontakt von der Ecke lösen. Hindernisse bremsen weiterhin. Die Laufbewegung nutzt 48 Phasen. Die Sturzsimulation dämpft die Bewegung entlang der Gelenke.
- Das Spiel unterstützt `--fullscreen` und F11. SDL meldete im Test ohne Bildschirm erfolgreich Vollbild und danach Fenstermodus.
- Alle sechs Playwright-Läufe bestanden. Je Profil waren es 36 Zustände im Hauptlauf, zehn im Raumtest und 133 im Hafentest. Kurzer Render-Test auf Iris Xe in den Fensterauflösungen, Lite 287,6 FPS bei 8,68 ms p95 und Plus 150,2 FPS bei 12,82 ms p95. Die Werte sagen wenig über die Bildrate bei längeren Fahrten in Desktopauflösung aus.

## 0.11 · Unreal Engine 5.9

[[015 - Unreal Engine]] · [[Unreal/README|Spielstart und Steuerung]]

- Der Standardstart nutzt UnrealEditor im Spielmodus mit Vulkan. Der Gameplay-Code läuft im C++-Modul FallenUE. Für die Spielfiguren, den Verkehr mit parkenden Autos, die Kranlast und die Welt übernimmt es eigene Geometrie und Physik aus 0.10. Die frühere Fassung startet über `./start.sh --legacy`.
- Blender liefert neue abgerundete Poller mit Ankerbolzen. Die Szene verwendet ein Material mit dem privaten Stahlbild, bewegtes Wasser, Sonnenlicht und atmosphärischen Dunst. Die Verfolgerkamera federt seitliche Bewegungen beim Lenken ab.
- Die native Tour hat den Nordhafen, eine Kurve, Sprint, Sturz, Aufstehen, den Hinweis in der Wohnung, die Reise zum Osthafen und den Schießstand geprüft. Zusätzlich hat das Modul 18 Kurvenfälle, alle Reiseziele, die Prolog-Wegpunkte und die Flucht zum Anleger simuliert. Playwright hat 15 Bilder aus der Tour auf Kontrast und Bildwechsel geprüft.
- Lokal unter `Videos/The-Fallen-UE59.mp4` liegen 883 Bilder der Unreal-Spielansicht mit einer Tonspur aus 23 protokollierten Spielereignissen. Die Laufzeit auf dem T15 im sichtbaren Vollbild ist noch nicht vermessen.
- Entwicklungsstand mit vereinfachten Menüs und Reisezielen. Die komplette Handlung, die manuelle Eingabe an allen Geräten und ein eigenständiges Auslieferungspaket sind noch nicht abschließend geprüft.
