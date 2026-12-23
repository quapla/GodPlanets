#!/usr/bin/env python3
"""Small line font of VPA (BGI stroked font, place of LITT.CHR) made from Little Character.

Little Character: Copyright (c) 2025 S M Astrid Bin, SIL Open Font License 1.1 (licenses/OFL-LittleCharacter.txt).
The result is a modified version of that font and stays under the OFL 1.1.
Letters and digits: the centre lines of the outlines are found on the half grid of the font, then set on the
pixel grid of VPA (letters of 6 pixels height).  Signs, accents and the Cyrillic letters (not in Little Character)
are drawn here in the same manner.  The advance widths are those VPA's screens are laid out for.
  python3 tools/mkfont.py      writes resources/font/little_vpa.inc and .chr
"""
import sys,json,numpy as np,cv2
from fontTools.ttLib import TTFont
from fontTools.pens.recordingPen import DecomposingRecordingPen
from fontTools.pens.basePen import decomposeQuadraticSegment
import os,struct
HERE=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','resources','font')
f=TTFont(HERE+'/LittleCharacterRegular.ttf'); gs=f.getGlyphSet(); cm=f.getBestCmap()
S=0.25; OX,OY=100,400; H,W=1700,1500; UX,UY=122.,120.; X0,Y0=93.,36.
def raster(ch):
    p=DecomposingRecordingPen(gs); gs[cm[ord(ch)]].draw(p); cs=[];cur=[]
    for o,a in p.value:
        if o=='moveTo': cur=[a[0]]
        elif o=='lineTo': cur.append(a[0])
        elif o=='qCurveTo':
            for c,e in decomposeQuadraticSegment(a):
                b=cur[-1]
                for t in (.25,.5,.75,1): cur.append(((1-t)**2*b[0]+2*t*(1-t)*c[0]+t*t*e[0],(1-t)**2*b[1]+2*t*(1-t)*c[1]+t*t*e[1]))
        elif o=='closePath': cs.append(cur)
    def area(c): c=np.array(c); return np.sum(c[:,0]*np.roll(c[:,1],-1)-np.roll(c[:,0],-1)*c[:,1])
    im=np.zeros((int(H*S),int(W*S)),np.int32); sg=np.sign(area(max(cs,key=lambda c:abs(area(c)))))   # some glyphs are mirrored components
    for c in cs:
        q=np.zeros(im.shape,np.uint8); pts=np.array([[(x+OX)*S,(H-(y+OY))*S] for x,y in c]); cv2.fillPoly(q,[np.round(pts).astype(np.int32)],1)
        im+=q.astype(np.int32)*(1 if area(c)*sg>0 else -1)
    return (im>0).astype(np.uint8)
def px(i,j): return (int(round((X0+UX*i/2+OX)*S)),int(round((H-(Y0+UY*j/2+OY))*S)))
def fit(ch,dots=()):
    m=raster(ch); m=cv2.dilate(m,np.ones((3,3),np.uint8)); r=int(26*S); ker=cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(2*r+1,2*r+1))
    core=cv2.erode(m,ker)
    ys,xs=np.nonzero(core); 
    if len(xs)==0: return []
    ns=[(i,j) for i in range(-1,14) for j in range(-6,18) if 0<=px(i,j)[0]<core.shape[1] and 0<=px(i,j)[1]<core.shape[0] and core[max(0,px(i,j)[1]-3):px(i,j)[1]+4,max(0,px(i,j)[0]-3):px(i,j)[0]+4].any()]
    segs=[]
    cd=cv2.dilate(core,np.ones((5,5),np.uint8))
    for a in range(len(ns)):
        for b in range(a+1,len(ns)):
            p,q=px(*ns[a]),px(*ns[b]); L=np.hypot(p[0]-q[0],p[1]-q[1]); n=int(L)+1
            X=np.round(np.linspace(p[0],q[0],n)).astype(int); Y=np.round(np.linspace(p[1],q[1],n)).astype(int)
            if cd[Y,X].all(): segs.append((L,ns[a],ns[b]))
    left=core.copy(); out=[]; tot=core.sum()
    while segs and left.sum()>0.03*tot:
        best=None
        for L,a,b in segs:
            t=np.zeros_like(left); cv2.line(t,px(*a),px(*b),1,2*int(20*S)+1); g=int((t&left).sum()); sc=g-0.15*L
            if best is None or sc>best[0]: best=(sc,a,b,t)
        if best[0]<6: break
        out.append((best[1],best[2])); left[cv2.dilate(best[3],np.ones((3,3),np.uint8))>0]=0
        segs=[s for s in segs if (s[1],s[2])!=(best[1],best[2])]
    return out

