#!/bin/bash
# Reference programs for scenes.py from the original sources with the corrections of tools/vpa64_fixes.py:
# build/fix/out/vpa64.exe, and build/fixs/out/vpa64.exe with RandSeed:=4711 instead of Randomize (scenes fight, rnd, each)
G=$(cd "$(dirname "$0")/.." && pwd); S=${S:-/opt/godplanets/orig/src/vpa64}; B=${B:-/opt/godplanets/build}
for n in fix fixs; do [ -e $B/$n ] && { echo "$B/$n already exists"; continue; }
  python3 $G/tools/vpa64_fixes.py "$S" $B/$n || exit 1
  [ $n = fixs ] && { sed -i 's/Randomize;/RandSeed:=4711;/' $B/$n/src/vpa/vpadata.pas; grep -q 'RandSeed:=4711' $B/$n/src/vpa/vpadata.pas || exit 1; }; (cd $B/$n && sh build.sh); done
[ -d $B/rtfiles ] || { cp -a ${RTO:-/opt/godplanets/ref/VPA64/vpa64} $B/rtfiles; cp $G/vpa64/VPA64.MSG $B/rtfiles/; }
