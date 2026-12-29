#!/usr/bin/env python3
"""VPA without a window (build/vpa_script): play invented games by key names, take pictures, start test.
  play.py GAME action...    GAME = thost, phost, nugame2, nugame_sl, nugame_gp or a folder with files of a game (then PLAYER=n)
     (SCALE=1..4: size of the picture for @@FILE.png)
     action = key name (F3, Escape, alt+d, x), X,Y (click), wait:SECONDS, @FILE.png (picture), @@FILE.png (large picture as on the screen)
  play.py --starttest       load, give orders, save, load again: the orders must be in the turn files"""
import os,struct,subprocess,sys,tarfile,tempfile
G=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); D=G+'/tests/gamedata/'
NU={'nugame2':6,'nugame_sl':3,'nugame_gp':6}
F={**{f'F{i}':0x3B00+(i-1)*256 for i in range(1,11)},'F12':0x8600,'Return':13,'Escape':27,'space':32,'Tab':9,'BackSpace':8,'Up':0x4800,'Down':0x5000,'Left':0x4B00,'Right':0x4D00,'Home':0x4700,'End':0x4F00,'Prior':0x4900,'Next':0x5100,'Insert':0x5200,'Delete':0x5300,
   'plus':43,'minus':45,'ctrl+Return':10,'ctrl+Down':0x9100,'shift+Tab':0x0F00,'alt+shift+e':0xF000}
ROW={**{c:0x1000+i*256 for i,c in enumerate('qwertyuiop')},**{c:0x1E00+i*256 for i,c in enumerate('asdfghjkl')},**{c:0x2C00+i*256 for i,c in enumerate('zxcvbnm')}}
def code(k):
    if k in F: return F[k]
    m,_,q=k.rpartition('+')
    fn=int(q[1:]) if len(q)>1 and q[0]=='F' else 0
    if m=='alt': return 0x6800+(fn-1)*256 if fn else ROW[q] if q in ROW else 0x7800+(int(q)-1)*256
    if m=='ctrl': return (0x5E00+(fn-1)*256 if fn<11 else 0x8900) if fn else ord(q)-96
    if m=='shift': return (0x5400+(fn-1)*256 if fn<11 else 0x8700) if fn else F.get(q) or ord(q.upper())
    return ord(k)
def acts(L):
    o=[]
    for a in L:
        if a[:2]=='@@': o.append('hshot:'+os.path.abspath(a[2:])+'.ppm')
        elif a[0]=='@': o.append('shot:'+os.path.abspath(a[1:])+'.ppm')
        elif a.startswith('mov:'): o.append(a)       # the mouse without a click: mov:X,Y
        elif a.startswith('mods:'): o.append(a)      # 3 = Shift held, 0 = nothing
        elif a.startswith('wait:'): o.append('wait:%d'%(float(a[5:])*1000))
        elif ',' in a and len(a)>1: o.append('click:'+a)
        else: o.append(('ckey' if a[:5]=='ctrl+' and len(a)==6 else 'key')+f':{code(a)}')
    return o
class Game:
    def __init__(s,name):
        s.dir=tempfile.mkdtemp(prefix='gpplay.'); s.env=dict(os.environ); s.player=1; s.env.setdefault('QUIET','6')
        if name in('thost','phost'): s.env['GENARGS']='--host '+name
        else:
            f=name
            if name in NU:
                s.player=NU[name]; tarfile.open(D+name+'.tar.gz').extractall(s.dir+'/src',filter='data'); f=s.dir+'/src'
                while not any(x.lower().startswith('ship') for x in os.listdir(f)): f+='/'+next(x for x in os.listdir(f) if os.path.isdir(f+'/'+x))
            else: s.player=int(os.environ.get('PLAYER','1'))
            s.env['FROM']=f
        s.env['VPAPLAYER']=str(s.player); s.g=s.dir+'/spiel'
    def play(s,L):
        r=subprocess.run(['bash',G+'/tests/vpa_port.sh',s.dir,os.environ.get('SCALE','1')]+acts(L),env=s.env,capture_output=True)
        s.env['KEEP']='1'; s.env.pop('FROM',None)      # from now on the same folder
        for a in L:
            f=a.lstrip('@')
            if a[0]=='@' and os.path.exists(f+'.ppm'): subprocess.run(['convert',f+'.ppm',f],check=True); os.remove(f+'.ppm')
        return r.returncode,r.stdout.decode('latin1')
    def file(s,n):
        n=(n+f'{s.player}.dat').lower(); f=[x for x in os.listdir(s.g) if x.lower()==n]; return open(s.g+'/'+f[0],'rb').read() if f else b''
SAVE=['alt+x','wait:0.5','y','wait:0.5']
def starttest(name):
    """a new friendly code for a ship and a planet and a new speed, saved; read again and saved again"""
    s=Game(name); bad=[]
    r=s.play(SAVE)
    if r[0]: bad.append(f'first start: code {r[0]}: {r[1][-200:]}')
    sh,pl=s.file('ship'),s.file('pdata')
    if len(sh)<100 or len(pl)<50: return name,[*bad,'no ship or planet file']
    ship=struct.unpack_from('<H',sh,2)[0]; planet=next((struct.unpack_from('<H',pl,i+2)[0] for i in range(2,len(pl)-84,85) if struct.unpack_from('<H',pl,i)[0]==s.player),0)   # the first own one
    def look():
        a,b=s.file('ship'),s.file('pdata')
        A=next((a[i:i+107] for i in range(2,len(a)-106,107) if a[i:i+2]==struct.pack('<H',ship)),b''); B=next((b[i:i+85] for i in range(2,len(b)-84,85) if b[i+2:i+4]==struct.pack('<H',planet)),b'')
        return A[4:7],struct.unpack_from('<H',A,7)[0] if A else -1,B[4:7]
    old=look(); w=4 if old[1]!=4 else 5
    r=s.play(['F8',*str(ship),'Return','f','x','7','q','Return','w',str(w),'Escape','Escape','F7',*str(planet),'Return','f','z','8','k','Return','Escape',*SAVE])
    if r[0]: bad.append(f'orders: code {r[0]}: {r[1][-200:]}')
    want=(b'x7q',w,b'z8k')
    if look()!=want: bad.append(f'after saving: {look()} instead of {want} (before {old})')
    r=s.play(['F3','Escape','F10','Escape',*SAVE])
    if r[0]: bad.append(f'second load: code {r[0]}: {r[1][-200:]}')
    if look()!=want: bad.append(f'after loading and saving again: {look()} instead of {want}')
    if not any(x.lower().startswith('player') and x.lower().endswith('.trn') for x in os.listdir(s.g)) and name in('thost','phost'): bad.append('no TRN file')
    subprocess.run(['rm','-r',s.dir]) if not bad else bad.append('see '+s.dir)
    return name,bad
if __name__=='__main__':
    if '--starttest' in sys.argv:
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(3) as T: R=list(T.map(starttest,('thost','phost','nugame2')))
        for n,b in R: print('  ok    ' if not b else '  FAIL  ','start test',n,*b,sep=' ')
        sys.exit(any(b for _,b in R))
    if len(sys.argv)<2: sys.exit(__doc__)
    g=Game(sys.argv[1]); r=g.play(sys.argv[2:]); print(r[1].strip()[-300:],g.g); sys.exit(r[0])
