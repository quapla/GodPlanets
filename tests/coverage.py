#!/usr/bin/env python3
"""which translated routines are executed by the scenes (port only, gcov build from tools/build/cov.sh);
writes documentation/PORTING_MATRIX.md and fills FUNCTION_MATRIX.md is left to tools/function_matrix.py"""
import sys,os,subprocess,re,glob,json,collections
G=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0,G+'/tests'); C='/opt/godplanets/build/cov'
import scenes
def acts(name):
    p=[]
    for a in scenes.S.get(name) or scenes.R[name]:
        if isinstance(a,tuple): p.append(f'click:{a[0]},{a[1]}')
        elif a[:5]=='wait:': p.append(f'wait:{int(float(a[5:])*1000)}')
        elif a[0]=='*' and len(a)>1: pass
        elif a=='SAVE': p+=[f'key:{0x2D00}','wait:500','key:121','wait:500']
        elif len(a)==1 and a.isupper(): p.append(f'key:{ord(a)}')
        else: p.append(('ckey' if a[:5]=='ctrl+' and len(a)==6 else 'key')+f':{scenes.code(a)}')
    return p
if 'run' in sys.argv:
    for f in glob.glob(C+'/*.gcda'): os.remove(f)
    for i,(n,env) in enumerate([(n,{'GENARGS':'--host '+h}) for h in('thost','phost') for n in scenes.S if n[:2]!='nu']+[(n,{'FROM':'/tmp/nugame2','VPAPLAYER':'6'}) for n in scenes.S if n[:3]!='sav']+[('main',{'FROM':'/tmp/nugame','VPAPLAYER':'6'})]+[(f'rnd{i}',{'GENARGS':'--host '+('thost' if i in(1,2,3,4,5,6,13,27,28,29,30) else 'phost')}) for i in(*range(1,14),*range(21,35))]+[(f'rnd{i}',{'FROM':'/tmp/nugame2','VPAPLAYER':'6'}) for i in range(41,50)]):
        r=subprocess.run(['bash',G+'/tests/vpa_port.sh','/tmp/cov','1']+acts(n),env=dict(os.environ,B='/opt/godplanets/build/vpa_cov',TMO='280',**env),capture_output=True); print(n,env,r.returncode,flush=True)
m=json.load(open('/opt/godplanets/build/vpao-g++/gen/vpa_matrix.json')); ex={}
for o in glob.glob(C+'/*.gcno'):
    r=subprocess.run(['gcov','-f','-n','-m','-o',C,o],capture_output=True,text=True,cwd='/opt/godplanets/GodPlanet').stdout
    for a,b in re.findall(r"Function '([^']+)'\n(?:Lines executed:([\d.]+)%|No exec)",r): ex[a]=max(ex.get(a,0),float(b or 0))
cx=collections.defaultdict(float)
for k,v in ex.items():
    k=re.sub(r'^\[?.*? ','',k) if False else k; q=k.split('(')[0].replace('GodPlanet::','').split(' ')[-1]; cx[q.lower()]=max(cx[q.lower()],v)
rows=[]; n=h=0; per=collections.OrderedDict()
def find(u,name):
    p=name.split('.'); c=[f'u{u}::{p[0]}'.lower()] if len(p)==1 else [f'u{u}::{p[0]}_f::{p[1]}'.lower(),f'u{u}::{p[0]}::{p[1]}'.lower()]
    v=[cx[x] for x in c if x in cx]
    if not v and len(p)==2: v=[y for x,y in cx.items() if x.startswith(f'u{u}::'.lower()) and x.endswith(f'{p[0]}_f::{p[1]}'.lower())]
    w=[y for x,y in cx.items() if x==f'u{u}::{p[-1]}_f::run'.lower() or (x.startswith(f'u{u}::'.lower()) and x.endswith(f'::{p[-1]}_f::run'.lower()))]
    return max(v+w) if v+w else None
for u,name,f,line,cpp,_ in m:
    v=find(u,name); per.setdefault(u,[0,0]); per[u][0]+=1
    if v: per[u][1]+=1
    rows.append((u,name,f,line,cpp,v))
o=['# Portierungsmatrix VPA','','Erzeugt von `tests/coverage.py`. Jede Routine wurde Anweisung für Anweisung übersetzt. „Ausgeführt“ = Anteil der Zeilen, die in den Vergleichsszenen','durchlaufen wurden (Bilder und Dateien der Szenen sind mit dem Original verglichen). **Leer = übersetzt, aber noch nie ausgeführt, also ungetestet.**','','| Unit | Routinen | davon ausgeführt |','|---|---:|---:|']
o+=[f'| {u} | {a} | {b} |' for u,(a,b) in per.items()]+[f'| **Summe** | {sum(a for a,_ in per.values())} | {sum(b for _,b in per.values())} |','','| Unit | Routine | Quelle | Ziel | Ausgeführt |','|---|---|---|---|---:|']
o+=[f'| {u} | {n} | {f}:{l} | {c} | {f"{v:.0f} %" if v else ""} |' for u,n,f,l,c,v in rows]
open(G+'/documentation/PORTING_MATRIX.md','w').write('\n'.join(o)+'\n'); print('\n'.join(o[6:6+len(per)+3]))
