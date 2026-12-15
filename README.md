# Gaienhofen Total Action VI

[![Überflug über den Campus und animierter Spieltitel](docs/images/Intro.webp)](https://github.com/pixelpuxel/gaienhofen-total-action-vi/releases/latest/download/Gaienhofen-Intro.mp4)

## [▶ Für Windows herunterladen](https://github.com/pixelpuxel/gaienhofen-total-action-vi/releases/latest/download/Gaienhofen-Total-Action-VI-Windows-x64.zip)

**Windows 10 oder 11 · 64 Bit · DirectX 11**

ZIP entpacken, **Gaienhofen Total Action VI.exe** öffnen und mit **W** loslaufen. Du spielst offline, ohne Launcher oder Anmeldung.

[Spielszenen ansehen](https://github.com/pixelpuxel/gaienhofen-total-action-vi/releases/latest/download/Gaienhofen-Gameplay.mp4) · [Mac mit M-Chip](https://github.com/pixelpuxel/gaienhofen-total-action-vi/releases/latest/download/Gaienhofen-Total-Action-VI-macOS-arm64.zip) · [Installation per KI](#installation-per-ki) · [Unreal-Projekt](#unreal-engine)

![Das rote Coupé im Spiel](docs/images/Sportwagen.jpg)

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

**Schaffst du es in unter zwei Minuten?** Die Windows-Testfahrt schafft 1:45,0. Gib nach der Runde die Tastatur weiter. Mit **N** startet die Revanche.

Lieber auf Schatzsuche? Lass den Brief erst mal liegen. Auf dem Campus warten **acht goldene Taler**. Tipp für die Suche an der Brücke – du kannst oben drüber und unten durch.

## Spielen auf Windows

1. Lade die [Windows-ZIP](https://github.com/pixelpuxel/gaienhofen-total-action-vi/releases/latest/download/Gaienhofen-Total-Action-VI-Windows-x64.zip) herunter. Der grüne „Code“-Knopf auf GitHub enthält die Projektdateien für Entwickler.
2. Rechtsklick auf das ZIP-Archiv, **Alle extrahieren** auswählen und den neuen Ordner öffnen.
3. Doppelklick auf **Gaienhofen Total Action VI.exe**. Drücke **F11** für Vollbild, **H** für den Auftrag und **Esc** zum Beenden.

Die EXE ist ein eigenständiges Direct3D-Spiel. Sie braucht keine Installation mit Administratorrechten. Die Windows-Datei ist nicht digital signiert. Bei einer Warnung lass den Windows-Schutz eingeschaltet. Ein eigener Bau mit Visual Studio ist [weiter unten](#selbst-bauen) beschrieben. Die [Release-Seite](https://github.com/pixelpuxel/gaienhofen-total-action-vi/releases/latest) enthält die SHA-256-Prüfsummen für beide Plattformen.

### Echte Bilder aus der Windows-Version

| Der Auftrag | Der Wagen |
| --- | --- |
| ![Windows-Start auf der Terrasse](docs/images/windows/Start.jpg) | ![Einsteigen beim Schloss](docs/images/windows/Wagen.jpg) |
| ![Boot auf dem See](docs/images/windows/Boot.jpg) | ![Seepost zugestellt](docs/images/windows/Ziel.jpg) |

## Spielen auf dem Mac

Entpacke die [Mac-ZIP](https://github.com/pixelpuxel/gaienhofen-total-action-vi/releases/latest/download/Gaienhofen-Total-Action-VI-macOS-arm64.zip) und ziehe **Gaienhofen Total Action VI** in den Programme-Ordner. Die Metal-App ist für Apple Silicon ab macOS 13 gebaut. Sie ist lokal signiert und nicht von Apple notarisiert. Falls macOS den Start blockiert, lass den Schutz eingeschaltet. Du kannst sie mit Xcode aus dem Quellcode bauen.

## Installation per KI

Kopiere den folgenden Auftrag in einen Agenten, der auf deinem Computer Programme installieren darf.

```text
Installiere Gaienhofen Total Action VI von
https://github.com/pixelpuxel/gaienhofen-total-action-vi
Prüfe zuerst Betriebssystem und Prozessor. Verwende nur das neueste stabile
Release dieses Repositories. Lade SHA256SUMS und das passende Archiv daraus.
Windows 10/11 x64 mit DirectX 11 → Gaienhofen-Total-Action-VI-Windows-x64.zip
Mac mit Apple Silicon ab macOS 13 → Gaienhofen-Total-Action-VI-macOS-arm64.zip
Bei anderem System bitte abbrechen und erklären, was fehlt.
Vergleiche SHA-256 mit dem Eintrag für das Archiv. Bei Abweichung abbrechen.
Entpacke es in einen neuen Ordner und prüfe den Inhalt.
Windows: Kopiere das Spiel nach %LOCALAPPDATA%\Programs\Gaienhofen Total Action VI
und erstelle eine Verknüpfung zur EXE im Startmenü.
Mac: Prüfe die App mit codesign --verify --deep --strict und kopiere sie
nach ~/Applications. Die Mac-Signatur ist ad hoc, die Windows-EXE unsigniert.
Nichts überschreiben, keine Adminrechte verwenden und Schutzfunktionen
eingeschaltet lassen. Bei einer Sperre bitte anhalten und die Meldung erklären.
Starte sonst das Spiel und zeig mir die Steuerung für die erste Mission.
```

## Steuerung

| Taste | Im Spiel |
| --- | --- |
| **W A S D** | Laufen, lenken, Gas geben und rückwärts fahren |
| **Umschalt** | Sprinten |
| **Leertaste** | Intro überspringen, springen oder bremsen |
| **E** | Einsteigen oder aussteigen. Mit dem Boot zuerst an einen Steg fahren |
| **Pfeiltasten** | Umschauen. Unter Windows und macOS geht auch Ziehen mit der Maus, in Unreal genügt eine Mausbewegung |
| **C** | Kameraabstand wechseln |
| **H** / **P** | Auftrag lesen / Pause |
| **L** | Lageplan mit zwölf Stationen |
| **F** / **M** | Acht Fotoansichten / Luftbild öffnen oder zur Spielfigur zurück |
| **A D** / **W S** | In der Luftansicht drehen / zoomen. Die Uhr wartet |
| **R** / **N** | Figur oder Fahrzeug zurücksetzen / neue Runde |
| **F11** | Vollbild in der Windows-App |
| **I** / **Esc** | Intro erneut abspielen / beenden |

Windows und Mac speichern Bestzeit und Taler lokal. In Unreal gelten sie für die laufende Sitzung.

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

## Selbst bauen

Entpacke den Quellcode aus dem [Release](https://github.com/pixelpuxel/gaienhofen-total-action-vi/releases/latest) oder klone das Projekt. Die beiden eigenständigen Spiele verwenden denselben C++-Code für die Karte, die Figuren, die Fahrzeuge und die Mission.

- **Windows x64** · Installiere Visual Studio 2022 oder die Build Tools mit „Desktopentwicklung mit C++“ und dem Windows SDK. Starte `Windows\build.cmd`. Die EXE liegt danach in `Windows\Build`. Mit `Windows\build.cmd test` laufen auch die Streckentests und eine Direct3D-Testfahrt mit fünf Bildschirmaufnahmen. [Windows-Testläufe auf GitHub](https://github.com/pixelpuxel/gaienhofen-total-action-vi/actions/workflows/windows.yml)
- **Apple Silicon** · Führe mit Xcode und den Metal-Werkzeugen `./Mac/build.sh` im Projektordner aus. Die App liegt danach direkt neben dem Projekt.

## Unreal Engine

Das separate [Unreal-Projekt](Seefahrt.uproject) nutzt Unreal Engine 5.9. Der erste Aufbau erzeugt das C++-Modul und das Material und startet das Spiel im Spielmodus des Unreal Editors.

- Unter **Windows** benötigst du die Engine, Visual Studio mit „Spieleentwicklung mit C++“ und das Windows SDK. Öffne [Unreal-Start.cmd](Unreal-Start.cmd). Der Windows-Test auf GitHub prüft die eigenständige EXE. Der Unreal-Start unter Windows ist noch ungetestet.
- Auf dem **Mac** brauchst du die Engine, Xcode und die Metal-Werkzeuge. Starte im Projektordner `./Unreal-Start.command`.
- Bei einem eigenen Installationsort setze `UE_ROOT` auf das Versionsverzeichnis mit dem Unterordner `Engine`. Der optionale Schalter `-SeeTest` spielt die Strecke automatisch durch und legt die Aufnahmen unter `Saved` ab.

Für die Bearbeitung öffnest du nach dem ersten Aufbau die Projektdatei und drückst **Play**. Erst beim Start entstehen die Gebäude, Wege, Bäume und Fahrzeuge in der Entry-Map. Die Windows-Galerie stammt aus der Direct3D-Fassung. Die anderen Bilder und Filme zeigen die Metal-Fassung. Licht, Wasser und Farben können sich unterscheiden.

### Einen eigenen Kurs bauen

- [SeeMissions.h](Source/Seefahrt/SeeMissions.h) enthält die Strecke in Metern. Für einen ersten Versuch ändere die Position eines Bojentors. Startpunkt, Fahrzeugwechsel und Ziel müssen erreichbar bleiben.
- Für einen weiteren Kurs kannst du `Seepost` als Vorlage für eine neue Route nehmen und sie in [SeeGame.h](Source/Seefahrt/SeeGame.h) als Basis von `Scene` auswählen. Passe die Hinweise in [SeeHud.h](Source/Seefahrt/SeeHud.h) und die Testfahrt in [SeeFlightTest.h](Source/Seefahrt/SeeFlightTest.h) an. Bisher ist ein Auftrag spielbar.
- [SeeCampus.inl](Source/Seefahrt/SeeCampus.inl) beschreibt die Geländeebenen, [SeeTrees.inl](Source/Seefahrt/SeeTrees.inl) die Bäume und [SeeMode.cpp](Source/Seefahrt/SeeMode.cpp) die Anbindung an Unreal.
- `./Tests/check.sh` prüft Intro, Steuerung, Brückenhöhe und eine komplette Fahrt mit simulierten Tasteneingaben. Nach dem Bau der Mac-App erzeugt `./Mac/capture.sh` neue Aufnahmen im Ordner `Ansichten`.

## Vorbilder

Für dieses unabhängige Spiel wurden die Außenansichten nach dem [Schulcampus](https://schloss-gaienhofen.de/schulcampus/), dem [Campuspfad](https://schloss-gaienhofen.de/campuspfad/), der [Sportanlage](https://schloss-gaienhofen.de/sportplatz-sanierung/) und dem [Marstall](https://schloss-gaienhofen.de/sanierung-des-marstallgebaeudes/) selbst modelliert. Die [Terrasse](https://schloss-gaienhofen.de/wp-content/uploads/2021/09/Einweih13-scaled.jpg) und die [Gegenansicht der Brücke](https://schloss-gaienhofen.de/wp-content/uploads/2026/09/Jubilaeum80-2026-09-18.jpg) halfen bei der Anordnung der Ebenen.

Wege, Höhen, Entfernungen und Ufer sind für das Spiel angepasst. Die Gebäude sind nur von außen zu erkunden. Figuren und Geschichte sind erfunden. Das Spiel ist ein unabhängiges Freizeitprojekt ohne Verbindung zur Schule oder zu Rockstar Games.
