#!/bin/bash
# Exports a copy of the project for Windows and drives it under wine + Xvfb.
#   windows_probe.sh OUTPUT_FOLDER ["VpaOptions"]      needs export templates, wine, xvfb-run, xdotool, import
P=$(cd "$(dirname "$0")/../.." && pwd); O=$1; export VOPT=$2; X=$(mktemp -d)
RG=${RG:-/opt/godplanets/build/refsrc/randgen64/out/randgen64.exe}
mkdir -p "$O" "$X/out" "$X/randgen/bin"; cp -r "$P"/{project.godot,suite,ui,licenses,tests} "$X/"; cp "$RG" "$X/randgen/bin/randgen64.exe"; touch "$X/out/.gdignore"
printf '[gd_scene load_steps=2 format=3]\n[ext_resource type="Script" path="res://tests/suite/windows_probe.gd" id="1"]\n[node name="P" type="Node"]\nscript = ExtResource("1")\n' > "$X/probe.tscn"
sed -i 's#run/main_scene=.*#run/main_scene="res://probe.tscn"#' "$X/project.godot"
cat > "$X/export_presets.cfg" <<'C'
[preset.0]
name="Windows Desktop"
platform="Windows Desktop"
runnable=true
export_filter="all_resources"
include_filter="*.cat,*.beispiel,*.example,suite/guide/*.md,licenses/*,randgen/bin/*"
exclude_filter=""
export_path="out/gp.exe"
[preset.0.options]
binary_format/embed_pck=true
binary_format/architecture="x86_64"
application/modify_resources=false
C
godot --headless --path "$X" --import >/dev/null 2>&1; godot --headless --path "$X" --export-debug "Windows Desktop" out/gp.exe 2>&1 | grep -i error
cd "$X/out"; python3 -I "$P/tests/suite/make_fixture.py" fx EN; export O VPA64SUITE_DIR="Z:${X//\//\\}\\out\\fx" WINEDEBUG=-all
xvfb-run -a -s "-screen 0 1600x1000x24" bash -c '
wine gp.exe --log-file probe.log --rendering-driver opengl3 >/dev/null 2>&1 & W=$!
for i in $(seq 80); do sleep 0.5; grep -q READY probe.log 2>/dev/null && break; done
import -window root "$O/windows_start.png"
for k in a shift+a F3 ctrl+Left alt+d KP_Add shift+F11 Escape ctrl+w; do xdotool key $k; done
xdotool mousemove 800 500; sleep 0.3; xdotool click 1; xdotool click 4; sleep 0.5; xdotool key F11; sleep 1.5
import -window root "$O/windows_after_F11.png"; for i in $(seq 40); do sleep 0.5; grep -q closed probe.log && break; done; sleep 2'
grep -a -A99 "^LOG" probe.log | grep -a "randgen64\|RANDGEN\|^mode\|^warp\|^keys\|^mods\|^mouse\|^full\|^closed" | tee "$O/windows_probe.txt"
grep -qa "^keys \[97, 65, 15616, 29440, 8192, 43, 34560, 27, 23\]" probe.log && grep -qa "^warp 123,45 -> .*\[123, 45, 0\]" probe.log && echo OK || { echo FAILED; exit 1; }
rm -rf "$X"
