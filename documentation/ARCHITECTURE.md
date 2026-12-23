# GodPlanet – Architektur (verbindlich für alle Agenten)

Pfade: Projekt `/opt/godplanets/GodPlanet` (Godot-Projektwurzel = Repo-Wurzel, Godot 4.5.1).
Originale (NUR LESEN): `/opt/godplanets/orig/src` (Upload), `/opt/godplanets/ref/VPA64` (GitHub quapla/VPA64 8e87a1d).
Gebaute Win64-Referenzprogramme: `/opt/godplanets/build/refsrc/*/out/*.exe` (laufen unter `wine`).

| Schicht | Sprache | Inhalt |
|---|---|---|
| core/ (GDExtension, C++, namespace GodPlanet) | generiert aus Pascal durch tools/pas2cpp.py + handgeschriebene Laufzeit compatibility/ | VPA |
| suite/, ui/ | GDScript | Fenster-Suite (aus suite-godot übernommen), VPA-Bildschirm |
| c2nu/ | GDScript | Port von c2nu.pl und c2connect.pl |

## Native Klasse `GodPlanetCore` (RefCounted, Singleton-Nutzung; ein Programm zur Zeit)
- `start(program:String, args:PackedStringArray, cwd:String, exe_dir:String) -> bool`  program = "vpa"; exe_dir = Ordner, der als Ordner der EXE gilt (FindShared: RESOURCE.PLN usw.)
- `is_running() -> bool`, `exit_code() -> int`, `stop()`
- `take_output() -> PackedByteArray` neue Konsolenausgabe (CP437), `in_graphics() -> bool`
- `frame_serial() -> int`, `frame_size() -> Vector2i` (640·S × 480·S), `frame_rgba() -> PackedByteArray`
- `set_scale(s:int)` vor dem Start: S = 1..4 interne Zeichenauflösung
- `push_key(bios_code:int)` BIOS-Code wie Unit Keyboard (ASCII bzw. Scan<<8)
- `set_mods(mask:int)` 1=RShift 2=LShift 4=Ctrl 8=Alt
- `push_mouse(x:int, y:int, buttons:int)` logische 640×480-Koordinaten, 1=L 2=R 4=M; `push_wheel(dir:int)` +1/-1
- `take_mouse_warp() -> Vector2i` (-1,-1 = keine) Programm hat den Zeiger gesetzt
- `sound_hz() -> int` aktuelle PC-Speaker-Frequenz

Regeln: Originalverhalten vor Verschönerung; keine Hotkey-, Menü-, Dialogänderung; Fehler des Originals nicht still korrigieren,
sondern in `documentation/` dokumentieren. Copyright-Köpfe erhalten. Keine Commits durch Agenten (macht der Leiter).
Kein Netzwerkzugriff auf planets.nu, keine Zugangsdaten.
