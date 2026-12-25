"""tools/ships/123.png from interdictor.c: gcc -O3 -march=native -ffast-math -fopenmp interdictor.c -lm -o ship; ./ship 2400 > o.rgba; python3 interdictor.py"""
import numpy as np
from PIL import Image,ImageFilter
N=2400; a=np.frombuffer(open('o.rgba','rb').read(),np.uint8).reshape(N,N,4)
def res(p,S):
    p=p.astype(np.float32); p[...,:3]*=p[...,3:]/255; q=np.dstack([np.array(Image.fromarray(p[...,k]).resize((S,S),Image.LANCZOS)) for k in range(4)]); return np.clip(q,0,255)   # premultiplied
q=res(a,1200); c=a[...,:3].astype(int); m=((c[...,2]>c[...,0]+55)&(c[...,2]>200)&(a[...,3]==255)); g=np.zeros_like(a); g[m]=a[m]; g=res(g,1200)
gl=sum(w*np.dstack([np.array(Image.fromarray(g[...,k].astype(np.uint8)).filter(ImageFilter.GaussianBlur(r))) for k in range(4)]) for r,w in((6,.55),(20,.5),(48,.35)))
al=q[...,3:]/255; out=q[...,:3]+gl[...,:3]*.75; A=np.clip(q[...,3]+gl[...,3]*.55*(1-al[...,0]),0,255); out=np.clip(out,0,255); rgb=np.clip(out*255/np.maximum(A[...,None],1),0,255)
im=Image.fromarray(np.dstack([rgb,A]).astype(np.uint8),'RGBA'); im=im.crop(im.getchannel('A').point(lambda v:255 if v>10 else 0).getbbox()); im.save('interdictor_gross.png'); k=400/im.width
p=np.array(im,dtype=np.float32); p[...,:3]*=p[...,3:]/255; s=(400,round(im.height*k)); r=np.dstack([np.array(Image.fromarray(p[...,i]).resize(s,Image.LANCZOS)) for i in range(4)]).clip(0,255); r[...,:3]=np.clip(r[...,:3]*255/np.maximum(r[...,3:],1),0,255); Image.fromarray(r.astype(np.uint8),'RGBA').save('123.png'); print(im.size,s)
