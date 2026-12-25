# GodPlanets

**Spiele deine VGA-Planets-Partien auf dem eigenen PC: der klassische VGA Planets Assistant (VPA) und die
Spieleverwaltung in einem Programm, für Windows und Linux.** Gebaut mit der freien Spiele-Engine
[Godot](https://godotengine.org).

English: [README.md](README.md) · Download: [Releases](https://github.com/quapla/GodPlanets/releases)

GodPlanets holt deinen Zug von **planets.nu** oder PlanetsCentral, startet VPA zum Spielen und schickt den fertigen Zug
zurück. Es arbeitet auch mit Ergebnisdateien von THost und PHost. Sonst muss nichts installiert werden.

![Suite](documentation/images/suite.png)

| Karte und Schiffsschirm | Planetenverwaltung (Alt-R) |
|---|---|
| ![Karte](documentation/images/map.png) | ![Planetenverwaltung](documentation/images/mgr.png) |

*Die Spiele auf den Bildern sind erfunden.*

## Loslegen

1. `GodPlanets-…-Windows.zip` oder `GodPlanets-…-Linux.tar.gz` bei den
   [Releases](https://github.com/quapla/GodPlanets/releases) herunterladen und in einen eigenen Ordner entpacken.
2. `GodPlanets.exe` starten (Linux: `GodPlanets.x86_64`) und die Sprache wählen. Die Anleitung öffnet sich von selbst.
3. **Neues Spiel** anklicken. Für planets.nu brauchst du Benutzername, Passwort und die Nummer des Spiels. Das Passwort
   wird nicht gespeichert.

Für ein Update GodPlanets schließen und `GodPlanets-…-Windows-Update.zip` über den Ordner entpacken.

**Gut zu wissen**
- Die Planetenverwaltung arbeitet von Haus aus automatisch: In jedem neuen Zug stellt sie beim Start von VPA Steuern,
  Gebäude und Friendly Codes ein. In Alt-R schaltet `A` das Spiel auf manuell, `K` nimmt einen Planeten aus.
- Das Programm ist nicht signiert, Windows kann beim ersten Start warnen.
- Es läuft in echten planets.nu-Spielen. THost und PHost sind nur mit erfundenen Spielen geprüft. Bitte zuerst mit
  Kopien der Spielordner testen.

## Woher es kommt

GodPlanets setzt [VPA64](https://github.com/quapla/VPA64) fort. Fassung 4.1.85 wurde von
Pascal nach C++ übersetzt und mit dem Original verglichen; seit V1.0.2 geht es hier im C++-Code weiter. c2nu von
Stefan Reuther (mit Änderungen) läuft als GDScript. Bildschirme, Tasten und Dateiformate sind die von VPA64.

## Bekannte Fehler

Zurzeit sind keine offenen Fehler bekannt. Was dir auffällt, bitte unter [Issues](https://github.com/quapla/GodPlanets/issues) melden.

## Bauen

Siehe [documentation/BUILD.md](documentation/BUILD.md).

## Autoren und Lizenzen

Rewrite (C) 2026 by Steffen Frey (Quapla). VPA (c) 1993-98 Alex V. Ivlev, 2002-23 VPA Team. c2nu, c2connect und die
PHost-Teile aus PCC2: Stefan Reuther & Mitwirkende. Korrekturen aus VPA-Linux: Pablo Romano Gómez. Kleine Schrift:
Little Character von S M Astrid Bin. Bilder: Planets VCR Sim von Kecupo, mit seiner Erlaubnis.

Mozilla Public License 2.0, einige Teile unter den Lizenzen ihrer Autoren: [LICENSES.md](LICENSES.md). VGA Planets ist
von Tim Wisseman und nicht enthalten.
