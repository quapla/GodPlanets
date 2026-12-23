# Bauen

Ubuntu 24.04. Die Skripte erwarten das Projekt unter `/opt/godplanets/GodPlanet` (`git clone https://github.com/quapla/GodPlanets /opt/godplanets/GodPlanet`). Einmalig `bash tools/setup.sh` (Compiler, Godot 4.5.1, godot-cpp, Originale).

| Schritt | Befehl | Ergebnis |
|---|---|---|
| Übersetzerkonfiguration | `python3 tools/mkconfig.py` | `/opt/godplanets/build/*.json` |
| VPA übersetzen, kompilieren, Testprogramm | `bash tools/build/vpa.sh` | `vpa/src/*.cpp`, `/opt/godplanets/build/vpa_script` |
| Godot-Erweiterung | `bash tools/build/ext.sh linux` / `… windows` | `bin/libgodplanet.*` |
| Windows-Programm | `godot --headless --path . --export-release "Windows Desktop" ZIEL/GodPlanets.exe` | EXE + DLL; Ordner `vpa64/` danebenlegen |

`vpa/src`, `compatibility/fpcreal`, `compatibility/fpgraph` sind erzeugt: nie von Hand ändern.
Änderungen gehören in die Pascal-Quelle, in `compatibility/` oder als Eintrag in `PT` von `tools/mkconfig.py`.

Direktstart ohne Suite: `GodPlanets.exe -- vpa 1 spielordner /FI` (Ordner relativ zu `vpa64`).

Version: `config/version` in `project.godot`.
Weitergabe: `bash tools/build/package.sh 1.0.0` erzeugt das vollständige Windows-Paket, ein kleines Update-Paket (ohne GodPlanets.exe) und ein Linux-Archiv. Die Laufzeit ändert sich nur mit der Godot-Fassung, dem Icon oder dem Namen.
Anleitung neu erzeugen: `python3 tools/guide.py /opt/godplanets/orig/src/suite-hilfe suite/guide`.
