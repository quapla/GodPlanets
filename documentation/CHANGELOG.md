# Änderungen

## 1.0.0 (23.12.2026)

- **Übernommen bis VPA64 4.1.85** (Kennungen: UEBERNAHME_4.1.85.md). Ab jetzt wird in GodPlanets entwickelt.
- planets.nu: Eine Rasse kann mehrfach mitspielen („Birds 2“); c2nu 0.4.45.
- Neu aus VPA64: Planetenverwaltung (Alt-R) mit Automatik zu Zugbeginn, Flucht über zwei Züge (Alt-Umschalt-E), Masse fremder Schiffe eintragen, Schlussbild im Simulator, Schlepp-Hinweise auf dem Schiffsschirm.
- Tasten: Alt-R öffnet die Planetenverwaltung; zufällige Codes jetzt mit Alt-Q, gleicher Code mit Strg-Q, Reichweite mit q.
- Randgen und Randmax sind entfallen; die Planetenverwaltung ersetzt sie. Eine vorhandene randmax.ini wird einmal eingelesen.
- Suite nach Fenster-Suite 0.60: vier Schritte; ein auf planets.nu fertig gemeldeter Zug bleibt fertig. Neu: „Tipps und Tricks“, Anleitung für GodPlanets.
- Die Version steht in Titelzeile, Überschrift und „Über …“.
- Linux wird mitgebaut (Weitergabe nur bei einem Release).

## 0.3.2 (23.12.2026)

- Neuer Name GodPlanets: Fenster, Programmdatei, Pakete. Innere Namen (Bibliothek `libgodplanet`, Namensraum, Projektordner) bleiben.

## 0.3.1 (23.12.2026)

- Behoben: Mit einer aus der VPA64 Suite übernommenen VPA64SUITE.INI (eigener Pfad bei Perl, C2nu, Vpa64 …) suchte die Suite externe Programme und meldete „c2nu ist nicht da“. Die eingebauten Programme gelten jetzt immer; nur `[Global] BuiltIn=0` schaltet sie ab.

## 0.3.0 (23.12.2026)

- **Übernommen bis VPA64 4.1.81** (Liste der Kennungen: UEBERNAHME_4.1.81.md): Schleppen und Abfangen in der Simulation, Kosten der Basis, Beamen mit Vorräten, Debris Disks, Planetennamen, Netzschutz der Crystals, Rechner und viele Fehlerkorrekturen.
- c2nu 0.4.44: Schlepp mit Megacredits, Pod-Felder, Zeitlimits, eindeutige Fehlermeldungen, Umlaute und Sonderzeichen in Namen.
- Randmax64 3.8.
- Fenster-Suite 0.58: Spiele ohne Antwort werden genannt, Abfrage auch während VPA läuft, Hilfen mit Name und Ziel.
- Test berichtigt: Der Randmax-Vergleich lief bis 0.2.1 mit falschen Parametern und verglich nur die Fehlermeldung. Jetzt rechnet Randmax in allen sechs Szenarien; Ergebnis gleich.

## 0.2.1 (23.12.2026)

- Die Fenster-Suite heißt jetzt GodPlanet-Suite. Dateinamen (VPA64SUITE.INI), Copyright- und Lizenzvermerke bleiben.
- Neues eigenes Icon (`tools/icon/mkicon.py`): Planet mit goldenem Ring, 16 bis 256 Pixel.

## 0.2.0 – 23.12.2026

- c2nu 0.4.43: Transfer Schiff zu Schiff vollständig hochgeladen; Verbindung zu planets.nu über https. Gleiche Korrektur für das Perl-Original.
- VPA: Fehler G1, G2, G3, G11, G12, G13, G14, G17, G18 behoben, auch als korrigiertes VPA64.
- VPA64.MSG 4.1.78.
- Kleine Schrift: Little Character statt der Borland-Schrift, mit Umlauten.
- Laufzeit (GodPlanet.exe) und Programm (GodPlanet.pck) getrennt; Updates brauchen nur noch die Programm-ZIP.
- FILE_FORMATS.md mit der Formatliste von Stefan Reuther abgeglichen.

## 0.1.0 (22.12.2026)
- Übersetzer Pascal → C++, Laufzeitschicht, Grafikschicht in 1- bis 4-facher Auflösung
- VPA64 4.1.78, Randmax64 3.7 in der Godot-Erweiterung; Randgen64 2.4 als eigenes GPL-Programm
- c2nu 0.4.42 und c2connect 0.3.7-vpa64.3 in GDScript
- Fenster-Suite 0.56 mit eingebauten Programmen; Statistik, Prüfung und Kampfsimulator-Aufruf ergänzt
- Direktstart `-- vpa …`, Windows-Export
- Behoben: A1 (Textlänge), A2 (Rechenfunktionen bitgenau wie Free Pascal)
