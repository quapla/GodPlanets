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

Für ein Update genügt `GodPlanets-…-Windows-Update.zip`: einfach über den Ordner entpacken.

**Gut zu wissen**
- Die Planetenverwaltung arbeitet von Haus aus automatisch: In jedem neuen Zug stellt sie beim Start von VPA Steuern,
  Gebäude und Friendly Codes ein. In Alt-R schaltet `A` das Spiel auf manuell, `K` nimmt einen Planeten aus.
- Das Programm ist nicht signiert, Windows kann beim ersten Start warnen.
- Fassung 1.0.0 wurde mit erfundenen Spielen gegen VPA64 verglichen, nicht mit echten Hosts oder Servern. Bitte zuerst
  mit Kopien der Spielordner testen.

## Woher es kommt

GodPlanets setzt [VPA64](https://github.com/quapla/VPA64) fort. Die Pascal-Quellen von VPA64 4.1.85 (`original/`) werden
Anweisung für Anweisung nach C++ übersetzt, das Ergebnis wird Bild für Bild mit dem Original verglichen. c2nu 0.4.45 von
Stefan Reuther (mit Änderungen) läuft als GDScript. Bildschirme, Tasten und Dateiformate sind die von VPA64.

## Bekannte Fehler

- Alt-B: Die Zeile „Tech levels“ zeigt immer 1.
- planets.nu: Ein im Browser gesetzter Megacredit-Transfer zählt doppelt, wenn das Schiff in VPA auf Tow umgestellt wird.
- planets.nu: Der Kampfsimulator kennt die Sonderregeln des Bloodfang Corruptor nicht.
- planets.nu: Die Einstellung für die höchste Native-Steuer der Cyborg wird nicht gelesen.
- planets.nu, eine Rasse spielt mehrfach mit: Meldungen von Sensor Sweep und Distress Call werden dem ersten Spieler
  dieser Rasse zugeordnet.

## Bauen

Siehe [documentation/BUILD.md](documentation/BUILD.md).

## Autoren und Lizenzen

Rewrite (C) 2026 by Steffen Frey (Quapla). VPA (c) 1993-98 Alex V. Ivlev, 2002-23 VPA Team. c2nu, c2connect und die
PHost-Teile aus PCC2: Stefan Reuther & Mitwirkende. Korrekturen aus VPA-Linux: Pablo Romano Gómez. Kleine Schrift:
Little Character von S M Astrid Bin.

Mozilla Public License 2.0, einige Teile unter den Lizenzen ihrer Autoren: [LICENSES.md](LICENSES.md). VGA Planets ist
von Tim Wisseman und nicht enthalten.
