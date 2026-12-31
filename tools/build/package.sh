#!/bin/bash
# package.sh [OUT]   version: config/version in project.godot;   needs a finished "ext.sh windows".  Writes to OUT (default build/dist):
#   GodPlanets-VERSION-Windows.zip         everything
#   GodPlanets-VERSION-Windows-Update.zip  only what changed since the version before (BASE=1.0.x: since that one, FULL=1: all but
#                                          GodPlanets.exe, for a release); never the texts, they are in the big one
#                                          and under src the changed sources (SRC=v1.0.x: since that one)
#   GodPlanets-VERSION-Linux.tar.gz        Linux x86_64, everything
set -e; O=${1:-/opt/godplanets/build/dist}; G=$(cd "$(dirname "$0")/../.." && pwd); V=$(sed -n 's/^config\/version="\(.*\)"/\1/p' $G/project.godot); T=$(mktemp -d); mkdir -p $O; cd $G
python3 tools/readme.py --check || exit 1		# 1.0.50: "1st start" and "History" must be of this version
python3 tools/help.py --check || exit 1
K=$(sed -n 's/^config\/core_version="\(.*\)"/\1/p' project.godot)      # version of the library: raise it when its sources change
N=$(find vpa/src core -name "*.cpp" -newer bin/libgodplanet.windows.x86_64.dll -o -name "*.h" -path "*/core/*" -newer bin/libgodplanet.windows.x86_64.dll | head -1); [ -z "$N" ] || { echo "$N is newer than the Windows library: run ext.sh windows first"; exit 1; }
[ "$K" = "$V" ] || git diff --quiet v$K -- vpa/src core compatibility tools/build/vpa.sh tools/build/ext.sh || { echo "library changed since v$K: set config/core_version to $V"; exit 1; }
godot --headless --path . --export-release "Windows Desktop" $T/GodPlanets.exe >$T/log 2>&1 || { cat $T/log; exit 1; }
R=$T/r/GodPlanets; P=$T/p/GodPlanets; mkdir -p $R $P/vpa64 $P/licenses
mv $T/GodPlanets.exe $R/; mv $T/GodPlanets.pck $T/*.dll $P/
cp vpa64/*.{DAT,GP,HLP,MSG,FNT} vpa64/FCODES.TXT $P/vpa64/; cp vpa64/VPA64.INI $P/vpa64/VPA64.INI.vorlage; cp licenses/* LICENSES.md $P/licenses/; for f in LIESMICH README; do sed "s/@V@/$V/g; s/@D@/$(date +%d.%m.%Y)/" documentation/$f.txt > $P/$f.txt; done

(cd $T/p; rm -f $O/GodPlanets-$V-Windows*.zip; cp -r GodPlanets $T/u; U=$T/u
  if [ -z "$FULL" ]; then BASE=${BASE:-$( (ls $O | sed -n 's/^GodPlanets-\(1\.0\.[0-9]*\)-Windows\.zip$/\1/p'; echo $V) | sort -Vu | grep -B1 -x "$V" | head -1)}; mkdir $T/b; unzip -oq $O/GodPlanets-$BASE-Windows.zip -d $T/b
    (cd $U; rm -f LIESMICH.txt README.txt; find . -type f | while read -r f; do if cmp -s "$f" "$T/b/GodPlanets/$f"; then rm "$f"; fi; done; find . -type d -empty -delete); echo "update since $BASE:"; (cd $U; find . -type f); fi
  mkdir $T/z; mv $U $T/z/GodPlanets; (cd $T/z; zip -qrX $O/GodPlanets-$V-Windows-Update.zip GodPlanets); cp -r $T/r/GodPlanets/. GodPlanets/; zip -qrX $O/GodPlanets-$V-Windows.zip GodPlanets; rm GodPlanets/GodPlanets.exe)
# the changed sources go into the update, under src: since SRC=v1.0.x, else since the version before
SRC=${SRC:-$(git describe --tags --abbrev=0 --match 'v1.0.*' --exclude "v$V" HEAD)}; S=$T/s/GodPlanets/src; mkdir -p $S
git diff --name-only -z --no-renames --diff-filter=d $SRC HEAD | xargs -0 git archive HEAD -- | tar -x -C $S
{ echo "GodPlanets V$V: sources changed since ${SRC#v} (A = new, M = changed, D = gone)"; echo; git diff --name-status --no-renames $SRC HEAD; } > $S/CHANGED.txt
(cd $T/s; zip -qrX $O/GodPlanets-$V-Windows-Update.zip GodPlanets); echo "sources since $SRC: $(git diff --name-only $SRC HEAD | wc -l) files"
L=$T/l/GodPlanets; mkdir -p $L; godot --headless --path . --export-release "Linux" $L/GodPlanets.x86_64 >$T/log 2>&1 || { cat $T/log; exit 1; }
cp -r $P/vpa64 $P/licenses $P/{LIESMICH,README}.txt $L/; tar -C $T/l -czf $O/GodPlanets-$V-Linux.tar.gz GodPlanets
sha256sum $R/GodPlanets.exe; ls -la $O; rm -rf $T
