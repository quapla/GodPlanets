# Ablauf für die Weiterentwicklung

**Am Anfang jeder Sitzung zuerst lesen.** Stand: 26.12.2026, GodPlanets V1.0.31.

**Neue Version nur auf Ansage (seit 25.12.2026).** Meldungen und Wünsche erst sammeln, bewerten, bei Unklarheit nachfragen. Programm ändern, Version erhöhen und Paket bauen erst, wenn es ausdrücklich gesagt wird.

**Schirme:** nicht mehr an die VGA-Breite (640) binden. Braucht der Inhalt Platz, die ganze Breite nutzen; reicht weniger, zentriert bleiben.

## Grundsätze

- Der Godot-Stand ist das Original. Er wird direkt geändert, nicht mehr aus Pascal übersetzt. Eine neue Übersetzung darf ihn nie überschreiben.
- Kein Gegenprüfen mit VPA64: keine Bildvergleiche, kein Abgleich mit dem Pascal-Code, keine erneute Prüfung fertiger Teile.
- Geprüft wird die Änderung und was direkt davon abhängt, dazu der Starttest.
- Gründlicher Test nur vor einer Veröffentlichung oder auf Ansage.
- Ausnahme: Änderungen an Zugdateien, Datenbank oder Hochladen immer mit einem Testspiel prüfen.
- Fehler in alten Teilen beheben, wenn sie auffallen; nicht danach suchen.
- Aufträge am Stück umsetzen, nur bei echten Entscheidungen fragen. Neue Funktionen nur nach Freigabe.
- Veröffentlichen (GitHub, Release) nur auf Ansage. Zum Download kommt nur, was sich geändert hat; Linux nur bei einem Release.
- Eine Fassung für alle Bildschirme, kein Schalter: VPA füllt immer den Bildschirm, auch bei 4:3. Keine festen Spalten ab 480 neu einbauen, sondern `MX0`, `SMX`, `SRX`, `SCX`.
- Versionen heißen „GodPlanets V1.x.y“. Bis zur nächsten wirklich großen Änderung zählt nur die letzte Stelle.
- Jede Änderung, die auch VPA64 betrifft, kommt in die laufende Übergabe `documentation/UEBERGABE_VPA64.md` (Version, was und warum, betroffene Routine, neue Dateiabschnitte, neue Texte).

## Wo was liegt

| Teil | Ort |
|---|---|
| VPA (C++) | `vpa/src/`; größte Dateien VPA2, ExtFeat, Building, VPAData |
| Laufzeitschicht (Bildschirm, Tasten, Zahlen, Dateien) | `compatibility/` |
| Anbindung an Godot | `core/`, `ui/` |
| Suite | `suite/scripts/`, Texte zu Einstellungen `suite/help/` |
| planets.nu, PlanetsCentral | `c2nu/` |
| Hilfe in VPA (F1) | Quelle `vpa/help/vpa.hhh` und `vpa_rus.hhh`, danach `python3 tools/help.py` |
| Bilder | `python3 tools/pics.py KLON_VON_PLANETS_VCR_SIM` erzeugt `vpa64/PICTURES.GP` |
| Anleitung mit Historie | `suite/guide/LIESMICH.md`, `README.md`, von Hand; Neues unter „Was neu ist“. Danach `python3 tools/readme.py`: setzt sie in die Startseiten `README.md` und `LIESMICH.md` |
| Version | nur `config/version` in `project.godot` |

## Bauen und prüfen

Projekt unter `/opt/godplanets/GodPlanet`, einmalig `bash tools/setup.sh`.

**Alles in einem: `python3 tests/check.py`** baut und prüft nur, was seit dem letzten Commit geändert wurde.

| Schritt | Befehl | Dauer (2 Kerne, gemessen 24.12.2026) |
|---|---|---|
| VPA, eine Datei geändert | `bash tools/build/vpa.sh` | 2 bis 7 s |
| Windows-DLL, eine Datei / alles neu | `bash tools/build/ext.sh windows` | 11 s / 67 s |
| Starttest: THost, PHost, planets.nu laden, Befehle geben, speichern, neu laden | `python3 tests/play.py --starttest` | 3 s |
| Suite, Bildschirm, Hilfe | `bash tests/suite/run_tests.sh` | 8 s |
| c2nu | `sh tests/c2nu/run.sh --fast` | 63 s |
| Vor einer Veröffentlichung | `python3 tests/check.py --all`, dann `bash tools/build/package.sh` | rund 5 min, 20 s |

