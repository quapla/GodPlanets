# Suite: Portierungsstand

Grundlage: Fenster-Suite 0.56 (`orig/src/suite-godot`), Funktionsreferenz Konsolen-Suite 0.42 (`orig/src/suite/*.pas`).
Spalte Status: **getestet** = automatischer Test in `tests/suite/`; **Referenz** = Ausgabe/Datei stimmt mit
`vpa64suite.exe` (wine) überein; **implementiert** = Code vorhanden, hier nicht im Ablauf geprüft; **offen** = fehlt.

| Konsolen-Suite | GDScript | Status |
|---|---|---|
| PutStr, LoadGlobal, LoadGame | `ini_doc.gd`, `suite.gd` | getestet (Schreiben zeilenweise) |
| RemoveGameSection, [D]/[L] | `ini_doc.gd remove_section`, `main.gd _take_off_list` | Referenz (INI bytegleich) |
| [D] Archivieren / Löschen samt Ordner, CountTree, ZipTree, DeleteTree | `main.gd _remove_dialog` ff. | getestet; war in 0.56 vorhanden, ergänzt: Größe, Meldung bei Resten, Nur-Lesen, Serverstand verwerfen |
| [S] Statistics | `main.gd statistics_text` | Referenz (Text gleich bis auf Bedienhinweise) – neu |
| [K] StartVcrSim | `main.gd _start_vcr_sim` | Argumente getestet, Start des Simulators nicht (Programm liegt nicht vor) – neu |
| [C] CheckSetup | `main.gd check_setup_text` | getestet – neu |
| UnpackStartup (startup.zip) | `suite.gd unpack_startup` | getestet – neu |
| /DRY | `Suite.dry_run` | Spielen getestet, übrige Schritte implementiert – neu |
| [M] ShowMessages, PrintNewMessages | `main.gd _messages_dialog`, `_log_new_messages` | war vorhanden; Lesen der Datei getestet |
| [#] CatchUp, VpaBatch | `main.gd _do_catchup` | war vorhanden; implementiert, nicht im Ablauf geprüft (braucht planets.nu) |
| [H] Fetch, PccPath, [I] FetchPlayers, [T] RunHost, CheckAllGames | `main.gd` | implementiert, nicht im Ablauf geprüft (braucht Server) |
| [L] Login, TakeAccess, CopyAccess | `main.gd _login_dialog`, `_do_login`, `_copy_access` | Login mit Ersatzskript getestet (Passwort nie im Protokoll), Server nicht |
| [U] Upload | `main.gd do_upload` | NU mit Ersatzskript getestet; PCC/FILE implementiert |
| CheckTurn (c2check) | `main.gd check_turn` | eingebaut, `core/c2check.cpp`; getestet |
| [R] Randgen, Randmax | – | entfallen (Suite 0.60); Planetenverwaltung in VPA |
| [V]/[G] Play, RunVpa | `main.gd do_play`, `ui/vpa_screen.gd` | getestet mit Ersatzkern |
| [E]/[P]/[O] SuiteEdit | `settings_editor.gd`, `settings_file.gd`, `catalog.gd` | getestet |
| [?] SuiteView | `guide_view.gd`, `markdown_bbcode.gd` | getestet |
| [F] HelpsMenu, ImportVpaHelps | `main.gd _helps_menu`, `suite.gd` | implementiert (0.56 unverändert) |
| SuiteCon, AskTimed, Konsolenmodi, Pause | – | entfällt (nur Konsole) |

## Eingebaute und externe Programme
- Seit 0.3.1 immer eingebaut, egal welche Pfade in der INI stehen. (Bis 0.3.0 schaltete ein anderer Pfad oder `Perl=` das Eingebaute ab; mit einer übernommenen INI kam „c2nu ist nicht da“.)
- Neuer, freiwilliger Schlüssel `[Global] BuiltIn=0`: immer extern. Ältere Suiten übergehen ihn.
- VPA64: `GodPlanetCore`; c2nu/c2connect: `GPC2Nu`/`GPC2Connect` in eigenem Thread.
  Die echten Klassen laufen über den Runner (`help`, `nuini` ohne Zug: Ausgabe und Rückgabewert), Serverbefehle ungeprüft.
- Vorlagen, Kataloge und Anleitung liegen zusätzlich in `suite/templates|help|guide`; Dateien neben dem Programm haben Vorrang.

## VPA64-Bildschirm (`ui/`)
| Original | GodPlanet | Status |
|---|---|---|
| ptccrt.pas (kmGO32), PTC-Tastencodes | `bios_keys.gd` | alle Codes × 4 Umschaltungen gegen aus ptccrt.pas gelesene Tabellen getestet; CP437 gegen `WideCharToMultiByte` (wine) |
| keyboard.pas: Alt+Enter, F11, KbdFlags, [X] = Strg-C | `vpa_screen.gd` | getestet, auch im Windows-Export unter wine (xdotool) |
| portwin.pas: Fenstergröße, /W /FS /FI /FF | `vpa_screen.gd` | Berechnung getestet; /FS unter wine, /FI und /FF nur rechnerisch |
| mouse.pas: Umrechnung, Rad, MoveMouse | `vpa_screen.gd` | getestet, auch unter wine |
| pcspk.pas | `vpa_screen.gd square_wave` | Wellenform getestet, nicht gehört (kein Tongerät) |
| Konsole 80×25, CP437 | `text_console.gd` | getestet |

Abweichungen vom Original:
- Im Fenster bleibt das Bild 4:3 (Vorgabe des Auftrags); das Original zieht es auf die Fensterfläche.
- Der Ton wird je Bild (etwa 16 ms) abgefragt; kürzere Tonwechsel gehen verloren.
- Eingabe wie im Original nur CP437. CP866 (Kyrillisch) kann auch das Original nicht eintippen.
- Der Kampfsimulator startet nicht im Spielordner (Godot kennt dafür kein Arbeitsverzeichnis); die Zugdatei steht mit vollem Pfad da.
- Die Suite schließt nicht, solange das eingebaute VPA64 läuft.

## Offen
- Kein Lauf mit der echten `GodPlanetCore`-Bibliothek und kein Lauf gegen planets.nu/PlanetsCentral.
- Kein Test auf echtem Windows.

## Tests
`tests/suite/run_tests.sh` (alles, headless), `tests/suite/windows_probe.sh AUSGABE [/FS]` (Windows-Export unter wine),
`tests/suite/shot_suite.gd` (Bilder). Der Export braucht im `include_filter`:
`*.cat,*.beispiel,*.example,suite/guide/*.md,licenses/*`.
