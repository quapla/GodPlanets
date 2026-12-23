#!/usr/bin/env python3
"""Uebersetzt eine VHLP-Quelle (*.hhh) in *.HLP, wie orig/src/vpa64/src/vhlp/vhlpmake.pas.
Geprueft: vpa.hhh und vpa_rus.hhh von GitHub ergeben byteweise VPA64.HLP und VPA64_RUS.HLP.
Aufruf: vhlpmake.py QUELLE.hhh ZIEL.HLP"""
import sys,struct,re
b=open(sys.argv[1],'rb').read().replace(b'\r\n',b'\n').split(b'\n')
if b[-1]==b'': b.pop()
W=480; out=bytearray(); pages=[]; vhy=0
def val(s):
    m=re.match(rb'\$([0-9A-Fa-f]+)$|(-?\d+)$',s); 
    return int(m[1],16) if m and m[1] else int(m[2]) if m else 0
np=sum(1 for l in b[1:] if l.strip().upper().split(b' ')[0].split(b'\t')[0]==b'PAGE')
off=5+np*8+2
for l in b[1:]:
    s=l.strip(b' \t\r')
    if not s or s[:1]==b';': continue
    def item():
        global s
        m=re.match(rb'([^ ,\t]*)[ ,\t]*',s); r=m[1]; s=s[m.end():]; return r.upper()
    k=item()
    if k==b'PAGE': pages.append([val(item()),off+len(out)]); vhy=0; continue
    if k==b'WIDTH': W=val(item()); continue
    if k==b'KEY': out+=b'$$'+struct.pack('<HH',val(item())&65535,val(item())&65535); continue
    c=val(item()); x=item(); x=-1 if x==b'*' else val(x); y=item()
    vhy=vhy+val(y[1:]) if y[:1]==b'+' else val(y)
    s=s.strip()
    t=k[:1]
    if x==-1 and t==b'T': x=int((W-len(s)*8)/2)
    out+=t+struct.pack('<Bhh',c,x,vhy)
    if t==b'C': out+=struct.pack('<h',val(item()))
    elif t in b'LFR':
        out+=struct.pack('<h',val(item())); y=item(); out+=struct.pack('<h',vhy+val(y[1:]) if y[:1]==b'+' else val(y))
    else: s=s.replace(b'\x17',b'\x1a'); out+=bytes([len(s)])+s
d=b'VHLP\x01'
for i,(p,o) in enumerate(pages): d+=struct.pack('<hih',p,o,(pages[i+1][1] if i+1<len(pages) else off+len(out))-o)
d+=struct.pack('<h',-1)
open(sys.argv[2],'wb').write(d+out)