Vor einer Veröffentlichung zusätzlich: das Paket unter Wine starten, Update über die Vorversion.
Ist eine Änderung an c2nu gewollt, erst die gemeldeten Unterschiede ansehen, dann `sh tests/c2nu/run.sh --accept`.
Bilder machen: `SCALE=2 python3 tests/play.py thost alt+b @@bild.png`; Breite mit `WIDTH=640` bis `1720` (Vorgabe 854 = 16:9).
Neue Dateien nach Änderungen an Zugdateien oder Datenbank immer mit einem Testspiel prüfen.

## Testspiele

**Hochgeladene Spielordner können Zugangsdaten enthalten: `c2nu.ini`, `c2nu.bak`, `c2nu.gz`, `c2connect.*`, `c2trn.txt`, `c2rst.txt` und ZIPs in `ARCH`. Sofort nach Erhalt ungelesen löschen, nur den Rest auspacken.** Echte Spiele kommen nie ins Projekt.

Im Projekt sind alle Spiele erfunden, keine echten Züge, keine Zugangsdaten.

| Spiel | Quelle | Wofür |
|---|---|---|
| THost und PHost | `tests/gamedata/make_testgame.py ZIEL --host thost` (oder `phost`) | klassische Hosts |
| nugame2, Spieler 6 | `tests/gamedata/nugame2.tar.gz` | planets.nu, allgemein |
| nugame_sl, Spieler 3 | `tests/gamedata/nugame_sl.tar.gz` | eine Rasse mehrfach |
| nugame_gp, Spieler 6 | `tests/gamedata/nugame_gp.tar.gz` | Neues aus 1.0.1: Minen-Codes, Cyborg-Steuer, Disruption Field |
| Schleppen | `tests/gamedata/tow_nu.py` | planets.nu mit Schleppern |
| Nachgestellter Server | `tests/c2nu/mock_server.py` | Holen und Hochladen ohne planets.nu |

## Offene Punkte

Nummern der alten VPA64-Liste, dahinter die bisherige Nummer.

| Nr. | Punkt | Stand |
|---|---|---|
| 84 (B11) | planets.nu: Ionensturm enttarnt getarnte Schiffe | erledigt, 1.0.2 |
| 64 (A3) | planets.nu: Bloodfang Corruptor, Disruption Field | erledigt, 1.0.1 |
| 62 (A1) | Alt-B: nötige Techstufen | erledigt, 1.0.1 |
| 63 (A2) | c2nu: MC zählen bei Tow doppelt | erledigt, 1.0.1 |
| 66 (B2) | planets.nu: Friendly Code aus „safe passage“ in der Mine Info | erledigt, 1.0.1 |
| 77 (A4) | planets.nu: cyborgmaxnativetaxrateadjustment | erledigt, 1.0.1 |
| 31 (B8) | Hinweis zur Registrierung von VGA Planets | erledigt, 1.0.1; Anfrage läuft |
| 33 (B3, D5) | Prüfprogramm für die Hilfe: erledigt, 1.0.1. F12-Hilfe zu Friendly Codes: später in die Suite | teils offen |
| 32 (B4 bis B6) | aus PCC2: globale Aktionen; Wurmloch-Einzelheiten, Nachrichtenvorlagen; FLAK-Kämpfe abspielen | nur auf Ansage |
| 65 (B9) | planets.nu-Ureinwohner 11 bis 14 | vorgemerkt |
| B1 | Breitbild: Karte und Leiste | erledigt, 1.0.3 |
| B1b | Breitbild: Planeten- und Schiffsschirm | erledigt, 1.0.4 |
| B1c | Breitbild: Sternenbasis | erledigt, 1.0.9 |
| B1d | Breitbild: Minenfeld und übrige Objekte in der Leiste; Bauschirm, Nachrichten, Diplomatie, Hilfe, Kampf (jetzt mittig) | wird Schirm für Schirm mit dem Nutzer geklärt |
| B12 | `K` und Alt-R: Fabriken, Minen, Verteidigung, Steuern selbst setzen | erledigt, 1.0.3 |
| B7 | eigene Schiffsbilder aus einem Ordner | nur auf Ansage |
| B10 | mehr als 11 Spieler | nur auf Ansage |
| C2 bis C5 | Raspberry Pi 5, Mac, Android, iPhone und iPad | nur auf Ansage |
| D4 | c2check einbauen | erledigt, 1.0.12; Freigabe durch Stefan Reuther (c2ng steht unter BSD) |
| E4 | Konsolen-Suite nicht portieren | Vorschlag |
