#!/bin/bash
# Startet das Original (Wine, Xvfb) mit einem frischen Testspiel und fotografiert.
# run_original.sh ARBEITSORDNER BILD.png [Taste ...]   Tasten: xdotool-Namen, "wait:SEK", "shot:DATEI",
#   "click:X,Y" (Bildschirmkoordinaten; das 640x480-Fenster beginnt genau bei 4,30)
# Umgebung: EXE, RT (Laufzeitdateien), GENARGS (Parameter fuer make_testgame.py), VPAARGS, KEEP=1 (Spiel behalten)
set -e
HERE=$(cd "$(dirname "$0")" && pwd); W=$1; IMG=$2; shift 2
EXE=${EXE:-/opt/godplanets/build/fix/out/vpa64.exe}; RT=${RT:-/opt/godplanets/build/rtfiles}
mkdir -p "$W"; W=$(cd "$W" && pwd); case $IMG in /*) ;; *) IMG=$PWD/$IMG;; esac
cp "$EXE" "$RT"/{VPA64.MSG,VPA64.HLP,DISTTABL.DAT,VPA64.INI,RESOURCE.PLN,VPA64RUS.FNT} "$W/"
# Die Hilfe von GitHub gehoert zu 4.1.72; hier aus der Quelle des Uploads (4.1.78) gebaut
HHH=${HHH:-/opt/godplanets/orig/src/vpa64/src/vhlp/vpa.hhh}
[ -f "$HHH" ] && python3 -I "$HERE/../../tools/vhlpmake.py" "$HHH" "$W/VPA64.HLP"
if [ -n "$FROM" ]; then rm -rf "$W/spiel"; cp -a "$FROM" "$W/spiel"; KEEP=1; fi
[ -n "$KEEP" ] && [ -d "$W/spiel" ] || { rm -rf "$W/spiel"; python3 -I "$HERE/make_testgame.py" "$W/spiel" $GENARGS; }
export WINEDEBUG=-all XDG_RUNTIME_DIR=/run/user/$(id -u) W IMG
export VPAARGS=${VPAARGS-/W}; mkdir -p "$XDG_RUNTIME_DIR"
cd "$W"
xvfb-run -a -n $((100+$$%5000)) -s "-screen 0 1280x800x24" bash -c '
 # /B entpackt die RST ohne Rueckfrage (die Rueckfrage "Unpack (y/n)" braucht eine echte Konsole) und legt VPA64_n.DB an
 [ -f spiel/PLAYER${VPAPLAYER:-1}.RST ] && timeout 60 wine vpa64.exe ${VPAPLAYER:-1} spiel /B > batch.out 2>&1 < /dev/null
 wine vpa64.exe ${VPAPLAYER:-1} spiel $VPAARGS > wine.out 2>&1 < /dev/null & P=$!
 sleep ${START:-12}
 for k in "$@"; do case $k in wait:*) sleep ${k#wait:};; shot:*) import -window root -crop 640x480+4+30 +repage "${k#shot:}";; click:*) xdotool mousemove ${k#click:} 2>/dev/null || { p=${k#click:}; xdotool mousemove ${p%,*} ${p#*,}; }; sleep 0.3; xdotool click 1; sleep 0.7;; *) xdotool key "$k"; sleep 0.7;; esac; done
 import -window root -crop 640x480+4+30 +repage "$IMG"
 kill $P 2>/dev/null; wait $P 2>/dev/null; true' _ "$@"
echo "Bild: $IMG"
