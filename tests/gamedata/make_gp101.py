"""planets.nu test game (made up) for the changes of GodPlanets 1.0.1:  make_gp101.py c2nu.pl DIR
Player 6 = Cyborg with cyborgmaxnativetaxrateadjustment 35, own ship 1 with the Disruption Field (hull 2050), fights with it,
two Bird players (known owners and sensor sweeps), a minefield whose code a ship has learned."""
import os,subprocess,sys
sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','c2nu')); import gen_state as g
pl,out=sys.argv[1:3]; os.makedirs(out); os.chdir(out)
d=g.gen(68,players=6,races=[3,5,6,3,7,1],me=3,vcrs=6,planets=60,ships=60,messages=3); r=d['rst']; P={p['id']:p for p in r['planets']}
r['settings']['cyborgmaxnativetaxrateadjustment']=35
for i,(a,b,c) in {3:('The Birds','Birds','Bird'),5:('The Pirates','Pirates','Pirate'),6:('The Cyborg','Cyborg','Cyborg'),1:('The Feds','Feds','Fed')}.items():
    next(x for x in r['races'] if x['id']==i).update(name=a,shortname=b,adjective=c)
h=dict(next(x for x in r['hulls'] if x['id']==2048)); h.update(id=2050,name='Bloodfang Corruptor',beams=6,launchers=4,fighterbays=0,isbase=False); r['hulls']=[x for x in r['hulls'] if x['id']!=2048]+[h]
mine=[s for s in r['ships'] if s['ownerid']==3]; foe=[s for s in r['ships'] if s['ownerid'] not in(3,6)]
mine[0].update(hullid=2050,beamid=5,beams=6,torpedoid=6,torps=4,bays=0,ammo=30,damage=0,crew=200)
foe[0].update(x=mine[0]['x'],y=mine[0]['y'],hullid=30,beams=5,bays=5,torps=0,damage=0)
for i,(l,o1,o2) in enumerate(((2050,3,2),(2050,3,6),(30,3,2),(30,2,3))):
    v=r['vcrs'][i]; v.update(battletype=0,leftownerid=o1,rightownerid=o2); v['left'].update(hullid=l,shield=100,damage=0,beamcount=6,beamid=5,raceid=6); v['right'].update(hullid=30 if i<3 else 2050,shield=100,damage=0,beamcount=6,beamid=5,raceid=5)
n=300; own4=[p for p in r['planets'] if p['ownerid']==4][:2]; own1=[p for p in r['planets'] if p['ownerid']==1][:1]; free=[p for p in r['planets'] if p['ownerid']==0][:1]
for p in own4+own1+free:
    n+=1; p['name']='Welt%d'%p['id']; r['messages'].append(dict(id=n,turn=17,headline='Ship 5 ID#5',body=f"We have detected activity on {p['name']} ID#{p['id']}<br/>We think them to be Birds<br/>Sensor sweep shows medium activity",messagetype=14,target=5,ownerid=3,x=p['x'],y=p['y']))
s=mine[1]; s.update(friendlycode='xY7',x=2500,y=2500)
r['minefields']=[dict(id=20,x=2500,y=2500,ownerid=5,units=10000,isweb=False,infoturn=17,friendlycode='',radius=100),dict(id=21,x=1500,y=1510,ownerid=5,units=10000,isweb=False,infoturn=17,friendlycode='',radius=100)]
r['relations']=[]; n+=1; r['messages'].append(dict(id=n,turn=17,headline='Ship ID#%d'%s['id'],body='The minefield has granted us safe passage',messagetype=19,target=s['id'],ownerid=3,x=2500,y=2500))
open('c2rst.txt','wb').write(g.dumps(d)); open('c2nu.ini','w').write('user=tester\napikey=k\ngameid=12345\n')
print(subprocess.run(['perl',pl,'unpack2'],capture_output=True,text=True,errors='replace').stdout[-300:]); print('sweeps (Birds 2 expected):',[p['id'] for p in own4],'first Birds:',[p['id'] for p in own1+free],'ship',mine[0]['id'],s['id'])
