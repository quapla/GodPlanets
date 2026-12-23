#!/bin/bash
# All tests of the suite and the VPA64 screen (headless).  With wine and SUITE_EXE (the console
# suite) the statistics and the INI after removing a game are compared with the original.
P=$(cd "$(dirname "$0")/../.." && pwd); T=$(mktemp -d); rc=0
SUITE_EXE=${SUITE_EXE-/opt/godplanets/build/refsrc/suite/out/vpa64suite.exe}
run () { echo "== $1"; timeout 150 godot --headless --path "$P" --script "res://tests/suite/$1.gd" > "$T/$1.log" 2>&1; local r=$?
  grep -E "FAIL|SCRIPT ERROR|Parse Error|TIMEOUT|fails:|RESULT|PASS" "$T/$1.log"; grep -q "SCRIPT ERROR" "$T/$1.log" && r=1; [ $r = 0 ] || { rc=1; echo "   -> code $r, see $T/$1.log"; }; }
python3 -I "$P/tests/suite/make_fixture.py" "$T/suite" EN
export VPA64SUITE_DIR=$T/suite XDG_DATA_HOME=$T/data
python3 -I "$P/tests/suite/make_fixture.py" "$T/de" DE; VPA64SUITE_DIR=$T/de run test_settings
for t in test_server58 test_newfile test_markdown test_bios_keys test_vpa_screen test_check_turn; do run $t; done
python3 -I "$P/tests/suite/make_fixture.py" "$T/orig" EN
run test_godplanet
if command -v wine >/dev/null && [ -f "$SUITE_EXE" ]; then
  echo "== original (wine)"; cp "$SUITE_EXE" "$T/orig/"; export WINEDEBUG=-all
  (cd "$T/orig" && printf 'S\nN\n\nQ\n' | timeout 60 wine vpa64suite.exe > stat.raw 2>/dev/null)
  cp "$T/suite/before.ini" "$T/orig/VPA64SUITE.INI"; (cd "$T/orig" && printf 'D\n2\nL\n\nQ\n' | timeout 60 wine vpa64suite.exe > /dev/null 2>&1)
  python3 -I - "$T" <<'P' || rc=1
import re,sys
t=sys.argv[1]
a=open(t+'/orig/stat.raw','rb').read().decode('latin1').replace('\r','')
a=a[a.index('STATISTICS'):]; a=a[:a.index('Press Enter')]
b=open(t+'/suite/stat.txt',encoding='utf-8').read().replace('\u2013','-')
norm=lambda s:[re.sub(r' - fetch the profiles again.*',' - fetch',x) for x in s.strip().split('\n')]
ok=norm(a)==norm(b); print('  ok    ' if ok else '  FAIL  ','statistics as the original')
if not ok: print(a,b,sep='\n=====\n')
x=open(t+'/orig/VPA64SUITE.INI','rb').read(); y=open(t+'/suite/after.ini','rb').read()
k=x==y; print('  ok    ' if k else '  FAIL  ','INI after removing a game as the original')
if not k: print(x.decode('latin1'),y.decode('latin1'),sep='\n=====\n')
sys.exit(not(ok and k))
P
fi
[ $rc = 0 ] && { echo "ALL GREEN"; rm -rf "$T"; } || echo "FAILED ($T)"
exit $rc
