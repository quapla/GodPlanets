#!/usr/bin/env python3
"""vpa64/PICTURES.GP: ships and planets from the pictures of Kecupo's Planets VCR Sim, the explosion is drawn here.
  python3 tools/pics.py FOLDER      FOLDER = clone of https://github.com/Kecupo/planets-vcr-sim
Format: see compatibility/gp_pics.cpp. Ships: number = hull of planets.nu; planets and explosion: minus the old picture number."""
import colorsys,glob,os,struct,sys
import numpy as np
from PIL import Image,ImageDraw,ImageFilter
A=sys.argv[1]+'/Assets/'; G=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BOW_RIGHT={43,44,45,74,91,117,118,121,123}      # all others look to the left
O={}
def add(n,im,flags=0,crop=True):
    if crop: im=im.crop(im.getchannel('A').point(lambda v:255 if v>16 else 0).getbbox())
    a=np.array(im); g=np.abs(a[...,:3].astype(int)-a[...,:1]).max(axis=2)[a[...,3]>40].mean()<8
    O[n]=(im.width,im.height,2 if g else 4,flags,(a[...,[0,3]] if g else a).tobytes())
def ship(f): return Image.open(A+'Ships/'+f+'.png').convert('RGBA')
for f in glob.glob(A+'Ships/*.png'):
    n=os.path.basename(f)[:-4]
    if '-' in n: continue
    im=ship(n)
    if n=='106':        # stands on white: the white outside becomes transparent
        g=im.convert('L').point(lambda v:255 if v>=246 else 0); m=g.copy()
        for c in((0,0),(399,0),(0,399),(399,399)): ImageDraw.floodfill(m,c,128)
        im.putalpha(m.point(lambda v:0 if v==128 else 255).filter(ImageFilter.GaussianBlur(.7)))
    add(int(n),im,int(int(n) in BOW_RIGHT))
for f in glob.glob(G+'/tools/ships/*.png'): add(int(os.path.basename(f)[:-4]),Image.open(f).convert('RGBA'))      # own ones: 123 = Aggregator Class Interdictor, see interdictor.c
for a,b in((1065,'65-5'),(2065,'65-5'),(1071,'71-5'),(2071,'71-5')): add(a,ship(b))       # squadrons
# planets: the one planet in the colours of 14 climates, cold to hot (the order in which c2nu gives the numbers)
p=np.array(Image.open(A+'Planets/planet.png').convert('RGBA').crop((44,43,363,363))).astype(float); r,g,b,al=[p[...,i] for i in range(4)]
lum=(r*.3+g*.59+b*.11)/255; green=np.clip((g-b)/60+.5,0,1)[...,None]; lum=np.clip(lum*1.25,0,1)[...,None]
C=[((200,225,255),(255,255,255)),((150,195,240),(240,250,255)),((120,170,230),(215,235,240)),((90,150,225),(190,215,190)),((70,135,220),(130,190,110)),((60,130,215),(100,180,80)),((65,135,205),(120,185,75)),
   ((80,140,190),(150,185,80)),((95,140,170),(185,185,95)),((150,150,130),(205,185,110)),((195,160,110),(225,195,130)),((215,150,90),(235,190,120)),((220,115,65),(245,175,95)),((215,75,45),(255,160,70))]
S=[300,290,250,265,275,250,300,235,225,290,265,280,330,240]
for (sea,land),s,n in zip(C,S,(1,2,3,4,24,25,26,27,28,39,40,41,42,43)):
    c=(np.array(sea)*(1-green)+np.array(land)*green)*(.12+1.35*lum); im=Image.fromarray(np.dstack([np.clip(c,0,255),al]).astype(np.uint8),'RGBA').resize((s,s),Image.LANCZOS); add(-n,im,0,False)
add(-200,Image.open(A+'Starbases/starbase_1.png').convert('RGBA'))
# explosion
R=np.random.default_rng(5); N=400; y,x=np.mgrid[0:N,0:N]; dx,dy=(x-199.5)/200,(y-199.5)/200; rad=np.hypot(dx,dy); noise=np.zeros((N,N))
for k,w in((4,.5),(9,.3),(20,.2),(45,.12)): noise+=w*np.array(Image.fromarray(R.random((k,k)).astype(np.float32),'F').resize((N,N),Image.BICUBIC))
an=np.arctan2(dy,dx); ray=np.zeros((N,N))
for _ in range(46): q=R.uniform(-np.pi,np.pi); d=np.abs((an-q+np.pi)%(2*np.pi)-np.pi); ray=np.maximum(ray,np.exp(-(d*rad*90)**2)*np.clip(R.uniform(.6,1)-rad,0,1)*2)
h=np.clip(1.25-rad*1.35+(noise-.56)*1.5,0,1.3); h=np.maximum(h*np.clip((.93-rad)*4,0,1),ray*.8); t=np.clip(h,0,1)
rgb=np.dstack([np.clip(t*3,0,1),np.clip(t*2.1-.25,0,1),np.clip(t*2.6-1.45,0,1),np.clip(t*3.2-.15,0,1)])
add(-51,Image.fromarray((rgb*255).astype(np.uint8),'RGBA'))
o=12+16*len(O); H=b''; D=b''
for n in sorted(O): w,h,c,f,d=O[n]; H+=struct.pack('<iHHBBHi',n,w,h,c,f,0,o+len(D)); D+=d
open(G+'/vpa64/PICTURES.GP','wb').write(b'GPPIC1\0\0'+struct.pack('<i',len(O))+H+D); print(len(O),'pictures',12+len(H)+len(D),'bytes')
