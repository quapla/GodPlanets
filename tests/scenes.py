#!/usr/bin/env python3
"""GodPlanet - same key strokes and clicks in the original (wine) and in the port; compares 640x480 pictures pixel by pixel
and afterwards all files of the game directory.   scenes.py [name ...] [--host phost] [--reuse]"""
import subprocess,sys,os,shutil,re
G=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); B='/opt/godplanets/build/scenes'
F={**{f'F{i}':0x3B00+(i-1)*256 for i in range(1,11)},'Return':13,'Escape':27,'space':32,'Tab':9,'BackSpace':8,'Up':0x4800,'Down':0x5000,'Left':0x4B00,'Right':0x4D00,'Home':0x4700,'End':0x4F00,'Prior':0x4900,'Next':0x5100,'Insert':0x5200,'Delete':0x5300,'plus':43,'minus':45,'question':63,'slash':47,'asterisk':42,'period':46,'comma':44,'equal':61,'numbersign':35}
ROW={**{c:0x1000+i*256 for i,c in enumerate('qwertyuiop')},**{c:0x1E00+i*256 for i,c in enumerate('asdfghjkl')},**{c:0x2C00+i*256 for i,c in enumerate('zxcvbnm')}}
def code(k):
    if k=='alt+shift+e': return 0xF000
    if k.startswith('alt+'):
        q=k[4:]; return ROW[q] if q in ROW else 0x6800+(int(q[1:])-1)*256 if q[0]=='F' else 0x7800+(int(q)-1)*256
    if k.startswith('ctrl+'):
        q=k[5:]; return (0x5E00+(int(q[1:])-1)*256 if int(q[1:])<11 else 0x8900) if q[0]=='F' and len(q)>1 else ord(q)-96
    if k.startswith('shift+'):
        q=k[6:]; return (0x5400+(int(q[1:])-1)*256 if int(q[1:])<11 else 0x8700) if q[0]=='F' and len(q)>1 else F[q] if q in F else ord(q.upper())
    return F[k] if k in F else ord(k)
