# Gaienhofen Total Action VI

[![Überflug über den Campus und animierter Spieltitel](docs/images/Intro.webp)](https://github.com/pixelpuxel/gaienhofen-total-action-vi/releases/latest/download/Gaienhofen-Intro.mp4)

**[Auf dem Mac spielen](https://github.com/pixelpuxel/gaienhofen-total-action-vi/releases/latest/download/Gaienhofen-Total-Action-VI-macOS-arm64.zip)** · [Intro ansehen](https://github.com/pixelpuxel/gaienhofen-total-action-vi/releases/latest/download/Gaienhofen-Intro.mp4) · [Installation per KI](#installation-per-ki) · [Unreal-Projekt öffnen](#unreal-engine)

## Der letzte Brief

Auf dem Bodensee dümpeln die Boote an der Startlinie. Die Regatta sollte längst laufen. Dann entdeckst du am Schloss einen Umschlag mit einem goldenen Siegel. **VI.** Darin steckt das fehlende Startsignal.

Du stehst auf der anderen Seite der Schlossbrücke. Unten wartet der rote Flitzer, am Steg ein gelbes Motorboot. Sobald du den Brief einsammelst, läuft die Uhr.

| Über die Schlossbrücke | Am Schlossportal |
| --- | --- |
| ![Der erste Blick von der Terrasse](docs/images/original/Start.jpg) | ![Schlossportal](docs/images/original/Portal.jpg) |
| ![Die Brücke und die Boulderwand](docs/images/original/Schlossbruecke.jpg) | ![Die Terrasse](docs/images/original/Terrasse.jpg) |

## Auftrag 01 · Seepost

1. **Lauf los.** Halte **W**, sprinte mit **Umschalt** und folge dem goldenen Pfeil über die Brücke. Am Schloss nimmst du rechts die Treppe nach unten.
2. **Steig ein.** Drücke **E** neben dem roten Wagen. Fahr durch alle **acht Tore**. Vor engen Kurven kurz die **Leertaste** antippen.
3. **Wechsle aufs Wasser.** Steig am Hafen mit **E** aus und lauf auf dem Steg zum gelben Boot. Drücke wieder **E**. Hinter dem **fünften Bojentor** stoppt die Uhr.

| Am Ufer | Die letzten Bojen |
| --- | --- |
| ![Der rote Wagen am See](docs/images/Uferfahrt.jpg) | ![Im Motorboot auf dem See](docs/images/Regatta.jpg) |

**Schaffst du es in unter zwei Minuten?** Der Testfahrer braucht 1:50,81. Gib nach der Runde die Tastatur weiter. Mit **N** startet die Revanche.

Lieber auf Schatzsuche? Lass den Brief erst mal liegen. Auf dem Campus warten **acht goldene Taler**. Tipp für die Suche an der Brücke – du kannst oben drüber und unten durch.

## Auf dem Mac spielen

Der [Download für Apple Silicon](https://github.com/pixelpuxel/gaienhofen-total-action-vi/releases/latest) enthält die fertige Metal-App für Macs mit M-Chip ab macOS 13. Du brauchst dafür weder Unreal noch ein Konto. Entpacke die ZIP-Datei, ziehe **Gaienhofen Total Action VI** in deinen Programme-Ordner und öffne das Spiel.

Die App ist lokal signiert und nicht von Apple notarisiert. macOS kann den Start einer heruntergeladenen Kopie blockieren. Lass die Schutzfunktionen eingeschaltet. Mit Xcode und den Metal-Werkzeugen kannst du die App aus dem [Quellcode der Version](https://github.com/pixelpuxel/gaienhofen-total-action-vi/releases/latest) selbst bauen. Öffne dafür im entpackten Projektordner ein Terminal und führe `./Mac/build.sh` aus.

### Installation per KI

Kopiere den folgenden Auftrag in einen Agenten, der auf deinem Mac Programme installieren darf.

```text
Installiere Gaienhofen Total Action VI von
https://github.com/pixelpuxel/gaienhofen-total-action-vi
Prüfe zuerst, ob ich einen Mac mit Apple Silicon und macOS 13 oder neuer habe.
Lade aus demselben neuesten GitHub-Release die Dateien SHA256SUMS und
Gaienhofen-Total-Action-VI-macOS-arm64.zip. Vergleiche die SHA-256-Prüfsumme.
Bei Abweichung abbrechen. Entpacke die App in einen neuen temporären Ordner
und prüfe sie mit codesign --verify --deep --strict. Die Signatur ist ad hoc.
Kopiere die App nach ~/Applications, ohne etwas zu überschreiben.
Starte das Spiel und erkläre mir die ersten Schritte. Verwende kein sudo,
entferne keine Quarantäne und lass die macOS-Schutzfunktionen aktiv.
Falls macOS den Start blockiert, erkläre mir den lokalen Bau mit Xcode.
```

## Steuerung

| Taste | Im Spiel |
| --- | --- |
| **W A S D** | Laufen, lenken, Gas geben und rückwärts fahren |
| **Umschalt** | Sprinten |
| **Leertaste** | Intro überspringen, springen oder bremsen |
| **E** | Einsteigen oder aussteigen. Mit dem Boot zuerst an einen Steg fahren |
| **Pfeiltasten** | Umschauen. In der Mac-App geht auch Ziehen mit der Maus, in Unreal genügt eine Mausbewegung |
| **C** | Kameraabstand wechseln |
| **H** / **P** | Auftrag lesen / Pause |
| **L** | Lageplan mit zwölf Stationen |
| **F** / **M** | Acht Fotoansichten / Luftbild öffnen oder zur Spielfigur zurück |
| **A D** / **W S** | In der Luftansicht drehen / zoomen. Die Uhr wartet |
| **R** / **N** | Figur oder Fahrzeug zurücksetzen / neue Runde |
| **I** / **Esc** | Intro erneut abspielen / beenden |

Die Mac-App merkt sich deine Bestzeit und die Taler. In Unreal gelten sie für die laufende Sitzung.

## Rundgang am See

Die ersten Aufnahmen der Mac-Version zeigen die Wege und die beiden Ebenen am Schloss.

| Campus | Sportplatz |
| --- | --- |
| ![Campus vom See](docs/images/original/Campus.jpg) | ![Rundbahn und Sportplatz](docs/images/original/Sportplatz.jpg) |
| ![Boulderwand unter der Brücke](docs/images/original/Boulderwand.jpg) | ![Melanchthonkirche](docs/images/original/Kirche.jpg) |
| ![Lageplan](docs/images/original/Lageplan.jpg) | ![Übersicht der ersten Spielansichten](docs/images/original/Uebersicht.jpg) |

### Neue Ansichten mit überarbeiteten Bäumen

| Von der Terrasse | Vom Sportplatz |
| --- | --- |
| ![Spielstart](docs/images/Spielstart.jpg) | ![Brücke und Schloss](docs/images/Brueckenblick.jpg) |
| ![Schloss mit Herbstlaub](docs/images/Herbst.jpg) | ![Sportanlage und Ufer](docs/images/Spielfeld.jpg) |
| ![Weg zum Auto](docs/images/Zum-Wagen.jpg) | ![Auf der Brücke](docs/images/Auf-der-Bruecke.jpg) |
| ![Am Steg](docs/images/Am-Steg.jpg) | ![Vom See aus gesehen](docs/images/Vom-See.jpg) |

## Unreal Engine

Das C++-Projekt [Seefahrt.uproject](Seefahrt.uproject) ist für Unreal Engine 5.9 eingerichtet. Auf dem Mac brauchst du zusätzlich Xcode und die Metal-Werkzeuge. Starte im Projektordner `./Unreal-Start.command`. Beim ersten Lauf werden das Modul und das Material gebaut. Anschließend öffnet sich die Spielwelt im Spielmodus des Unreal Editors. Für eine eigene Installation setze `UE_ROOT` auf das Versionsverzeichnis mit dem Unterordner `Engine`.

Für die Bearbeitung öffnest du nach dem ersten Aufbau die Projektdatei und drückst **Play**. Erst beim Start entstehen die Gebäude, Wege, Bäume und Fahrzeuge in der Entry-Map. Die beiden Fassungen teilen sich die Spielwelt und die Regeln. Die Bilder oben stammen aus der Metal-Fassung. Licht, Wasser und Farben können sich unterscheiden.

### Einen eigenen Kurs bauen

- [SeeMissions.h](Source/Seefahrt/SeeMissions.h) enthält die Strecke in Metern. Für einen ersten Versuch ändere die Position eines Bojentors. Startpunkt, Fahrzeugwechsel und Ziel müssen erreichbar bleiben.
- Für einen weiteren Kurs kannst du `Seepost` als Vorlage für eine neue Route nehmen und sie in [SeeGame.h](Source/Seefahrt/SeeGame.h) als Basis von `Scene` auswählen. Passe die Hinweise in [SeeHud.h](Source/Seefahrt/SeeHud.h) und die Testfahrt in [SeeFlightTest.h](Source/Seefahrt/SeeFlightTest.h) an. Bisher ist ein Auftrag spielbar.
- [SeeCampus.inl](Source/Seefahrt/SeeCampus.inl) beschreibt die Geländeebenen, [SeeTrees.inl](Source/Seefahrt/SeeTrees.inl) die Bäume und [SeeMode.cpp](Source/Seefahrt/SeeMode.cpp) die Anbindung an Unreal.
- `./Tests/check.sh` prüft Intro, Steuerung, Brückenhöhe und eine komplette Fahrt mit simulierten Tasteneingaben. Nach dem Bau der Mac-App erzeugt `./Mac/capture.sh` neue Aufnahmen im Ordner `Ansichten`.

## Vorbilder

Für dieses unabhängige Spiel wurden die Außenansichten nach dem [Schulcampus](https://schloss-gaienhofen.de/schulcampus/), dem [Campuspfad](https://schloss-gaienhofen.de/campuspfad/), der [Sportanlage](https://schloss-gaienhofen.de/sportplatz-sanierung/) und dem [Marstall](https://schloss-gaienhofen.de/sanierung-des-marstallgebaeudes/) selbst modelliert. Die [Terrasse](https://schloss-gaienhofen.de/wp-content/uploads/2021/09/Einweih13-scaled.jpg) und die [Gegenansicht der Brücke](https://schloss-gaienhofen.de/wp-content/uploads/2026/09/Jubilaeum80-2026-09-18.jpg) halfen bei der Anordnung der Ebenen.

Wege, Höhen, Entfernungen und Ufer sind für das Spiel angepasst. Die Gebäude sind nur von außen zu erkunden. Figuren und Geschichte sind erfunden. Das Spiel ist ein unabhängiges Freizeitprojekt ohne Verbindung zur Schule oder zu Rockstar Games.
