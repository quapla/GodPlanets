#!/bin/bash
# vpa_port.sh DIR SCALE actions...   fresh test game, translated VPA without a window (see vpa_script.cpp)
G=$(cd "$(dirname "$0")/.." && pwd); W=$1; S=$2; shift 2; mkdir -p $W; RT=${RT:-$G/vpa64}
cp $RT/{VPA64.MSG,VPA64.HLP,DISTTABL.DAT,VPA64.INI,RESOURCE.PLN,VPA64RUS.FNT} $W/
[ -n "$KEEP" ] || { rm -rf $W/spiel; python3 -I $G/tests/gamedata/make_testgame.py $W/spiel $GENARGS >/dev/null; }
B=${B:-/opt/godplanets/build/vpa_script}
[ -f $W/spiel/PLAYER${VPAPLAYER:-1}.RST ] && timeout 60 $B $W $W 1 "${VPAPLAYER:-1} spiel /B" > $W/batch.out 2>&1
# under wine without a console the original stops in /B before it writes the database: same starting point
[ -n "$LIKEWINE" ] && rm -f $W/spiel/VPA64_1.DB $W/spiel/PLAYER1.TRN
[ -n "$FROM" ] && { rm -rf $W/spiel; cp -a "$FROM" $W/spiel; }
timeout ${TMO:-200} $B $W $W $S "${VPAPLAYER:-1} spiel ${VPAARGS-/W}" "$@"