HOME=(399,247)
S={
 'ship1':[HOME,'1','*a','m','*m','Down','Down','Return','*m2','e','*e','Down','Return','*e2','f','A','b','c','*f','n','X','y','z','Return','*n','w','7','*w','Q','*q','Escape','c','*c','Down','shift+Left','*c2','Right','Right','Right','*c3','Return','*c4','t','*t','Escape','u','*u','y','*y','Up','Up','Return','*y2','Escape','F2','wait:1','*z','SAVE'],
 'ship2':[HOME,'2','Return','*a',(330,200),'*b','Return','*c','2','Return',(300,300),'Return','*d','space',(380,240),'*e','Escape','l','*l','Escape','i','*i','Escape','r','v','*v','Escape','p','*p','r','k','*k','Escape','s','*s','Right','Right','Return','*s2','SAVE'],
 'base1':[HOME,'b','d','*d','Right','Right','Return','*d2','t','*t','Right','Down','Right','Return','*t2','y','*y','plus','Right','Right','Return','*y2','Escape','b','*b','plus','*b1','Right','plus','*b2','Right','plus','b','Right','Right','Return','*b3','Right','plus','*b4','U','*b5','s','y','*b6','n','*b7','Escape','Escape','f','*f','Escape','r','*r','Escape','o','Down','Return','*o','SAVE'],
 'plan1':[HOME,'m','*m','Left','Left','Return','*m2','a','Left','Return','d','Right','Right','Return','*d','c','*c','Escape','ctrl+t','*ct','Escape','ctrl+b','*cb','Escape','ctrl+n','T','e','s','t','Escape','*n','y','*n2','alt+c','1','2','asterisk','3','Return','*calc','Escape','o','*o','SAVE'],
 'editor':['F3','e','*a','Return','*b','H','e','l','l','o','*c','F3','*d','y','*e','Down','*f','e','*g','Escape','*h','Escape','ctrl+F11','*i','Down','*j','Escape','F4','Return','wait:1','*k','Escape','SAVE'],
 # combat with a fixed random seed (original built with RandSeed:=4711, see tests/fixed_seed.sh)
 'fight1':[HOME,'1','*s','F5','space','*a','Right','space','*b','Tab','*c','s','wait:6','*d','a','9','s','wait:16','*e','Return','wait:1','*f','r','*g','v','wait:16','Return','wait:1','*h','Escape'],
 'fight2':[HOME,'F5','Right','space','*a','Escape','1','F5','space','*b','s','wait:6','*c','S','wait:6','*d','a','9','s','wait:16','*e','Return','wait:1','*f','Down','Down','Return','*g','Escape','Down','plus','*h','w','wait:8','*i','Escape'],
 'fight3':['F3','Down','Down','*a','Return','wait:14','*b','Return','wait:1','*c','v','wait:14','*d','Return','wait:1','*e','Escape'],
 # planets.nu game (GAME=dir VPAPLAYER=n TAG=-nu): objects are chosen by key
 'nu1':['*a','Tab','*z','p','*p','Right','*p2','b','*b','c','*yard','Down','*y2','Next','*y3','Escape','Escape','Escape','s','*s'],
 'nu2':[(200,200),'*n1',(300,250),'*n2','m','*n3','Escape','w','*n4','Escape','F10','*sc','n','*scn','Escape','Escape','alt+d','*altd','Escape','k','*k','ctrl+l','*cl','Escape','F3','*f3','Escape','alt+b','*ab','Escape'],
 'sav1':['F2','*a','SAVE'], 'sav2':[HOME,'x','*x1','5','Return','*x2','Escape','SAVE'], 'sav3':[HOME,'x','5','Return','wait:1','*x2','Escape','F2','wait:2','*x3','SAVE'],
 # scenes that change orders; afterwards all files of the game are compared
 'edit':[HOME,'f','Q','x','1','*e0','Escape','Escape',HOME,'x','*x1','5','Return','*x2','m','*x3','Escape','a','Return','*x4','Escape','b','o','*x5','Return','*x6','Escape',(431,222),'f','A','B','c','*x7','m','*x8','Down','Return','*x9','w','5','*x10','Escape','F2','*x11','SAVE'],
 'way':[(431,222),'Return','*w0',(300,300),'*w1','Return','*w2','w','8','*w3','Escape','SAVE'],
 'cargo':[(431,222),'t','*c0','Return','*c1','plus','plus','*c2','Return','*c3','Escape','Escape','SAVE'],
 'build':[HOME,'b','c','*b0','Down','Down','Return','*b1','Right','Return','*b2','Right','Return','*b3','Right','Return','*b4','F2','*b5','Escape','Escape','SAVE'],
 'combat':['F5','*k0','Tab','*k1','s','*k2','Return','*k3','Return','wait:3','*k4','Escape','*k5','Escape'],
 'msgs':['F3','Tab','*n0','w','*n1','e','*n2','Escape','n','*n3','s','*n4','Escape','Escape','alt+d','n','*n5','Escape','Escape'],
 'plan':[HOME,'F6','*q0','Down','*q1','plus','*q2','Return','*q3','Escape','Escape','plus','y','wait:2','*q4','Escape'],
 'planet2':['p','*p1','Right','*p2','f','*pf','Escape','Tab','Tab','Tab','p','*p3','t','*pt','Escape','n','*pn','Escape','k','*pk','Escape'],
 'shiplist':[(431,222),'*s1','Right','*s2','Right','*s3','m','*sm','Escape','w','*sw','Escape','f','*sf','Escape','c','*sc','Escape','plus','*splus'],
 'turns':['minus','*m1','minus','*m2','plus','*t1','n','*t2','Escape'],
 'vcr':['F3','v','*v1','Return','wait:2','*v2','Escape','*v3','Escape'],
 'ctrl':['ctrl+F10','*cf10','Escape','shift+F11','*sf11','Escape','ctrl+F1','*cf1','Escape','ctrl+h','*ch','Escape','ctrl+l','*cl','Escape'],
 'markers':['Insert','*ins','Return','*insr','Escape','Escape','l','*leg','Escape','numbersign','*qa','Escape'],
 'clock':['C','wait:1','*c1','Down','wait:1','*c2','wait:45','*c3'],
 'calc':['alt+c','1','slash','0','Return','*a','Delete','5','s','*b','Delete','minus','4','s','*c','Delete']+['9']*7+['asterisk']+['9']*7+['Return','*d','Delete','9','Left','2','asterisk','minus','3','Return','*e','plus','1','equal','*f','Escape','Tab','Tab','wait:1','*names','N','wait:1','*names2','P','wait:1','*names3','P','Tab','wait:1','*names4','Escape','d','n','Escape','b','c','*yard','Return','Escape'],
 'mgr1':['alt+r','wait:1','*1','Down','Down','Right','Right','*2','g','*3','k','*4','2','*5','Down','Right','*6','3','*7','4','Down','Down','Right','Down','Right','*8','5','r','*9','1','wait:1','*a','Return','wait:1','*b','R','wait:1','*c','p','*d','Escape','SAVE'],
 'mgr2':['alt+r','a','wait:1','*1','space','Down','space','*2','3']+['Down','Right']*12+['*20','2']+['Down','Right']*14+['*21','i','*22','4']+['Down','Right']*8+['*3','5','Down','Right','*4','d','*5','1','*6','F1','*7','Escape','Next','*8','Return','wait:1','*81','m','wait:1','*82','Escape',HOME,'wait:1','*9','k','*a','SAVE'],
 'mgr3':['alt+q','wait:1','*1','y','*2','Escape','q','wait:1','*3','ctrl+q','*4','Escape',HOME,'K','*5','k','*6'],
 'esc':[HOME,'1','alt+e','wait:1','*0','Escape','alt+shift+e','wait:2','*1','Right','*2','Return','*3','alt+shift+e','*4','Escape','*5','2','alt+shift+e','wait:2','*6','Escape'],
 'esc2':sum([['F8']+list(str(n))+['Return','wait:1','alt+shift+e','wait:1','*%d'%n,'Right','*%dr'%n,'Return','wait:1','*%ds'%n,'alt+shift+e','wait:1','*%dz'%n,'Escape','Escape'] for n in range(1,13)],[]),
 'slots':['alt+d','wait:1','*0','Next','*01','Escape','F10','*02','Escape']+sum([['F8']+list(str(n))+['Return','wait:1','*s%d'%n,'Escape'] for n in (1,2,3,4,5,6,7,8,9,10,11,12,13,14)],[])+sum([['F7']+list(str(n))+['Return','wait:1','*p%d'%n,'plus','wait:1','*p%dn'%n,'Escape'] for n in (2,3,5,7,9,11)],[])+['F3','wait:1','*m'],
 'ship5':['F8','5','Return','wait:1','*a','Escape','F8','5','Return','wait:1','*b','Escape'],
 'names':[HOME,'wait:1','*n0','Tab','wait:1','*n1','Tab','wait:1','*n2','Tab','wait:1','*n3','N','wait:1','*n4','P','wait:1','*n5','Escape'],
 'main':['*start','F1','*help','Next','*help2','Escape','*after'],
 'zoom':['Tab','*z1','Tab','*z2','Tab','*z3','Tab','*z4','Tab','*z5'],
 'flags':['s','*s','m','*m','e','*e','i','*i','u','*u','p','*p','a','*a','g','*g','n','*n','y','*y','f','*f','x','*x','l','*l'],
 'planet':[HOME,'*planet','b','*base','Escape','*back','d','*d','Escape'],
 'ship':['F2','*f2','Escape'],
 'screens':['F3','*msg','Next','*msg2','Escape','F4','*rep','Escape','F5','*sim','Escape','F6','*f6','Escape','F7','*f7','Escape','F8','*f8','Escape','F9','*f9','Escape','F10','*score','Next','*score2','Next','*score3','Escape'],
 'alt':['alt+d','*altd','Escape','alt+c','*altc','Escape','alt+b','*altb','Escape','alt+i','*alti','Escape','alt+m','*altm','Escape','alt+F1','*altF1','Escape'],
 'yard':[HOME,'c','*yard','Down','*yd','Right','*yr','Return','*yret','Escape','*ye'],
}
S_BEAM=[HOME,'wait:1','*a','1','c','wait:1','*b','plus','plus','plus','*c','Down','plus','*d','Down','Right','*e','plus','Down','*f','minus','shift+Left','*g','Down','plus','Down','shift+Right','*h','Return','wait:1','*i','Escape','Escape','alt+d','wait:1','*j','Escape']
S_MASS=[HOME,'wait:1','*0']+sum([[k,'c','1','2','3','Return','*'+k,'n','5','Return','*'+k+'b'] for k in '45678'],[])+['Escape','plus','y','wait:3','*s','6','c','9','0','0','Return','*t','F5','wait:1','*u','Escape']
S_TOW=[HOME,'plus','y','wait:3','*a','plus','wait:3','*b','plus','wait:3','*c','minus','wait:1','Tab','wait:1','*d','s','*e','w','wait:1','*f','Escape','Escape','equal','wait:1','*g','alt+s','wait:1','*h','Escape']
def mkdb(w):   # the original does not write a database without a console: let the port do it, both start from that
    d=w+'/p0'; os.makedirs(d); shutil.move(w+'/game',d+'/spiel'); subprocess.run(['bash',G+'/tests/vpa_port.sh',d,'1'],env=dict(os.environ,KEEP='1',VPAARGS='/B'),capture_output=True); return d+'/spiel'
