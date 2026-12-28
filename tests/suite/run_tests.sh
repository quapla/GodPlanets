#!/bin/bash
# All tests of the suite and the VPA64 screen (headless).
P=$(cd "$(dirname "$0")/../.." && pwd); T=$(mktemp -d); rc=0
run () { echo "== $1"; timeout 150 godot --headless --path "$P" --script "res://tests/suite/$1.gd" > "$T/$1.log" 2>&1; local r=$?
  grep -E "FAIL|SCRIPT ERROR|Parse Error|TIMEOUT|fails:|RESULT|PASS" "$T/$1.log"; grep -q "SCRIPT ERROR" "$T/$1.log" && r=1; [ $r = 0 ] || { rc=1; echo "   -> code $r, see $T/$1.log"; }; }
python3 -I "$P/tests/suite/make_fixture.py" "$T/suite" EN
export VPA64SUITE_DIR=$T/suite XDG_DATA_HOME=$T/data
python3 -I "$P/tests/suite/make_fixture.py" "$T/de" DE; VPA64SUITE_DIR=$T/de run test_settings
python3 -I "$P/tests/suite/make_fixture.py" "$T/li" EN; VPA64SUITE_DIR=$T/li run test_lights
for t in test_server58 test_newfile test_markdown test_bios_keys test_vpa_screen test_check_turn; do run $t; done
run test_godplanet
python3 -I "$P/tests/suite/make_fixture.py" "$T/ai" DE; mkdir -p "$T/ai/vpa64"; cp "$P"/vpa64/* "$T/ai/vpa64/"; python3 -I "$P/tests/gamedata/make_testgame.py" "$T/ai/games/ai" >/dev/null
sed -i "s/^Dir=GAMMA/Dir=ai/; /^\[Game3\]/,/^\[Game4\]/s/^Player=3/Player=1/" "$T/ai/VPA64SUITE.INI"; VPA64SUITE_DIR=$T/ai run test_ai
mkdir -p "$T/xfer/vpa64"; VPA64SUITE_DIR=$T/xfer run test_transfer
echo "== help of VPA"; python3 "$P/tools/help.py" --check || rc=1
[ $rc = 0 ] && { echo "ALL GREEN"; rm -rf "$T"; } || echo "FAILED ($T)"
exit $rc
