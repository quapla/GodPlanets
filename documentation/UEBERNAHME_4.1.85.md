# Übernommen bis VPA64 4.1.85

Grundlage: Übergabe 4.1.81–4.1.85 (`original/`). VPA64 wird aus diesen Quellen **übersetzt**, nicht nachgebaut (49 Units, 1914 Routinen, 0 Fehler). c2nu 0.4.45 und die Fenster-Suite 0.60 sind von Hand nachgeführt. Neue Funktionen entstehen ab jetzt in GodPlanets.

**Bild** = gleiche Eingaben in VPA64 und im Port (bis 84-…: gegen 4.1.84, 85-…: gegen 4.1.85), Bilder gleich. **Quelle** = übersetzt und mitgebaut, kein eigener Test.

| Kennung | Stand | Prüfung |
|---|---|---|
| 85-c2nu-1 bis 85-c2nu-4 | übernommen | Vergleich mit Perl 0.4.45: vier Spiele mit mehrfachen Rassen (eigene doppelt, 14 Spieler, Horwasp, elfmal dieselbe), je Holen, Zurücksenden, Nachrichten, Hauptfeind, Profile: 68 Vergleiche gleich; insgesamt 445 gleich |
| 85-vpa-1, 85-vpa-2 | übernommen | Bild `slots`: Diplomatie, Punkte, 14 Schiffe, 12 Planeten in einem Spiel mit drei Birds und zwei Pirates; dazu 15 weitere Szenen im selben Spiel |
| 85-vpa-3 | übernommen | nur im Port geprüft (das Original entpackt unter Wine nicht): eigener Rassenname in fremder Nachricht → anderer Spieler. Lücke im Original: README, bekannte Fehler |
| 84-esc-1 | übernommen | Bild `esc2`: 12 Schiffe je Spiel (THost-Regeln und planets.nu), Punkt wählen, setzen, zurücknehmen; `esc`; Taste $F000 in `test_bios_keys.gd` |
| 84-mass-1 | übernommen | Bild `mass1`, `mass2` (THost, PHost, planets.nu) |
| 84-vcs-1, 84-vcs-2, 84-vcs-3 | übernommen | Bild `fight1`–`fight3`; die Schlussanimation wird in verschiedenen Augenblicken aufgenommen |
| 84-pl-1, 84-pl-2 | übernommen | Bild: Planetenschirme der festen Szenen, `mgr1`, `mgr2` |
| 84-fix-1 (G19), 84-fix-2 (G18) | übernommen | Quelle; laut Übergabe auch dort nicht nachgestellt |
| 82-mgr-1 bis 82-mgr-9, 83-mgr-1 bis 83-mgr-10 | übernommen | Bild `mgr1`, `mgr2`: alle fünf Seiten, Regeln ändern, G, K, A, D, I, Ebene R; THost, PHost, planets.nu, dazu ein Spiel mit randmax.ini. `VPA64MGR<p>.DB` und `VPA64MGR.DEF` bytegleich. Horwasp, Cyborg-Assimilation über viele Züge: Quelle |
| 82-key-1 | übernommen | Bild `mgr3` (Alt-Q, Strg-Q, q) |
| 82-tow-1 bis 82-tow-3 | übernommen | Bild `tow…` |
| 82-font-1 | übernommen | Bild (alle Szenen); die eigene Tabelle des Ports entfällt |
| 82-suite-1, 82-suite-2 | übernommen | `test_server58.gd` (`sync_ready`); kein echter Server |
| 83-suite-1 | übernommen | Suite-Tests; Randgen, Randmax samt Quellen, Lizenzdatei und Vorlagen aus Projekt und Paket entfernt |

Anleitung und Tipps: `tools/guide.py` macht aus den Texten der Übergabe die Anleitung für GodPlanets (Abschnitte zu Konsole, Perl und Einzelprogrammen ersetzt, der Rest wörtlich).

## Bewusst anders als VPA64 4.1.85

- Name und Icon GodPlanets.
- Eigene Version ab 1.0.0; sie steht in `project.godot` (`config/version`) und erscheint in Titelzeile, Überschrift und „Über …“.
- Eingebaute Programme statt Perl und vpa64.exe, Schalter `[Global] BuiltIn`.
- Offener Punkt 58b der Übergabe ist hier schon erledigt (81-c2nu-2).