ADV={32:3}
for g in """!2 "4 #5 $6 %5 &6 '3 (3 )3 *6 +6 ,3 -6 .2 /6 05 14 25 35 45 55 65 75 85 95 :2 ;3 <5 =6 >5 ?6 @6 A6 B6 C6 D6 E6 F6 G6 H6 I4 J6 K6 L6 M8 N6 O6 P6 Q6 R6 S6 T6 U6 V6 W6 X6 Y6 Z6 [3 \\6 ]3 ^6 _5 `3 a5 b5 c5 d5 e5 f4 g5 h5 i3 j4 k5 l4 m6 n5 o5 p5 q5 r5 s5 t4 u5 v5 w6 x5 y5 z5 {4 |2 }4 ~6""".split(): ADV[ord(g[0])]=int(g[1:])
# polylines "x,y x,y ..." separated by ";"; y=0 base line, y=6 height of capitals
P={'i':'0,4 1,4 1,0;0,0 1,0;1,6 1,6','j':'2,4 2,-1 1,-2 0,-2;2,6 2,6','k':'0,0 0,6;0,2 1,2 3,4;1,2 3,0','t':'1,6 1,1 2,0;0,4 2,4','3':'0,5 1,6 2,6 3,5 3,4 2,3 3,2 3,1 2,0 1,0 0,1;1,3 2,3','6':'3,6 2,6 0,4 0,1 1,0 2,0 3,1 3,2 2,3 0,3','8':'1,3 0,4 0,5 1,6 2,6 3,5 3,4 2,3 1,3 0,2 0,1 1,0 2,0 3,1 3,2 2,3','9':'0,1 1,0 2,0 3,1 3,5 2,6 1,6 0,5 0,4 1,3 3,3',
'!':'0,2 0,6;0,0 0,0','"':'0,5 0,6;2,5 2,6','#':'1,1 1,5;3,1 3,5;0,2 4,2;0,4 4,4','$':'4,5 3,6 1,6 0,5 0,4 1,3 3,3 4,2 4,1 3,0 1,0 0,1;2,-1 2,7','%':'0,0 3,6;0,6 0,5;3,1 3,0',
'&':'4,0 0,4 0,5 1,6 2,5 2,4 0,2 0,1 1,0 2,0 4,2',"'":'1,6 0,5','(':'1,7 0,6 0,0 1,-1',')':'0,7 1,6 1,0 0,-1','*':'2,1 2,5;0,3 4,3;0,1 4,5;0,5 4,1','+':'2,1 2,5;0,3 4,3',',':'1,0 0,-1','-':'0,3 4,3','.':'0,0 0,1',
'/':'0,0 4,6',':':'0,1 0,1;0,3 0,3',';':'1,3 1,3;1,1 0,0','<':'3,6 0,3 3,0','=':'0,2 4,2;0,4 4,4','>':'0,6 3,3 0,0','?':'0,5 1,6 3,6 4,5 2,3 2,2;2,0 2,0','@':'3,2 2,2 2,4 3,4 3,2 4,3 4,5 3,6 1,6 0,5 0,1 1,0 4,0',
'[':'1,7 0,7 0,-1 1,-1','\\':'0,6 4,0',']':'0,7 1,7 1,-1 0,-1','^':'0,4 2,6 4,4','_':'0,-1 4,-1','`':'0,7 1,6','{':'2,7 1,6 1,4 0,3 1,2 1,0 2,-1','|':'0,-1 0,7','}':'0,7 1,6 1,4 2,3 1,2 1,0 0,-1','~':'0,3 1,4 3,2 4,3',
'm':'0,0 0,4 1,4 2,3 3,4 4,3 4,0;2,3 2,0','w':'0,4 0,1 1,0 2,1 3,0 4,1 4,4;2,1 2,2','M':'0,0 0,6 3,3 6,6 6,0','W':'0,6 0,0 2,2 4,0 4,6'}
def poly(t): return [[tuple(map(int,q.split(','))) for q in l.split()] for l in t.split(';')]
def auto(ch):
    """centre lines of a letter on the pixel grid, joined to polylines"""
    w=ADV[ord(ch)]-2; sg=fit(ch); x0=min(p[0] for s in sg for p in s); xm=max(p[0] for s in sg for p in s)-x0
    q=lambda p:(int((p[0]-x0)*w/max(xm,1)+.5),(p[1]+(1 if p[1]%2 else 0))//2 if p[1]>0 else -((-p[1])//2))
    todo=[]
    for a,b in sg:
        a,b=q(a),q(b)
        if a!=b and (a,b) not in todo and (b,a) not in todo: todo.append((a,b))
    out=[]
    while todo:
        a,b=todo.pop(0); l=[a,b]; go=True
        while go:
            go=False
            for s in todo:
                for u,v in (s,s[::-1]):
                    if u==l[-1]: l.append(v); go=True
                    elif u==l[0]: l.insert(0,v); go=True
                    if go: break
                if go: todo.remove(s); break
        out.append(l)
    return out
G={c:(ADV[c],poly(P[chr(c)]) if chr(c) in P else [] if c==32 else auto(chr(c))) for c in range(32,127)}
G[127]=(6,[])
# code page 437 (the codes VPA has in its big font, too): letter + accent
AC={'"':lambda w,h:f'0,{h} 0,{h};{w},{h} {w},{h}',"'":lambda w,h:f'{w//2},{h} {w//2+1},{h+1}','`':lambda w,h:f'{w//2+1},{h} {w//2},{h+1}','^':lambda w,h:f'0,{h} {w//2},{h+1} {w//2+1},{h+1} {w},{h}' if w%2 else f'{w//2-1},{h} {w//2},{h+1} {w//2+1},{h}',
    'o':lambda w,h:f'{w//2},{h} {w//2},{h+1} {w//2+1},{h+1} {w//2+1},{h} {w//2},{h}','~':lambda w,h:f'0,{h} 1,{h+1} 2,{h} 3,{h+1}',',':lambda w,h:f'{w//2+1},0 {w//2+1},-1 {w//2},-2'}
ACC={0x80:'C,',0x81:'u"',0x82:"e'",0x83:'a^',0x84:'a"',0x85:'a`',0x86:'ao',0x87:'c,',0x88:'e^',0x89:'e"',0x8A:'e`',0x8B:'i"',0x8C:'i^',0x8D:'i`',0x8E:'A"',0x8F:'Ao',0x90:"E'",0x93:'o^',0x94:'o"',0x95:'o`',0x96:'u^',0x97:'u`',0x98:'y"',0x99:'O"',0x9A:'U"',
     0xA0:"a'",0xA1:"i'",0xA2:"o'",0xA3:"u'",0xA4:'n~',0xA5:'N~'}
CP={}
for c,(b,a) in ACC.items():
    w,l=G[ord(b)]
    if b=='i': l=poly('0,4 1,4 1,0;0,0 2,0'); w=4
    if b=='A' and a=='o': l=poly('0,0 0,3 2,5 4,3 4,0;0,2 4,2')
    CP[c]=(w,l+poly(AC[a](max(p[0] for s in l for p in s),8 if b.isupper() and not (b=='A' and a=='o') else 6)))
CP[0xE1]=(5,poly('0,-1 0,5 1,6 2,6 3,5 3,4 2,3 3,2 3,1 2,0 1,0'))
L=lambda c:G[ord(c)]
CY=dict(zip(range(0x80,0xA0),[L('A'),'4,6 0,6 0,0 3,0 4,1 4,2 3,3 0,3',L('B'),'0,0 0,6 4,6','0,-1 0,0 4,0 4,-1;1,0 1,5 2,6 3,6 3,0',L('E'),'2,0 2,6;0,6 2,3 4,6;0,0 2,3 4,0','0,5 1,6 3,6 4,5 4,4 3,3 4,2 4,1 3,0 1,0 0,1;2,3 3,3',
 '0,6 0,0 4,6 4,0','0,6 0,0 4,6 4,0;1,7 3,7',L('K'),'0,0 1,1 1,6 4,6 4,0',L('M'),L('H'),L('O'),'0,0 0,6 4,6 4,0',L('P'),L('C'),L('T'),'0,6 0,4 1,3 4,3;4,6 4,1 3,0 1,0','2,0 2,6;0,2 1,1 3,1 4,2 4,4 3,5 1,5 0,4 0,2',L('X'),
 '0,6 0,0 4,0 4,-1;3,0 3,6','0,6 0,4 1,3 4,3;4,6 4,0','0,6 0,0 4,0 4,6;2,0 2,6','0,6 0,0 5,0 5,-1;2,0 2,6;4,0 4,6','0,6 1,6 1,0 3,0 4,1 4,2 3,3 1,3','0,6 0,0 2,0 3,1 3,2 2,3 0,3;5,0 5,6','0,6 0,0 3,0 4,1 4,2 3,3 0,3','0,5 1,6 3,6 4,5 4,1 3,0 1,0 0,1;2,3 4,3','0,0 0,6;0,3 1,3;2,0 1,1 1,5 2,6 3,6 4,5 4,1 3,0 2,0','4,0 4,6 1,6 0,5 0,4 1,3 4,3;2,3 0,0']))
CY.update(zip([*range(0xA0,0xB0),*range(0xE0,0xF0)],[L('a'),'3,6 1,6 0,5 0,1 1,0 2,0 3,1 3,2 2,3 0,3','0,0 0,4 2,4 3,3 2,2 3,1 2,0 0,0;0,2 2,2','0,0 0,4 3,4','0,-1 0,0 4,0 4,-1;1,0 1,3 2,4 3,4 3,0',L('e'),'2,0 2,4;0,4 2,2 4,4;0,0 2,2 4,0','0,4 2,4 3,3 2,2 3,1 2,0 0,0;1,2 2,2',
 '0,4 0,0 3,3;3,4 3,0','0,4 0,0 3,3;3,4 3,0;1,6 2,6','0,0 0,4;3,4 1,2 3,0;0,2 1,2','0,0 1,1 1,4 3,4 3,0','0,0 0,4 2,2 4,4 4,0','0,0 0,4;3,0 3,4;0,2 3,2',L('o'),'0,0 0,4 3,4 3,0',L('p'),L('c'),'0,4 4,4;2,4 2,0',L('y'),'2,-2 2,6;1,0 0,1 0,3 1,4 3,4 4,3 4,1 3,0 1,0',L('x'),
 '0,4 0,0 4,0 4,-1;3,0 3,4','0,4 0,3 1,2 3,2;3,4 3,0','0,4 0,0 4,0 4,4;2,0 2,4','0,4 0,0 5,0 5,-1;2,0 2,4;4,0 4,4','0,4 1,4 1,0 3,0 4,1 3,2 1,2','0,4 0,0 1,0 2,1 1,2 0,2;4,0 4,4','0,4 0,0 2,0 3,1 2,2 0,2','0,4 2,4 3,3 3,1 2,0 0,0;1,2 3,2','0,0 0,4;0,2 1,2;2,0 1,1 1,3 2,4 3,4 4,3 4,1 3,0 2,0','3,0 3,4 1,4 0,3 1,2 3,2;1,2 0,0']))
def wd(v):
    if isinstance(v,tuple): return v
    l=poly(v); return (max(p[0] for s in l for p in s)+2,l)
CY={c:wd(v) for c,v in CY.items()}
def chrfile(g,what):
    """BGI stroked font: 128 bytes header, font header, offsets, widths, strokes"""
    n=0xF0-32; off=b''; w=b''; st=b''
    for c in range(32,0xF0):
        a,ls=g.get(c,(7,[])); off+=struct.pack('<H',len(st)); w+=bytes([a])
        o=lambda k,x,y:bytes([(x&127)|(128 if k>1 else 0),(y&127)|(128 if k&1 else 0)])
        for l in ls:
            st+=o(2,*l[0])
            for p in l[1:]: st+=o(3,*p)
        st+=o(2,a,0)+b'\0\0'
    so=16+3*n; body=struct.pack('<cHBBHBbbb5x',b'+',n,0,32,so,0,6,0,-2)+off+w+st
    t=b'PK\x08\x08BGI Stroked Font V1.1 - '+what+b'\r\nLittle Character (c) 2025 S M Astrid Bin, SIL OFL 1.1\r\n'
    t+=b'\0'+b'\x1a'+struct.pack('<H4sHBBBB',128,b'LITT',len(body),1,0,1,0)
    assert len(t)<=128; return t.ljust(128,b'\0')+body
A=chrfile({**G,**CY,**CP},b'VPA, CP437'); B=chrfile({**G,**CY},b'VPA, CP866')
open(HERE+'/little_vpa.chr','wb').write(A); open(HERE+'/little_vpa_rus.chr','wb').write(B)
with open(HERE+'/little_vpa.inc','w') as o:
    o.write("{ Made by tools/mkfont.py from the font Little Character, Copyright (c) 2025 S M Astrid Bin,\n  SIL Open Font License 1.1.  This table stays under that licence. }\n")
    for n,b in (('LittVpaFont',A),('LittVpaFontRus',B)):
        o.write(f"const {n} : array [0..{len(b)-1}] of byte = (\n"+',\n'.join(','.join(map(str,b[i:i+24])) for i in range(0,len(b),24))+');\n')
print(len(A),len(B))