def run(name,host,frm=None,tag=''):
    w=f'{B}/{name}-{host}{tag}'; shutil.rmtree(w,ignore_errors=True); os.makedirs(w+'/o'); os.makedirs(w+'/p'); o=[];p=[]; shots=[]
    tow=re.fullmatch(r'(?:tow|beam|mass)(\d+)',name)   # tow1 ...: simulated turns of a game with tows (make_testgame.py --tow, tow_nu.py)
    if tow and frm: subprocess.run([sys.executable,G+'/tests/gamedata/tow_nu.py',frm,w+'/game',os.environ.get('VPAPLAYER','6'),tow[1]],check=True); frm=mkdb(w)
    for a in ({'t':S_TOW,'b':S_BEAM,'m':S_MASS}[name[0]] if tow else S.get(name) or R[name]):
        if isinstance(a,tuple): o.append(f'click:{a[0]+4},{a[1]+30}'); p.append(f'click:{a[0]},{a[1]}')
        elif a[:5]=='wait:': o.append(a); p.append(f'wait:{int(float(a[5:])*1000)}')
        elif a[0]=='*' and len(a)>1: shots.append(a[1:]); o+=['wait:1',f'shot:{w}/{a[1:]}.o.png']; p.append(f'shot:{w}/{a[1:]}.p.ppm')
        elif a=='SAVE': o+=['alt+x','wait:2','y','wait:1']; p+=[f'key:{0x2D00}','wait:1000','key:121','wait:1000']
        elif len(a)==1 and a.isupper(): o.append('shift+'+a.lower()); p.append(f'key:{ord(a)}')
        elif a in('shift+Left','shift+Right'): o.append(a); p+=['mods:2','key:19200' if a[6]=='L' else 'key:19712','mods:0']
        else: o.append(a); p.append(('ckey' if a[:5]=='ctrl+' and len(a)==6 else 'key')+f':{code(a)}')
    env=dict(os.environ,GENARGS=f'--host {host}'+(f' --tow {tow[1]}' if tow else ''),LIKEWINE='1',GODPLANET_SEED='4711',EXE='/opt/godplanets/build/fixs/out/vpa64.exe',**({'FROM':frm} if frm else {}))
    P=subprocess.Popen(['bash',G+'/tests/gamedata/run_original.sh',w+'/o',w+'/end.png']+o,env=env,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
    r=subprocess.run(['bash',G+'/tests/vpa_port.sh',w+'/p','1']+p,env=env,capture_output=True); P.wait(); open(w+'/port.txt','wb').write(r.stdout)
    ok=0
    for s in shots:
        if not os.path.exists(f'{w}/{s}.p.ppm'): print(f'  {name}/{s}: MISSING'); continue
        d=subprocess.run(['compare','-metric','AE',f'{w}/{s}.o.png',f'{w}/{s}.p.ppm',f'{w}/{s}.d.png'],capture_output=True,text=True).stderr
        n=int(float(d.split()[0])) if d.split() else -1; ok+=n==0
        if n:
            from PIL import Image,ImageChops
            b=ImageChops.difference(Image.open(f'{w}/{s}.o.png').convert('RGB'),Image.open(f'{w}/{s}.p.ppm').convert('RGB')).getbbox()
            k='clock' if b[0]>=599 and b[1]>=39 and b[3]<=48 else 'text cursor' if b[2]-b[0]==8 and b[3]-b[1]<=2 else 'blinking arrow' if b[2]-b[0]<=8 and b[3]-b[1]<=8 else ''
            print(f'  {name}/{s}: {n} dots differ {k or b}')
    c=re.search(r'\n(E\w+: [^\r\n]*|Runtime error[^\r\n]*)[\s\S]*?\$\w+ +(\w+),  line (\d+) of (\S+)',open(w+'/o/wine.out',encoding='latin1').read())
    if c: print('   ORIGINAL CRASHED:',*c.groups())
    f=[]; x,y=w+'/o/spiel',w+'/p/spiel'
    for q in sorted(set(os.listdir(x))|set(os.listdir(y))):
        a,b=[open(z+'/'+q,'rb').read() if os.path.exists(z+'/'+q) else None for z in(x,y)]
        if a!=b: f.append(q+(' only '+('port' if a is None else 'original') if None in(a,b) else f'({sum(1 for i,j in zip(a,b) if i!=j)+abs(len(a)-len(b))} bytes)'))
    dfn=[z+'/VPA64MGR.DEF' for z in(w+'/o',w+'/p')]
    if any(map(os.path.exists,dfn)): print('   VPA64MGR.DEF:','identical' if all(map(os.path.exists,dfn)) and open(dfn[0],'rb').read()==open(dfn[1],'rb').read() else 'DIFFERENT')
    print('   files differ:',', '.join(f) or 'none')
    print(f'{"PASS" if ok==len(shots) else "DIFF"} {name}-{host}: {ok}/{len(shots)} pictures identical; exit {r.stdout[-60:].decode("latin1").strip().splitlines()[-1:]}'); return ok,len(shots)
R={}   # random scenes rnd1 ... rnd199, only run when named
class Rs(dict):
    def __missing__(s,k):
        m=re.fullmatch(r'each(\d+)r(\d)',k)
        if not m: raise KeyError(k)
        return each(int(m[1]),int(m[2]))
R=Rs()
def rand(i):
    # random but repeatable key strokes, same in both programs; a picture after every sixth
    import random; r=random.Random(i); low='abcdefghijklmnopqrstuvwxyz'
    obj=[HOME,(431,222),(380,240),(355,290),(428,290),(330,230),'b','p','1','2']
    pool=[*low]*3+[*low.upper()]+['Up','Down','Left','Right','Return','Return','plus','minus','space','Tab']*3+['Home','End','Next','Prior','Insert','Delete','question','slash','asterisk','period','comma','equal','numbersign']+[f'F{k}' for k in range(1,11)]+[f'shift+F{k}' for k in range(1,11)]+[f'ctrl+F{k}' for k in range(1,11)]+[f'alt+F{k}' for k in range(1,11) if k!=4]+['alt+'+c for c in low if c not in 'x']+['ctrl+'+c for c in low if c not in 'cmijhz']
    o=[r.choice(obj)]
    for n in range(48):
        x=r.random(); o.append('Escape' if x<.13 else r.choice(obj) if x<.2 else r.choice(pool))
        if n%6==5: o+=['wait:1',f'*r{n//6}']
    return o
for _i in range(1,200): R[f'rnd{_i}']=rand(_i)
def each(n,k):   # rnd scene n up to picture k, but with a picture after every key ('each43r3')
    r=R[f'rnd{n}']; return [y for i,a in enumerate(x for x in r[:r.index('*r%d'%k)] if x!='wait:1' and str(x)[:2]!='*r') for y in (a,f'*k{i}')]
if __name__=='__main__':
    a=[x for x in sys.argv[1:] if x[0]!='-' and x not in('phost','thost')]
    if a and a[0]=='exchange':   # a turn played by one program is opened, changed and saved by both
        t=[]
        for src in ('o','p'):
            f=f'/tmp/exch-{src}'; shutil.rmtree(f,ignore_errors=True); shutil.copytree(f'{B}/edit-thost/{src}/spiel',f)
            for n in ('sav2','way','planet2'): t.append(run(n,'thost',f,'-from-'+{'o':'original','p':'port'}[src]))
        print('TOTAL',sum(x for x,_ in t),'/',sum(y for _,y in t)); sys.exit()
    h='phost' if 'phost' in sys.argv else 'thost'; t=[run(n,h,os.environ.get('GAME'),os.environ.get('TAG','')) for n in (a or S)]
    print('TOTAL',sum(x for x,_ in t),'/',sum(y for _,y in t))
