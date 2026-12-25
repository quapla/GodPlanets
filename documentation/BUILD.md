# Bauen

Ubuntu 24.04. Projekt nach `/opt/godplanets/GodPlanet` holen (`git clone https://github.com/quapla/GodPlanets /opt/godplanets/GodPlanet`), dort einmalig `bash tools/setup.sh` (Compiler, Godot 4.5.1, godot-cpp).

| Schritt | Befehl |
|---|---|
| VPA und Testprogramm | `bash tools/build/vpa.sh` |
| Godot-Erweiterung | `bash tools/build/ext.sh linux`, `… windows` |
| Prüfen | `python3 tests/check.py`, vollständig mit `--all` |
| Pakete (Windows, Windows-Update, Linux) | `bash tools/build/package.sh` |
| Update seit einer bestimmten Fassung, oder alles außer der EXE | `BASE=1.0.x` oder `FULL=1` vor `bash tools/build/package.sh` |

Die Version steht nur in `project.godot` (`config/version`). Direktstart ohne Suite: `GodPlanets.exe -- vpa 1 spielordner /FI` (Ordner relativ zu `vpa64`).
Ablauf, Testspiele und offene Punkte: [ABLAUF.md](ABLAUF.md). Bis 1.0.1 wurde `vpa/src` aus Pascal erzeugt; der Übersetzer liegt in der Versionsgeschichte.

`config/core_version` in `project.godot` ist die Fassung der letzten Änderung an der Bibliothek (DLL/so). Sie wird nur erhöht, wenn sich `vpa/src`, `core` oder `compatibility` ändern; `package.sh` prüft das. Sonst bleibt die DLL gleich und fehlt im Update.
