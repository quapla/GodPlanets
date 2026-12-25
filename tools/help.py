#!/usr/bin/env python3
"""The help of VPA: vpa/help/vpa.hhh and vpa_rus.hhh (UTF-8) are edited by hand.
  python3 tools/help.py            check, then write vpa64/VPA64.HLP and VPA64_RUS.HLP
  python3 tools/help.py --check    check only; also that the two files are up to date (used by the tests and by package.sh)
Checked: known commands and numbers, text inside the page, no text over another text or over the lines at the bottom,
every key leads to a page that exists, both languages have the same pages and keys, every page the program opens exists."""
import os,re,subprocess,sys,tempfile
G=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); H=G+'/vpa/help/'
L=[('vpa.hhh','VPA64.HLP','cp437'),('vpa_rus.hhh','VPA64_RUS.HLP','cp866')]
def source(f):
    return open(H+f,encoding='utf-8').read().split('\n')
def num(x): return int(x[1:],16) if x[:1]=='$' else int(x)
def check(f,s):
    bad=[]; pages={}; W=480; page=None; y=0
    def say(n,t): bad.append(f'{f}:{n}: {t}')
    if s[0].strip()!='VHLP': say(1,'no VHLP signature')
    for n,l in enumerate(s[1:],2):
        l=l.strip(' \t\r')
        if not l or l[0]==';': continue
        m=re.match(r'([A-Za-z]+)[ ,\t]*(.*)$',l); k=m[1].upper(); r=m[2]
        try:
            if k=='WIDTH': W=num(r.split()[0]); continue
            if k=='PAGE':
                page=num(r.split()[0]); y=0
                if page in pages: say(n,f'page {page} twice')
                pages[page]=dict(keys={},text=[],line=n); continue
            if page is None: say(n,'before the first page'); continue
            p=pages[page]
            if k=='KEY':
                a=re.split(r'[ ,\t]+',r); 
                if num(a[0]) in p['keys']: say(n,f'key {a[0]} twice on page {page}')
                p['keys'][num(a[0])]=(num(a[1]),n); continue
            if k not in('T','L','F','R','C'): say(n,f'unknown command {k}'); continue
            q=re.match(r'(\S+?)[ ,\t]+(\S+?)[ ,\t]+(\S+?)(?:[ ,\t]+(.*))?$',r)
            c,x,yy,rest=q[1],q[2],q[3],(q[4] or '')
            if not 0<=num(c)<=15: say(n,f'colour {c}')
            y=y+int(yy[1:] or 0) if yy[0]=='+' else num(yy)
            if k=='T':
                t=rest.strip(' '); lead=len(t)-len(t.lstrip(' '))
                x=(W-len(t)*8)//2 if x=='*' else num(x)
                if len(t)>255: say(n,'text too long')
                if x<0 or x+len(t)*8>W+7: say(n,f'text ends at {x+len(t)*8} of {W}: {t[:50]}')
                if not 0<=y<=472: say(n,f'text at y={y}: {t[:50]}')
                p['text'].append((x+lead*8,x+len(t)*8,y,n,t))
        except (ValueError,IndexError,TypeError,AttributeError) as e: say(n,f'not understood: {l[:60]} ({e})')
    for i,p in pages.items():
        for k,(to,n) in p['keys'].items():
            if to not in pages: say(n,f'page {i}: key leads to page {to}, which does not exist')
        T=p['text']
        for a in range(len(T)):
            for b in range(a+1,len(T)):
                A,B=T[a],T[b]
                if A[0]<B[1] and B[0]<A[1] and abs(A[2]-B[2])<8 and clash(A,B):
                    say(B[3],f'page {i}: over the text of line {A[3]} (y {A[2]}/{B[2]}): {B[4].strip()[:40]}')
    return bad,pages
def clash(A,B):
    """two texts share a place with different letters (the help writes coloured letters into gaps or over the same letters)"""
    a,b=([(x1-len(t)*8+k*8,ch) for k,ch in enumerate(t) if ch!=' '] for _,x1,_,_,t in(A,B))
    return any(abs(p-q)<8 and (p!=q or c!=d or A[2]!=B[2]) for p,c in a for q,d in b)
def used():
    """pages the program opens: helpscr = number or named constant"""
    c=set(); d={}
    for n in os.listdir(G+'/vpa/src'):
        t=open(G+'/vpa/src/'+n,encoding='utf-8',errors='replace').read()
        d.update({k.lower():int(v) for k,v in re.findall(r'\b(\w*Help\w*)\s*=\s*(\d+)\s*[;,]',t)}); c|=set(re.findall(r'helpscr\s*=\s*(?:\(\w+\))?(?:\w+::)*(\w+)\s*;',t,re.I))
    return {int(x) if x.isdigit() else d[x.lower()] for x in c if x.isdigit() or x.lower() in d}
def main():
    only='--check' in sys.argv; bad=[]; P=[]
    for f,out,enc in L:
        s=source(f); b,p=check(f,s); bad+=b; P.append(p)
        for i in sorted(used()-set(p)): bad.append(f'{f}: the program opens page {i}, which does not exist')
        with tempfile.TemporaryDirectory() as t:
            open(t+'/x.hhh','wb').write('\n'.join(s).encode(enc)); subprocess.run([sys.executable,G+'/tools/vhlpmake.py',t+'/x.hhh',t+'/x.hlp'],check=True); new=open(t+'/x.hlp','rb').read()
        if only:
            if open(f'{G}/vpa64/{out}','rb').read()!=new: bad.append(f'{out} is not up to date: python3 tools/help.py')
        else: open(f'{G}/vpa64/{out}','wb').write(new)
    for i in sorted(set(P[0])^set(P[1])): bad.append(f'page {i} only in one language')
    for i in sorted(set(P[0])&set(P[1])):
        a,b=({k:v[0] for k,v in p[i]['keys'].items()} for p in P)
        if a!=b: bad.append(f'page {i}: keys differ between the languages: {sorted(set(a.items())^set(b.items()))}')
    print(*bad,sep='\n'); print(f'help: {len(P[0])} pages, {len(bad)} problems'); return bool(bad)
sys.exit(main())
