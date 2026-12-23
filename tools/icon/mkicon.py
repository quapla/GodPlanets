#!/usr/bin/env python3
"""GodPlanet-Suite icon, own drawing: planet with a golden ring. mkicon.py OUTDIR -> godplanet.svg, icon.png, godplanet.ico
Small sizes (up to 32) use a simplified drawing with a thicker ring and without details."""
import sys,subprocess,io,struct
from PIL import Image
def svg(small):
    rw=30 if small else 20; r=88 if small else 80; rx,ry=(116,36) if small else (112,33)
    ring=lambda half:f'<path d="M {128-rx} 128 A {rx} {ry} 0 0 {half} {128+rx} 128" fill="none" stroke="url(#g)" stroke-width="{rw}" stroke-linecap="butt"/>'
    ring2='' if small else f'<path d="M {128-rx+17} 128 A {rx-17} {ry-9} 0 0 0 {128+rx-17} 128" fill="none" stroke="#fff3c4" stroke-opacity=".75" stroke-width="3"/>'
    bands='' if small else '''<g clip-path="url(#p)" fill="none" stroke-linecap="round"><g transform="rotate(-20 128 128)">
<path d="M40 82 Q100 66 150 82 T230 78" stroke="#b9fff0" stroke-opacity=".38" stroke-width="9"/>
<path d="M40 104 Q90 116 140 102 T230 106" stroke="#0a5f86" stroke-opacity=".45" stroke-width="10"/>
<path d="M40 160 Q96 172 150 160 T230 166" stroke="#b9fff0" stroke-opacity=".22" stroke-width="10"/>
<path d="M60 184 Q120 194 200 182" stroke="#06395f" stroke-opacity=".5" stroke-width="9"/></g></g>'''
    stars='' if small else '''<g fill="#fff"><circle cx="44" cy="62" r="3"/><circle cx="66" cy="216" r="2.6" opacity=".8"/><circle cx="220" cy="190" r="3" opacity=".9"/><circle cx="96" cy="26" r="2.2" opacity=".7"/><circle cx="26" cy="120" r="2" opacity=".6"/></g>'''
    k=1.25 if small else 1
    star=f'<g transform="translate(204 50) scale({k})"><path d="M0 -26 Q3 -3 26 0 Q3 3 0 26 Q-3 3 -26 0 Q-3 -3 0 -26Z" fill="#fff6d2"/></g>'
    return f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 256 256" width="256" height="256">
<defs><linearGradient id="b" x1="0" y1="0" x2=".6" y2="1"><stop offset="0" stop-color="#27346f"/><stop offset="1" stop-color="#090d20"/></linearGradient>
<radialGradient id="s" cx=".34" cy=".28" r=".85"><stop offset="0" stop-color="#b6fff0"/><stop offset=".3" stop-color="#35d0c8"/><stop offset=".62" stop-color="#1478b4"/><stop offset="1" stop-color="#0b1d4d"/></radialGradient>
<linearGradient id="g" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#d98a1c"/><stop offset=".35" stop-color="#ffd45e"/><stop offset=".6" stop-color="#fff0ae"/><stop offset="1" stop-color="#e79a22"/></linearGradient>
<radialGradient id="h"><stop offset=".62" stop-color="#48e0e0" stop-opacity=".5"/><stop offset="1" stop-color="#48e0e0" stop-opacity="0"/></radialGradient>
<clipPath id="p"><circle cx="128" cy="128" r="{r}"/></clipPath></defs>
<rect x="4" y="4" width="248" height="248" rx="54" fill="url(#b)"/>
<rect x="6" y="6" width="244" height="244" rx="52" fill="none" stroke="#7f92e8" stroke-opacity=".45" stroke-width="3"/>
{stars}<circle cx="128" cy="128" r="118" fill="url(#h)"/>
<g transform="rotate(-20 128 128)"><ellipse cx="128" cy="128" rx="{rx}" ry="{ry}" fill="none" stroke="url(#g)" stroke-width="{rw}"/></g>
<circle cx="128" cy="128" r="{r}" fill="url(#s)"/>{bands}
<g transform="rotate(-20 128 128)"><g clip-path="url(#p)"><path d="M {128-rx} 137 A {rx} {ry} 0 0 0 {128+rx} 137" fill="none" stroke="#041430" stroke-opacity=".45" stroke-width="{rw}"/></g>{ring(0)}{ring2}</g>
{star}</svg>'''
def png(s,n): return Image.open(io.BytesIO(subprocess.run(['rsvg-convert','-w',str(n),'-h',str(n)],input=s.encode(),capture_output=True,check=True).stdout)).convert('RGBA')
o=sys.argv[1]; big,sm=svg(0),svg(1); open(o+'/godplanet.svg','w').write(big); png(big,256).save(o+'/icon.png')
im=[(n,png(sm if n<=32 else big,n)) for n in (16,20,24,32,40,48,64,128,256)]; d=[]
for n,i in im: b=io.BytesIO(); i.save(b,'PNG'); d.append((n,b.getvalue()))
f=struct.pack('<HHH',0,1,len(d)); p=6+16*len(d)
for n,b in d: f+=struct.pack('<BBBBHHII',n%256,n%256,0,0,1,32,len(b),p); p+=len(b)
open(o+'/godplanet.ico','wb').write(f+b''.join(b for _,b in d))
if len(sys.argv)>2:
    s=Image.new('RGB',(900,560),'#20242e'); s.paste('#e8eaf0',(0,300,900,560)); x=20
    v=png(big,256); s.paste(v,(20,20),v); x=300
    for n,i in reversed(im[:-1]):
        s.paste(i,(x,150-n//2),i); s.paste(i,(x,430-n//2),i); x+=n+18
    for k,n in enumerate((16,24,32)):
        z=dict(im)[n].resize((128,128),0); s.paste(z,(20+k*90 if 0 else 20+k*0,420),z) if k==0 else None
    s.save(sys.argv[2])
