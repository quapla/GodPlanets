# c2nu – Portierung von Perl nach GDScript

Quelle: `c2nu.pl` 0.4.44 und `c2connect.pl` 0.3.7-vpa64.3 (`orig/src/c2nu`).
Lizenz: MIT wie das Original (`licenses/LICENSE-c2nu.txt`).

## Schnittstelle

```gdscript
var c := GPC2Nu.new()                 # oder GPC2Connect.new()
c.output.connect(func(line: String): ...)   # je Zeile (STDOUT und STDERR), lesbarer Unicode-Text
var code: int = c.run(["unpack", "12345"], "/pfad/zum/spiel")   # blockiert -> Thread
c.stop()                              # aus einem anderen Thread: "serve" oder Netzzugriff beenden
```

- `raw_output(data: PackedByteArray, is_err: bool)`: die unveränderten Bytes (CP437) des Originals.
- Die Signale kommen im aufrufenden Thread an; für die Oberfläche `call_deferred` benutzen.
- `input: Callable` ist vorhanden, wird aber nie gerufen: beide Originale lesen kein STDIN.
- `ignore_case` (Vorgabe `false`): vorhandene Dateien ohne Beachtung der Groß-/Kleinschreibung öffnen
  (nützlich unter Linux, wenn VPA64 z. B. `SHIP3.DAT` statt `ship3.dat` geschrieben hat).
- `text_crlf`: Vorgabe nur unter Windows `true`, bildet den Textmodus von Perl für Windows nach (`\n` → `\r\n`).
- `tls_options`: eigene TLS-Einstellungen für https .
- Kommandozeile: `godot --headless --path PROJEKT -s c2nu/c2nu_cli.gd -- [--connect] [--cwd=DIR] ARGUMENTE`

## Module (jedes erbt vom vorigen)

`perl_compat` (Werte, Zeichenketten, pack/unpack, Dateien, Socket/TLS, gzip, JSON-Leser) → `c2nu_state` → `c2nu_rst` →
`c2nu_files` → `c2nu_vpa` → `c2nu_unpack` → `c2nu_maketurn` → `c2nu_players` → `c2nu_serve` → `c2nu` (`GPC2Nu`).
`c2connect` (`GPC2Connect`) erbt direkt von `perl_compat`.

## Test

`tests/c2nu/run_compare.sh [-k WORT] [-v] [--cover]` lässt Original und Port mit denselben erfundenen Daten laufen (lokaler
Mock-Server auf 127.0.0.1) und vergleicht STDOUT, STDERR, Exit-Code, alle Dateien und die gesendeten HTTP-Anfragen Byte für Byte.
Ergebnis mit 0.4.44: 377 Prüfungen (dazu gehören 31 zu `rules44`), davon 3 für https in c2nu (beide Seiten), 1 für https in c2connect (nur Port) und 1 für den Transfer, keine Unterschiede (23.12.2026, Linux, Perl 5.38.2, Godot 4.5.1). 137 von 139 Subs in c2nu.pl und alle 18 in c2connect.pl wurden durchlaufen.
`--cover` listet die Zeilen der Originale auf, die kein Test erreicht (dauert wegen des Perl-Debuggers deutlich länger).

Maskiert bzw. gefiltert werden nur: Perl-Warnungen des Interpreters („Use of uninitialized value …“), der Zusatz
„at … line N.“, `NextHostUnix` (± 60 s), der Zeitstempel in `VPA64CHAT.SNT` und Speicheradressen `HASH(0x…)`.

Nicht mit dem Original verglichen:
- https in c2connect: der Port wurde allein geprüft (eigene Test-CA:
  Laden gelingt; unbekannte CA und falscher Name werden abgelehnt).
- Verhalten unter Windows (Zeilenenden, Exit-Codes aus `$!`), nur nachgebildet.
- Die echten Server planets.nu und planetscentral.com, und echte Spielstände (die Testdaten sind erfunden).

## Bekannte Abweichungen

- Warnungen des Perl-Interpreters gibt der Port nicht aus. Bei Abbruch durch falsche Datentypen („Not a HASH reference“) fehlt die Zeilennummer.
- Exit-Code nach `die`: wie Perl aus `$!`, sonst 255. Nachgebildet sind die Fehlernummern unter Linux (2, 13, 21, 25, 98, 111).
- Eine Verbindung, die scheitert, meldet „Connection refused“ oder „timeout“; der Text eines TLS-Fehlers lautet anders als bei OpenSSL.
- Dateinamen `-` (STDIN/STDOUT bei `--rst=-`) sind nicht nachgebildet; `serve` lauscht wie das Original auf allen Adressen.
- Defektes gzip: Datei `c2nu.gz` und Aufruf von `gzip` wie im Original; teilweise ausgepackte Binärdaten können dabei abweichen.
- `PackedByteArray.decompress_dynamic()` von Godot 4.5.1 kehrt bei abgeschnittenen oder mehrteiligen gzip-Daten nie zurück;
  deshalb eigener Inflate für diese Fälle.

