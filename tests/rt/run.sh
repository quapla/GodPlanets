#!/bin/bash
# compares translated programs (C++) with the originals (fpc Win64 under wine)
G=$(cd "$(dirname "$0")/../.." && pwd); B=${B:-/opt/godplanets/build}; W=$B/rt; mkdir -p $W; export WINEDEBUG=-all; ok=0; bad=0
for t in semantics strings mathf; do
  cp $G/tests/rt/$t.pas $W/; (cd $W && fpc -Twin64 -Mtp -O1 -o$t.exe $t.pas >$t.log 2>&1 || cat $t.log | grep -i error)
  python3 - <<P > $W/$t.json
import json; c='$G/compatibility/pascal/'
print(json.dumps(dict(prog='t_$t',main='$t',out='$W/$t/src',defs=['windows','win64','fpc'],incs=[],units=[dict(name=n,src=c+n.lower()+'.pas',stub=True,mode='tp') for n in('dos','SysUtils')]+[dict(name='$t',src='$W/$t.pas',mode='tp')])))
P
  python3 $G/tools/pas2cpp/pas2cpp.py $W/$t.json; F="-std=c++20 -O2 -w -fpermissive -fno-strict-aliasing -fwrapv -ftrivial-auto-var-init=zero -DPROG=t_$t -I$G/compatibility -I$W/$t/src"
  g++ $F $W/$t/src/*.cpp $G/compatibility/{rt,rt_real,rt_math,fpcreal/fpcreal,gp_dos,con_main}.cpp -o $W/$t.bin 2>&1 | grep error; (cd $W; wine $t.exe > $t.orig 2>/dev/null; ./$t.bin > $t.port; diff -a $t.orig $t.port && echo "PASS $t" || echo "DIFF $t")
done
