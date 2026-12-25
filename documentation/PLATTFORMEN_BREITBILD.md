# Andere Plattformen und Breitbild – Prüfung vom 23.12.2026

## Plattformen

| Umgebung | Befund | Fehlt noch | Aufwand |
|---|---|---|---|
| Linux x86-64, Steam Deck | wird seit 1.0.0 mitgebaut, Weitergabe nur bei einem Release; Suite und VPA `/B` gestartet, alle Bildvergleiche der Tests laufen ohnehin mit dem Linux-Bau | Paket, Test auf echten Rechnern | sehr klein |
| Linux ARM64 (Raspberry Pi 5) | VPA unverändert für ARM64 übersetzt; unter QEMU 12 von 12 Bildern und alle Spieldateien gleich mit x86-64 (`-fsigned-char -ffp-contract=off`) | godot-cpp für ARM64, Paket | klein |
| macOS | Kern ist POSIX und auf ARM64 geprüft | Bau auf einem Mac (Apple-SDK), Signatur und Beglaubigung mit Apple-Entwicklerkonto, sonst Warnung beim Start | mittel |
| Android | Kern auf ARM64 geprüft | NDK (hier nicht erreichbar), Bedienung ohne Tastatur für VPA, Zugriff auf Spielordner | groß |
| iPhone, iPad | seit 1.0.0 ohne Randgen: kein eigener Prozess mehr nötig, Kern auf ARM64 geprüft | Bau auf einem Mac, Apple-Entwicklerkonto, Bedienung ohne Tastatur (wie Android), Rechte an RESOURCE.PLN | groß |
| Browser | keine Prozesse, keine direkten Netzverbindungen für c2nu, Spielordner nur im Browser-Speicher | – | nicht sinnvoll |

### Nachprüfung 25.12.2026 (V1.0.20, angenommen: Tastatur per Bluetooth an Tablets)

- **macOS:** ganze Bibliothek mit godot-cpp für ARM64 und Intel unter Linux gebaut (clang 22 aus `ziglang`), nichts ausgeführt. Nötig: doppelte Vorgabe in `gp_graph.cpp` (`page`) entfernen, `-fsigned-char -ffp-contract=off`.
- **Linux ARM64:** ebenso vollständig gebaut, diesmal nicht ausgeführt.
- **iPad, Android:** SDK/NDK hier nicht verfügbar; Bau nur auf GitHub-Rechnern (macOS- und Linux-Läufer) oder eigenem Mac.
- **Gemeinsam nötig für macOS, iPad, Android:** `Suite.base_dir` und `vpa64` liegen neben dem Programm; dort darf man nicht schreiben. Datenordner verlegen, Dateien beim ersten Start auspacken. `builtin.gd`, `perl_compat.gd` (gzip) kennen nur Windows/Linux.
- **Tasten:** VPA braucht F1–F12, Esc, Alt+Buchstabe; am Gerät prüfen, Ersatz für fehlende Tasten vorsehen.

## Breitbild

Seit 1.0.3 eingebaut (Karte und Leiste), siehe CHANGELOG 1.0.3-0. Die übrigen Seiten stehen in der alten Aufteilung mittig.

| Bildschirm | logisches Bild | Karte |
|---|---|---|
| 4:3 | 640×480 | 384×480 |
| 16:10 | 768×480 | 512×480 |
| 16:9 | 854×480 | 598×480 |
| 21:9 | 1146×480 | 890×480 |
| 32:9 | 1706×480 | 1450×480 |