## Eigenheiten des Originals, die absichtlich erhalten sind

- **Behoben in 0.4.43 (Perl und Port gleich):** Beim Transfer von Schiff zu Schiff brach der Schiffsbefehl nach `TransferMolybdenum` ab, Vorräte gingen als 0 hinaus,
  Megacredits (+900) wurden abgeworfen. Vergleichsgrundlage ist `c2nu.pl` 0.4.44.
- Umlaute und Sonderzeichen in Befehlen gehen seit 0.4.43 wie im Browser (`encodeURIComponent`, UTF-8) an den Server.
- In den Nachrichten heißt die Siegbedingung „Master Planet Id“; bei mehreren Flüssen zeigt die Warnung nur den ersten.
- c2nu spricht seit 0.4.43 https; nur ein ausdrückliches `http://` in `--api` geht unverschlüsselt.

## c2nu.pl: Perl-Sub → GDScript-Funktion

| Zeile | Perl | GDScript | Datei | Implementiert | Getestet | Anmerkung |
|---:|---|---|---|---|---|---|
| 242 | doHelp | do_help | c2nu.gd | ja | ja |  |
| 295 | doLogin | do_login | c2nu.gd | ja | ja |  |
| 331 | doList | do_list | c2nu.gd | ja | ja |  |
| 364 | doInfo | do_info | c2nu.gd | ja | ja |  |
| 405 | infoShowBrief | info_show_brief | c2nu.gd | ja | ja |  |
| 418 | infoShowPlayers | info_show_players | c2nu.gd | ja | ja |  |
| 429 | infoShowRaw | info_show_raw | c2nu.gd | ja | ja |  |
| 441 | doQuery | do_query | c2nu.gd | ja | ja |  |
| 467 | doWriteVcr | do_write_vcr | c2nu_files.gd | ja | ja |  |
| 474 | doVcr | do_vcr | c2nu_files.gd | ja | ja |  |
| 503 | doDownloadResult | do_download_result | c2nu_files.gd | ja | ja |  |
| 601 | doWriteResult | do_write_result | c2nu_files.gd | ja | ja |  |
| 608 | doResult | do_result | c2nu_files.gd | ja | ja |  |
| 627 | makeAllSpecFiles | make_all_spec_files | c2nu_files.gd | ja | ja |  |
| 652 | makeSpecFile | make_spec_file | c2nu_files.gd | ja | ja |  |
| 811 | hullPictures | hull_pictures | c2nu_rst.gd | ja | ja |  |
| 852 | makeHullfuncFile | make_hullfunc_file | c2nu_files.gd | ja | ja |  |
| 878 | hullSlotIds | hull_slot_ids | c2nu_rst.gd | ja | ja |  |
| 887 | hullSlotPlaces | hull_slot_places | c2nu_rst.gd | ja | ja |  |
| 901 | raceGameHulls | race_game_hulls | c2nu_rst.gd | ja | ja |  |
| 935 | makeTruehullFile | make_truehull_file | c2nu_files.gd | ja | ja |  |
| 981 | makeRaceNameFile | make_race_name_file | c2nu_files.gd | ja | ja | Speicheradresse maskiert, wenn ein Volk fehlt |
| 1004 | makeResult | make_result | c2nu_files.gd | ja | ja |  |
| 1073 | makeUtilData | make_util_data | c2nu_files.gd | ja | ja | leere Schleife für Ufo-Sätze (Typ 33) entfallen, sie hat im Original keine Wirkung |
| 1211 | makeDropMines | make_drop_mines | c2nu_files.gd | ja | ja |  |
| 1268 | doUnpack | do_unpack | c2nu_unpack.gd | ja | ja |  |
| 1368 | unpWriteFile | unp_write_file | c2nu_files.gd | ja | ja |  |
| 1378 | unpWriteMessages | unp_write_messages | c2nu_files.gd | ja | ja |  |
| 1403 | unpPackGen | unp_pack_gen | c2nu_unpack.gd | ja | ja |  |
| 1441 | unpUpdateIndex | unp_update_index | c2nu_unpack.gd | ja | ja |  |
| 1460 | unpPackBases | unp_pack_bases | c2nu_unpack.gd | ja | ja |  |
| 1634 | unpPackPlanets | unp_pack_planets | c2nu_unpack.gd | ja | ja |  |
| 1757 | unpPackShips | unp_pack_ships | c2nu_unpack.gd | ja | ja |  |
| 1920 | unpWriteBase11 | unp_write_base11 | c2nu_unpack.gd | ja | ja |  |
| 1944 | mktLoadBase11 | mkt_load_base11 | c2nu_unpack.gd | ja | ja |  |
| 1984 | unpFindStock | unp_find_stock | c2nu_vpa.gd | ja | ja |  |
| 1998 | unpAddCost | unp_add_cost | c2nu_unpack.gd | ja | ja |  |
| 2010 | unpAdjustProduce | unp_adjust_produce | c2nu_unpack.gd | ja | ja |  |
| 2022 | unpAdjustConsume | unp_adjust_consume | c2nu_unpack.gd | ja | ja | Zweig „Fluss vorhanden“ ist im Original unerreichbar (Schlüssel der Schiffe enthält „ Ship ID n“) |
| 2041 | unpAdjustUse | unp_adjust_use | c2nu_unpack.gd | ja | ja |  |
| 2053 | unpLogFailedFlows | unp_log_failed_flows | c2nu_unpack.gd | ja | ja |  |
| 2084 | makeVPAfiles | make_vpa_files | c2nu_vpa.gd | ja | ja |  |
| 2126 | nuAdvActive | nu_adv_active | c2nu_vpa.gd | ja | ja |  |
| 2148 | nuParseDate | nu_parse_date | c2nu_vpa.gd | ja | ja |  |
| 2170 | makeVPA64ChatFile | make_vpa64_chat_file | c2nu_vpa.gd | ja | ja |  |
| 2250 | nuTypo | nu_typo | c2nu_state.gd | ja | ja |  |
| 2260 | nuInboxPlayer | nu_inbox_player | c2nu_vpa.gd | ja | ja |  |
| 2355 | sntStamp | snt_stamp | c2nu_vpa.gd | ja | ja | Uhrzeit maskiert |
| 2360 | mktSendMessages | mkt_send_messages | c2nu_vpa.gd | ja | ja |  |
| 2412 | nuReflow | nu_reflow | c2nu_vpa.gd | ja | ja |  |
| 2428 | mktSendOutbox | mkt_send_outbox | c2nu_vpa.gd | ja | ja |  |
| 2496 | doActivity | do_activity | c2nu_vpa.gd | ja | ja |  |
| 2535 | makeVPA64NuFile | make_vpa64_nu_file | c2nu_vpa.gd | ja | ja | NextHostUnix ± 60 s |
| 2895 | stateVPA | state_vpa | c2nu_vpa.gd | ja | ja |  |
| 2942 | doRunHost | do_run_host | c2nu_maketurn.gd | ja | ja |  |
| 2967 | doTurnReady | do_turn_ready | c2nu_maketurn.gd | ja | ja |  |
| 2981 | rhCheckFailure | rh_check_failure | c2nu_maketurn.gd | ja | ja |  |
| 2999 | doServe | do_serve | c2nu_serve.gd | ja | ja | 10 Anfragen, Antworten bytegleich |
| 3123 | srvHandleRequest | srv_handle_request | c2nu_serve.gd | ja | ja | über serve |
| 3156 | srvWrapText | srv_wrap_text | c2nu_serve.gd | ja | ja | über serve |
| 3174 | doDump | do_dump | c2nu_serve.gd | ja | ja |  |
| 3186 | utilWrite | util_write | c2nu_files.gd | ja | ja |  |
| 3209 | utilMakeScore | util_make_score | c2nu_files.gd | ja | ja |  |
| 3224 | rstMakeTimeStamp | rst_make_time_stamp | c2nu_rst.gd | ja | ja |  |
| 3244 | rstWriteHeader | rst_write_header | c2nu_rst.gd | ja | ja |  |
| 3252 | rstPackShips | rst_pack_ships | c2nu_rst.gd | ja | ja |  |
| 3363 | rstPackTargets | rst_pack_targets | c2nu_rst.gd | ja | ja |  |
| 3383 | rstPackPlanets | rst_pack_planets | c2nu_rst.gd | ja | ja |  |
| 3419 | rstPackBases | rst_pack_bases | c2nu_rst.gd | ja | ja |  |
| 3465 | rstPackMessages | rst_pack_messages | c2nu_rst.gd | ja | ja |  |
| 3611 | MsgMakeScore | msg_make_score | c2nu_rst.gd | ja | ja |  |
| 3644 | rstSynthesizeMessages | rst_synthesize_messages | c2nu_rst.gd | ja | ja |  |
| 3786 | rstSynthesizeMessage | rst_synthesize_message | c2nu_rst.gd | ja | ja |  |
| 3813 | rstPackShipXY | rst_pack_ship_xy | c2nu_rst.gd | ja | ja |  |
| 3833 | rstPackGen | rst_pack_gen | c2nu_rst.gd | ja | ja |  |
| 3868 | rstPackVcrs | rst_pack_vcrs | c2nu_rst.gd | ja | ja |  |
| 3913 | rstWriteMessages | rst_write_messages | c2nu_rst.gd | ja | ja |  |
| 3934 | rstFormatMessage | rst_format_message | c2nu_rst.gd | ja | ja |  |
| 3948 | rstEncryptMessage | rst_encrypt_message | c2nu_rst.gd | ja | ja |  |
| 3962 | rstPackFields | rst_pack_fields | c2nu_rst.gd | ja | ja |  |
| 3972 | rstPackFieldsJet | rst_pack_fields_jet | c2nu_rst.gd | ja | ja |  |
| 3983 | rstPackStock | rst_pack_stock | c2nu_rst.gd | ja | ja |  |
| 4008 | rstChecksum | rst_checksum | c2nu_rst.gd | ja | ja |  |
| 4017 | rstGetBaseOwner | rst_get_base_owner | c2nu_rst.gd | ja | ja |  |
| 4028 | rstMapOwnerToRace | rst_map_owner_to_race | c2nu_rst.gd | ja | ja |  |
| 4039 | rstMapOwnerToPlayer | rst_map_owner_to_player | c2nu_rst.gd | ja | ja |  |
| 4050 | rstMapOwnerToRaceName | rst_map_owner_to_race_name | c2nu_rst.gd | ja | ja |  |
| 4061 | gethullname | gethullname | c2nu_rst.gd | ja | nein | wird im Original nirgends aufgerufen |
| 4078 | doMakeTurn | do_make_turn | c2nu_maketurn.gd | ja | ja |  |
| 4141 | doUploadTurn | do_upload_turn | c2nu_maketurn.gd | ja | ja |  |
| 4158 | mktUploadOneCommand | mkt_upload_one_command | c2nu_maketurn.gd | ja | ja |  |
| 4199 | mktPackRelations | mkt_pack_relations | c2nu_maketurn.gd | ja | ja |  |
| 4233 | mktPackStocks | mkt_pack_stocks | c2nu_maketurn.gd | ja | ja |  |
| 4319 | mktUpdateStock | mkt_update_stock | c2nu_maketurn.gd | ja | ja |  |
| 4345 | mktFindStock | mkt_find_stock | c2nu_maketurn.gd | ja | ja |  |
| 4358 | mktPackBase | mkt_pack_base | c2nu_maketurn.gd | ja | ja |  |
| 4408 | mktPackPlanet | mkt_pack_planet | c2nu_maketurn.gd | ja | ja |  |
| 4442 | mktPackShip | mkt_pack_ship | c2nu_maketurn.gd | ja | ja |  |
| 4575 | mktCompleteFlows | mkt_complete_flows | c2nu_maketurn.gd | ja | ja |  |
| 4632 | mktCompletePlanets | mkt_complete_planets | c2nu_maketurn.gd | ja | ja |  |
| 4642 | mktLoadShips | mkt_load_ships | c2nu_maketurn.gd | ja | ja |  |
| 4653 | mktLoadPlanets | mkt_load_planets | c2nu_maketurn.gd | ja | ja |  |
| 4668 | mktLoadBases | mkt_load_bases | c2nu_maketurn.gd | ja | ja |  |
| 4692 | mktLoadFile | mkt_load_file | c2nu_maketurn.gd | ja | ja |  |
| 4739 | mktPack | mkt_pack | c2nu_maketurn.gd | ja | ja |  |
| 4762 | mktShipHasTransfer | mkt_ship_has_transfer | c2nu_maketurn.gd | ja | ja |  |
| 4783 | stateLoad | state_load | c2nu_state.gd | ja | ja |  |
| 4803 | stateSave | state_save | c2nu_state.gd | ja | ja |  |
| 4849 | stateSet | state_set | c2nu_state.gd | ja | ja |  |
| 4858 | stateGet | state_get | c2nu_state.gd | ja | ja |  |
| 4867 | stateQuote | state_quote | c2nu_state.gd | ja | ja |  |
| 4878 | stateUnquote | state_unquote | perl_compat.gd | ja | ja |  |
| 4891 | stateCookies | state_cookies | c2nu_state.gd | ja | ja |  |
| 4903 | stateCheckReply | state_check_reply | c2nu_state.gd | ja | ja |  |
| 4930 | doStatus | do_status | c2nu_state.gd | ja | ja |  |
| 5010 | plGet | pl_get | c2nu_players.gd | ja | ja |  |
| 5018 | plDays | pl_days | c2nu_players.gd | ja | ja |  |
| 5030 | plClean | pl_clean | c2nu_players.gd | ja | ja |  |
| 5043 | plTogether | pl_together | c2nu_players.gd | ja | ja |  |
| 5063 | plProfile | pl_profile | c2nu_players.gd | ja | ja |  |
| 5162 | doPlayers | do_players | c2nu_players.gd | ja | ja | mit 11 Spielern |
| 5215 | httpCall | http_call | c2nu_state.gd | ja | ja |  |
| 5320 | httpEscape | http_escape | perl_compat.gd | ja | ja |  |
| 5327 | httpBuildQuery | http_build_query | perl_compat.gd | ja | ja |  |
| 5343 | jsonParse | json_parse | perl_compat.gd | ja | ja | Fehlertexte eingeschlossen |
| 5357 | latin1ToCp437 | latin1_to_cp437 | c2nu_state.gd | ja | ja |  |
| 5363 | cp437ToUtf8 | cp437_to_utf8 | c2nu_state.gd | ja | ja |  |
| 5376 | nuUniToUtf8 | nu_uni_to_utf8 | c2nu_state.gd | ja | ja |  |
| 5383 | nuFilesCp437 | nu_files_cp437 | c2nu_state.gd | ja | ja |  |
| 5385 | jsonParse1 | json_parse1 | perl_compat.gd | ja | ja |  |
| 5441 | jsonDump | json_dump | c2nu_state.gd | ja | ja |  |
| 5501 | jsonFormat | json_format | c2nu_state.gd | ja | ja | über serve |
| 5533 | getNewest | get_newest | c2nu_state.gd | ja | ja | über serve |
| 5539 | replicate | replicate | c2nu_state.gd | ja | ja |  |
| 5546 | sequence | sequence | c2nu_state.gd | ja | ja |  |
| 5558 | asearch | asearch | c2nu_state.gd | ja | ja |  |
| 5571 | utf8ToLatin1 | utf8_to_latin1 | c2nu_state.gd | ja | ja |  |
| 5577 | latin1ToUtf8 | latin1_to_utf8 | c2nu_state.gd | ja | nein | wird im Original nirgends aufgerufen |
| 5583 | readFile | read_file | perl_compat.gd | ja | ja |  |

