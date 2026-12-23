import json,os
b='/opt/godplanets/orig/src/'; c='/opt/godplanets/GodPlanet/compatibility/pascal/'
stub=[dict(name=n,src=c+n.lower()+'.pas',stub=True,mode='tp') for n in('ptcgraph','dos','SysUtils','GPHost')]
def d(p,skip=()): return [dict(name=f[:-4],src=b+p+'/'+f) for f in sorted(os.listdir(b+p)) if f.endswith('.pas') and f not in skip]
def dump(n,**k): json.dump(k,open(f'/opt/godplanets/build/{n}.json','w'))
v=stub+[dict(name=n,src=c+n+'.pas') for n in('keyboard','mouse','tpcompat','portwin','pcspk')]+d('vpa64/src/unit',('keyboard.pas','mouse.pas','tpcompat.pas','portwin.pas','pcspk.pas','ptccrt.pas'))+d('vpa64/src/vpa')+d('vpa64/src/cc')+d('vpa64/src/vhlp',('vhlpmake.pas','vhlpshow.pas'))
for x in v:
    if x['name'] in('scrsaver','ccfileut') and os.path.exists(c+x['name']+'.pas'): x['src']=c+x['name']+'.pas'
    if x['name']=='ccfileut': x['name']='ccFileUtil'
base=['windows','win64','fpc','cpu64']
o='/opt/godplanets/GodPlanet/'
import sys; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); from vpa64_fixes import FIX
PT={**FIX,'screen.pas':[["  if c>' ' then\n    for r:=0 to 15 do","  SmoothBegin;\n  if c>' ' then\n    for r:=0 to 15 do"],["  SetFillStyle(fs.Pattern,fs.Color);\n  SetViewPort(vp.x1","  SmoothEnd;\n  SetFillStyle(fs.Pattern,fs.Color);\n  SetViewPort(vp.x1"]]}
dump('vpa',patches=PT,prog='vpa',main='vpa',out=o+'vpa/src',defs=base+['vpa_','fpc'],incs=[b+'vpa64/src/vpa',os.path.dirname(os.path.abspath(__file__))+'/../resources/font',b+'vpa64/src/cc'],units=v)
