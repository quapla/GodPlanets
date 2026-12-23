# Reads the key tables of ptccrt.pas (KeyMode kmGO32) into ptccrt_expected.json for test_bios_keys.gd.
# Needs the PTC key codes: keyeventd.inc of the Free Pascal package ptc.
import re,json,os
t=open('/opt/godplanets/orig/src/vpa64/src/unit/ptccrt.pas').read()
ev=open('/tmp/keyeventd.inc').read()
codes={m[1]:int(m[2],16) for m in re.finditer(r'(PTCKEY_\w+)\s*=\s*\$([0-9A-Fa-f]+)',ev)}
t=t[t.index('if KeyEv.Alt then\n'):]
parts=t.split('case KeyEv.Code of')[1:5]
def val(s):
    m=re.search(r"KeyBufAdd\(((?:#\d+)+)\)",s); return [int(x) for x in m[1].split('#')[1:]] if m else None
def ev_(b):
    b=b.strip()
    m=re.match(r'if KeyMode (?:= (\w+)|in \[([^\]]*)\]) then (.*)',b)
    if not m: return val(b)
    modes=[x.strip() for x in (m[1] or m[2]).split(',')]
    if 'kmGO32' in modes: return val(m[3].split(' else ')[-1] if 'pmkNumPadKey' in m[3] else m[3])   # Enter, not the one of the keypad
    e=re.search(r'\belse\b(.*)',m[3])
    return ev_(e[1]) if e else None
out={}
for name,p in zip(['alt','ctrl','shift','plain'],parts):
    p=re.sub(r'\{.*?\}','',p,flags=re.S)
    items=re.split(r'((?:PTCKEY_\w+\s*,\s*)*PTCKEY_\w+\s*):(?!=)',p)
    r={}
    for k,b in zip(items[1::2],items[2::2]):
        if 'KeyBufAddUnicode' in b: b=b[:re.search(r'\n\s*else\s*\n',b).start()]
        v=ev_(' '.join(b.split()))
        for n in re.findall(r'PTCKEY_\w+',k): r[codes[n]]=v
    out[name]={k:(-1 if v is None else (v[1]<<8 if v[0]==0 and len(v)==2 else v[0])) for k,v in r.items()}
print({k:len(v) for k,v in out.items()})
print(out['alt'][10],out['ctrl'][0x36],out['ctrl'][0x31],out['ctrl'][0x6b],out['alt'][0x2f],out['ctrl'][0x65],out['plain'][0x0c])
json.dump(out,open('/opt/godplanets/GodPlanet/tests/suite/ptccrt_expected.json','w'),indent=0,sort_keys=True)