## c2connect.pl: Perl-Sub → GDScript-Funktion

| Zeile | Perl | GDScript | Datei | Implementiert | Getestet | Anmerkung |
|---:|---|---|---|---|---|---|
| 96 | doHelp | do_help | c2connect.gd | ja | ja |  |
| 115 | doLogin | do_login | c2connect.gd | ja | ja |  |
| 151 | doList | do_list | c2connect.gd | ja | ja |  |
| 182 | doDownloadResult | do_download_result | c2connect.gd | ja | ja |  |
| 242 | doUploadTurn | do_upload_turn | c2connect.gd | ja | ja |  |
| 296 | stateLoad | state_load | c2connect.gd | ja | ja |  |
| 316 | stateSave | state_save | c2connect.gd | ja | ja |  |
| 362 | stateSet | state_set | c2connect.gd | ja | ja |  |
| 371 | stateGet | state_get | c2connect.gd | ja | ja |  |
| 380 | stateQuote | state_quote | c2connect.gd | ja | ja |  |
| 392 | stateUnquote | state_unquote | perl_compat.gd | ja | ja |  |
| 405 | doStatus | do_status | c2connect.gd | ja | ja |  |
| 423 | httpCall | http_call | c2connect.gd | ja | ja | https nur im Port geprüft |
| 550 | httpEscape | http_escape | perl_compat.gd | ja | ja |  |
| 557 | httpBuildQuery | http_build_query | perl_compat.gd | ja | ja |  |
| 573 | jsonParse | json_parse | perl_compat.gd | ja | ja |  |
| 579 | jsonParse1 | json_parse1 | perl_compat.gd | ja | ja |  |
| 634 | readFile | read_file | perl_compat.gd | ja | ja |  |

Hauptprogramm (Optionen und Befehlsauswahl): `_main()` in `c2nu.gd` bzw. `c2connect.gd`.
