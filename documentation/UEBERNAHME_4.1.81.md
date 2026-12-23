# Übernommen bis VPA64 4.1.81

Grundlage: `PORTIERUNG.md` und Quellstand aus der Übergabe vom 23.12.2026. VPA64 und Randmax64 werden aus diesen Quellen **übersetzt**, nicht nachgebaut; jede Pascal-Zeile der Übergabe steckt damit im Port. c2nu und die Fenster-Suite sind von Hand nachgeführt.

Spalte Prüfung: **Bild** = Szene mit gleichen Eingaben in VPA64 4.1.81 und im Port, Bilder gleich; **Vergleich** = Ausgabe, Dateien, Anfragen gleich; **Quelle** = übersetzt und mitgebaut, kein eigener Test.

| Kennung | Stand | Prüfung |
|---|---|---|
| 81-tow-1 bis 81-tow-5, 81-tow-12 bis 81-tow-15 | übernommen | Bild: `tow1`… für THost, PHost und planets.nu, je drei simulierte Runden |
| 81-tow-6, 81-tow-7, 81-tow-8 | übernommen | Bild: `tow…` PHost mit zufälliger PCONFIG.SRC (Cooperate, BreakFree, AlternativeTowing, Skalen) |
| 81-tow-9, 81-tow-10, 81-tow-11 | übernommen | Quelle (Hyperjump, Sonderrümpfe und Halt am Scheibenrand kommen in den Testspielen nicht sicher vor) |
| 81-int-1 | übernommen | Bild: `tow…` planets.nu mit Mission 21 |
| 81-1, 81-2, 81-3, 81-4 | übernommen | Bild: `beam…` (Planetoid mit und ohne Station), Zufallsszenen |
| 81-5 | übernommen | Quelle, Zufallsszenen |
| 81-6 | übernommen | Bild: `names` |
| 81-7, 81-8, 81-9 | übernommen | Quelle |
| 81-10 | übernommen | Quelle |
| 81-c2nu-1, 81-c2nu-2 | übernommen | Vergleich: `rules44`, 8 Zufallsspiele mit allen Transferarten |
| 80-1, 80-2 | übernommen | Bild: `beam…`, `tow…` planets.nu |
| 80-3 | übernommen | Bild: `beam…` (Alt+D mit zufälligen Stufen und Einstellungen) |
| 80-4 | übernommen | Quelle (kein PHost-Testspiel mit fremdem Crystal-Bündnisbericht) |
| 80-5 | übernommen | entfällt praktisch: Größe folgt `SizeOf(Pointer)` |
| 80-6 | übernommen | Vergleich: abgerissene, leere, ungültige und ausbleibende Antwort |
| 80-7 | übernommen | `test_server58.gd`; das Zeitlimit beendet hier das eingebaute c2nu |
| 80-8 | **ausgelassen** | GodPlanet-Suite hat ein eigenes Icon |
| B1–B6, B8, B9, B11–B13, B16, C9, U5 | übernommen | Rechner (B2, B3): Bild `calc`; übrige Quelle und feste Szenen |
| B14, B15 | übernommen | Vergleich: `rand_compare.sh`, Szenario v38 |
| G1–G5, G10–G14, G17 | übernommen | eigene Korrekturen entfernt, es gilt die Lösung von VPA64 |
| G6–G9 | übernommen | Vergleich c2nu |
| 79-1 bis 79-6 | übernommen | 79-4: Bild `tow…`; übrige Quelle und feste Szenen |
| 79-7 | übernommen, ohne „Tipps und Tricks“ | Hilfen mit Name und Ziel, Knopf randmax.ini, BOM: `test_server58.gd`, Suite-Tests. `TIPPS.md`/`TIPS.md` fehlen in der Übergabe; der Menüpunkt erscheint, sobald die Datei neben der Suite liegt. |

Bewusst nicht begonnen (laut Übergabe): Bloodfang Corruptor, Tech-Levels bei Alt-B, Minenfeld-Code aus „safe passage“, Planetenverwaltung.

## Abweichungen des Ports vom Quellstand 4.1.81

- **G18** ist im Port behoben, in 4.1.81 noch nicht.
- Kleine Schrift: Little Character (SIL OFL 1.1). Sie bleibt.

## Rückmeldung an das VPA64-Projekt

| Nr. | Thema | Stelle |
|---|---|---|
| G16 | Kampfsimulator, Auswertung aller 119 Startwerte ohne gewählte Schiffe: zeigt Zufallswerte bei „Captured“. In 4.1.81 weiterhin so. | vcs.pas `FindWorstCase` |
| G18 | Farbe der Förderrate bei unbekanntem Besitzer: `plimited^` wird nur im inneren Zweig gesetzt. Lösung im Port: zu Beginn `if plimited<>nil then plimited^:=False;` | vpadata.pas `MiningRate` |
| G19 | **Absturz:** Schiff mit Transfer an ein Schiff, über das keine Daten vorliegen: `TTurn^.data^.ship[TSh]^.owner` greift über nil zu. Vorher `ship[TSh]<>nil` prüfen. | vpa2.pas:4953 (ShipInfo, `ShipIsCloaking`) |
| – | In der Übergabe fehlen: `TIPPS.md`/`TIPS.md`, Anleitung (`LIESMICH.md`/`README.md`), Einstellungskataloge `help/*.cat`, Hilfequelle `vpa.hhh`, `VPA64.MSG`. Der Port benutzt dafür den Stand 4.1.78 mit angepassten Einträgen zu [Helps]. `src/vpa/vpa.msg` der Übergabe ist älter als die VPA64.MSG 4.1.78. | – |
