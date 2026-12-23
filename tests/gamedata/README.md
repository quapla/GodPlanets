# Synthetisches Testspiel

Erfunden und deterministisch, keine fremden Datendateien. Volk 1 (eigenes), Runde 12, 200 Planeten,
25 Schiffe (15 eigene, 10 fremde), 3 Basen je Volk, 4 Minenfelder (eins Netz), 1 Ionensturm, 1 UFO, 5 Nachrichten, 1 VCR.
Heimatwelt: Planet 178 bei (2671,1975) (bei `--seed 4711`).

    python3 make_testgame.py ZIELORDNER [--player 1..11] [--second VOLK] [--turn 12] [--host thost|phost] [--seed 4711]

Erzeugt: RACE.NM PLANET.NM STORM.NM XYPLAN.DAT HULLSPEC.DAT TRUEHULL.DAT ENGSPEC.DAT BEAMSPEC.DAT TORPSPEC.DAT PLAYERn.RST

## VPA starten (Port)
Arbeitsordner mit Laufzeitdateien (VPA64.MSG VPA64.HLP DISTTABL.DAT VPA64.INI RESOURCE.PLN), Unterordner `spiel`:

1. `vpa64 1 spiel /B`  entpackt PLAYER1.RST ohne Rueckfrage. Ohne /B fragt VPA in der Konsole
   `Unpack (y/n) ?` und wartet auf y; dann genuegt ein einziger Aufruf.
2. `vpa64 1 spiel /W`  Hauptkarte im 640x480-Fenster.

Die RST wird nach dem Entpacken geloescht ([Interface] DeleteRST=On): fuer jeden Lauf neu erzeugen.

VPA schreibt seine Konsolenausgabe zusaetzlich nach `VPA64CON.LOG` im Arbeitsordner (in einer Pipe bleibt sie leer).
Laufzeitdateien auf GitHub sind Stand 4.1.72: VPA64.HLP deshalb aus dem Upload bauen
(`tools/vhlpmake.py orig/src/vpa64/src/vhlp/vpa.hhh VPA64.HLP`); `run_original.sh` tut das selbst.

## Original unter Wine

    ./run_original.sh /tmp/lauf /tmp/ende.png [Taste | click:X,Y | wait:SEK | shot:DATEI] ...

Beispiel: `./run_original.sh /tmp/lauf /tmp/e.png click:403,276 shot:/tmp/planet.png b shot:/tmp/basis.png`
Tasten sind xdotool-Namen (F3, Escape, alt+d). Klickkoordinaten = Bildschirm; logisch = (X-4, Y-30).
Umgebung: GENARGS="--host phost", VPAARGS, START=Sekunden, KEEP=1 (Spielordner weiterverwenden).
