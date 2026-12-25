#!/usr/bin/env python3
"""Builds and checks what was changed (git: since the last commit, or --since REV).
  python3 tests/check.py            VPA, start test, suite, c2nu - only the parts that are touched
  python3 tests/check.py --all      everything, before a release (about 5 minutes); then packages with tools/build/package.sh"""
import os,subprocess,sys,time
G=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(G)
rev=sys.argv[sys.argv.index('--since')+1] if '--since' in sys.argv else 'HEAD'; al='--all' in sys.argv
sh=lambda *a: subprocess.run(a,capture_output=True,text=True).stdout.split('\n')
C=[f for f in sh('git','diff','--name-only',rev)+sh('git','ls-files','--others','--exclude-standard') if f]
hit=lambda *p: al or any(f.startswith(p) for f in C)
vpa=hit('vpa/','compatibility/','vpa64/','tests/vpa_','tests/play.py','tests/gamedata/')
S=[]
if vpa: S+=[('VPA (Linux)',['bash','tools/build/vpa.sh']),('start test',['python3','tests/play.py','--starttest'])]
if vpa or hit('core/','project.godot','tools/build/'): S+=[('library Linux',['bash','tools/build/ext.sh','linux']),('library Windows',['bash','tools/build/ext.sh','windows'])]
if vpa or hit('suite/','ui/','core/','c2nu/','project.godot','tools/help.py','tests/suite/'): S+=[('suite, screen, help',['bash','tests/suite/run_tests.sh'])]
if hit('c2nu/','tests/c2nu/'): S+=[('c2nu',['sh','tests/c2nu/run.sh']+([] if al else ['--fast']))]
rc=0
for n,c in S:
    t=time.time(); r=subprocess.run(c,capture_output=True,text=True); print(f"{'ok  ' if not r.returncode else 'FAIL'}  {n}  ({time.time()-t:.0f} s)",flush=True)
    if r.returncode: rc=1; print((r.stdout+r.stderr)[-3000:]); break
print('nothing to check' if not S else 'ALL GOOD' if not rc else 'FAILED'); sys.exit(rc)
