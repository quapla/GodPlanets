# Testergebnisse

Stand 23.12.2026, GodPlanets 1.0.1. Original = unverändertes VPA64 aus der Übergabe, mit Free Pascal 3.2.2 für Win64 gebaut (feste Zufallsfolge), unter Wine 9.
**Alle Spiele sind erfunden (Testdaten-Generator). Kein echtes Spiel, kein echter Host oder Server.** Unter echtem Windows läuft das Programm flüssig, dort lief aber kein Bildvergleich.

## VPA: gleiche Eingaben in Original und Port, Bilder Punkt für Punkt verglichen

Gegen VPA64 4.1.84 (THost, PHost, planets.nu):

| Lauf | gleiche Bilder | Rest |
|---|---:|---|
| Feste Szenen, Simulator, `names`, `calc` | 493 / 513 | Textmarke, Blinkpfeile, Uhr; `fight2`: Schlussanimation in anderem Augenblick |
| Planetenverwaltung `mgr1`–`mgr3`, Flucht `esc` | 138 / 138 | – |
| Zufallstasten `rnd150`–`rnd184` | 274 / 304 | Textmarke, Blinkpfeile, Uhr |
| `tow…` | 134 / 152 | je Spiel ein Blinkpfeil |
| `mass…`: Masse fremder Schiffe | 64 / 84 | Blinkpfeile |
| `beam…` | 17 / 30 | Blinkpfeile; Umschalt+Pfeil kommt im Original unter Wine nicht immer an |

Dazu einzeln: `esc2` (Fluchtpunkte, 15 bis 20 Schiffe je Spiel), `mgr2` mit einer randmax.ini (15 / 15).

Gegen VPA64 4.1.85 (nach der Ergänzung, Auswahl):

| Lauf | gleiche Bilder | Rest |
|---|---:|---|
| THost und PHost, je 14 Szenen | 353 / 358 | Textmarke, Blinkpfeile |
| planets.nu, bisheriges Testspiel, 10 Szenen | 101 / 113 | Textmarke, Blinkpfeile, `beam2` wie oben |
| planets.nu, Spiel mit mehrfachen Rassen, 22 Szenen | 219 / 251 | Textmarke, Blinkpfeile; Folgen von G20 bei Schiffen mit Auftrag −1. Gegenprobe mit einem Original, in dem nur diese Variable vorbelegt ist: 80 / 80 |
| Austausch eines Zuges in beide Richtungen (mit 4.1.84) | 26 / 26 | – |

Blinkende Stellen: Die Aufnahme trifft beide Programme in verschiedenen Phasen. Die Einordnung erfolgt nach Lage und Größe der Abweichung, Stichproben sind angesehen. Szenen, die sich gegenseitig gestört hatten (gemeinsame Wine-Umgebung), wurden einzeln wiederholt.

### Dateien nach dem Speichern

Gleich: Datenbank VPA64_n.DB, SHIP/PDATA/BDATA/MESS und übrige Spieldateien. Verschieden:

| Datei | Grund |
|---|---|
| KOREn.DAT, 17–18 Byte | Füllbytes mit zufälligem Inhalt (G5) |
| PLAYERn.TRN, 43–48 Byte | zufällige Registrierungsbytes; Original gegen Original weicht ebenso ab |
| MESS35n.DAT | hängt an der Dateizeit (G15) |

Szenen, die ohne Speichern enden, zeigen „only port": Das Original wird dort vom Test beendet, der Port schließt regulär.

## Übrige Teile

| Teil | Test | Ergebnis |
|---|---|---|
| Laufzeitschicht | `tests/rt/run.sh`: Arithmetik, Zeichenketten, Rechenfunktionen (3,2 Mio. Werte) gegen Free Pascal Win64 | gleich |
| c2nu, c2connect | `tests/c2nu/run_compare.sh`, 445 Vergleiche mit Perl 0.4.45 mit `tools/c2nu_fixes.py` (darunter 68 mit mehrfachen Rassen, 31 zu Schlepp mit MC, Pod-Feldern und Netzfehlern), dazu https (gültig, falscher Name, unbekannte Stelle) | 0 Unterschiede; kein echtes Konto |
| Fenster-Suite | `tests/suite/run_tests.sh` samt 1285 Tastenprüfungen | alles bestanden |
| Zufallstasten nur im Port | `tests/monkey.py`, Speicherprüfung | rund 20 Läufe ohne Absturz |
| Windows-Export | Suite, VPA mit Alt-R, Alt-Umschalt-E und Alt-D unter Wine; dasselbe Paket für Linux | bestanden |

## 1.0.1

- Bildvergleich mit einem gleich geänderten Original (`tools/vpa64_fixes.py`), planets.nu, THost und PHost: 279 von 294 Bildern gleich. Reste: Blinkpfeile, Textmarke, laufende Kampfanimation.
- c2nu 0.4.46 gegen das gleich geänderte Perl-Original: 0 Unterschiede. Suite-Tests: alles bestanden.
- Paket unter Wine: Update über 1.0.0 entpackt, Alt-R und Alt-B richtig; mit alter DLL erscheint die Meldung und VPA startet nicht.

## Abdeckung

Gemessen mit 1.0.1 (`tests/coverage.py`): 1354 von 1915 Routinen (71 %) liefen in den Testszenen, kein Lauf brach ab. 561 Routinen sind übersetzt, aber in keiner Szene gelaufen, vor allem DOS-Reste, Hilfsroutinen und seltene Schirme. Einzeln: PORTING_MATRIX.md, FUNCTION_MATRIX.md.

## Gefundene Portierungsfehler

A1 und A2 in ORIGINAL_BUGS.md, beide behoben.
