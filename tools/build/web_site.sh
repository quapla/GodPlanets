#!/bin/bash
# web_site.sh   the browser version (call web.sh first): folder build/dist/web and build/dist/GodPlanets-VERSION-Web-POC.zip
set -e; cd "$(dirname "$0")/../.."; B=${GP_BUILD:-/opt/godplanets/build}; D=$B/dist/web; V=$(sed -n 's/^config\/version="\(.*\)"/\1/p' project.godot); mkdir -p $D/vpa64 $D/licenses
godot --headless --export-release Web $D/index.html 2>&1 | grep -E "ERROR|WARNING" | grep -v gdextension | head -20 || true
cp $B/web/vpa64.js $B/web/vpa64.wasm web/bridge.js web/start.bat web/start.sh web/server.ps1 web/htaccess.txt $D/; cp licenses/* LICENSES.md $D/licenses/
for f in LIESMICH README; do sed "s/@V@/$V/g" web/$f.txt > $D/$f.txt; done
for f in DISTTABL.DAT FCODES.TXT PICTURES.GP VPA64.HLP VPA64.INI VPA64.MSG VPA64RUS.FNT VPA64_RUS.HLP; do cp vpa64/$f $D/vpa64/; done
T=$(mktemp -d); cp -r $D $T/GodPlanets-Web; Z=$B/dist/GodPlanets-$V-Web-POC.zip; rm -f $Z; (cd $T; zip -qrX -9 $Z GodPlanets-Web); ls -la $D $Z
