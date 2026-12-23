# GodPlanet - Pascal (Turbo/Free Pascal) -> C++ translator: semantics and output.
# (C) 2026 GodPlanet project. MPL 2.0.
# Integer rules measured with fpc 3.2.2 (-Mtp, x86_64): + - * div mod in 64 bit, shl/shr in 32 bit,
# single stays single with integers and exactly representable constants.
import sys, os, re, struct
from pasparse import Parser, N, PErr
CPPKW=set("""alignas alignof and and_eq asm auto bitand bitor bool break case catch char class compl const constexpr const_cast continue decltype default
delete do double dynamic_cast else enum explicit export extern false float for friend goto if inline int long mutable namespace new noexcept not not_eq
nullptr operator or or_eq private protected public register reinterpret_cast return short signed sizeof static static_assert static_cast struct switch template
this thread_local throw true try typedef typeid typename union unsigned using virtual void volatile wchar_t while xor xor_eq rt linux unix i386 near far
i8 u8 i16 u16 i32 u32 i64 u64 Char Bool V C requires concept errno stdin stdout stderr NULL EOF pv pc v c up self_ main run asm_ INFINITY NAN""".split())
def cn(s): return s+'_' if s in CPPKW else s
class T:
    def __init__(s,k,**kw): s.k=k; s.name=None; s.__dict__.update(kw)
    def __repr__(s): return f'T<{s.k} {s.name or ""}>'
def I(name,size,sg):
    b=size*8; return T('int',c=name,size=size,lo=-(1<<(b-1)) if sg else 0,hi=(1<<(b-1))-1 if sg else (1<<b)-1)
i8=I('i8',1,1);u8=I('u8',1,0);i16=I('i16',2,1);u16=I('u16',2,0);i32=I('i32',4,1);u32=I('u32',4,0);i64=I('i64',8,1);u64=I('u64',8,0)
CH=T('char',c='Char',size=1);BO=T('bool',c='Bool',size=1);F4=T('real',c='float',size=4);F8=T('real',c='double',size=8)
AS=T('astr',c='rt::AStr',size=8);PTR=T('ptr',to=None,size=8);UNT=T('untyped',size=0);LIT=T('lit');NILT=T('nil');SETL=T('setlit');VOID=T('void',c='void')
TEXT=T('text',c='rt::Text',size=896);FILE=T('file',of=None,c='rt::File',size=632);PCH=T('ptr',to=CH,size=8)
def SS(n): return T('sstr',n=n,size=n+1)
S255=SS(255)
class E:
    __slots__=('c','t','lo','hi','l','lv','cv','p','sym','raw')
    def __init__(s,c,t,lo=None,hi=None,l=False,lv=False,cv=None,p=20):
        s.c=c;s.t=t;s.lv=lv;s.cv=cv;s.p=p;s.sym=None;s.raw=None
        if t.k=='int' and lo is None: lo,hi=t.lo,t.hi
        s.lo=lo;s.hi=hi;s.l=l
class Sym:
    def __init__(s,k,name,**kw): s.k=k;s.name=name;s.__dict__.update(kw)
class Scope(dict):
    def __init__(s,up=None,**kw): s.up=up; s.__dict__.update(kw)
    def find(s,n):
        while s is not None:
            if n in s: return s[n]
            s=s.up
def P(e,p): return e.c if e.p>=p else '('+e.c+')'
def fits32(lo,hi): return lo>=-(1<<31) and hi<(1<<31)
def cstr(b):
    o=[];
    for x in b:
        ch=chr(x)
        if ch in '"\\': o.append('\\'+ch)
        elif ch=='?': o.append('\\?')
        elif 32<=x<127: o.append(ch)
        else: o.append('\\%03o'%x)
    return '"'+''.join(o)+'"'
def cchar(x):
    if x in(39,92): return "'\\"+chr(x)+"'"
    if 32<=x<127: return "'"+chr(x)+"'"
    return '0x%02X'%x
def cint(v):
    if v==-(1<<63): return '(-9223372036854775807LL-1)'
    if v>=(1<<63): return f'{v}ULL'
    if not fits32(v,v): return f'{v}LL'
    if v==-(1<<31): return '(-2147483647-1)'
    return str(v)
def isf4(v):
    try: return struct.unpack('f',struct.pack('f',v))[0]==v
    except OverflowError: return False
def creal(v,t):
    r=repr(float(v)); return r+('f' if t is F4 else '')
RED={'+':11,'-':11}
class Unit: pass
class Trans:
    def __init__(s,srcs,defs,incs,out,bigenum=False):
        s.srcs=srcs; s.defs=defs; s.incs=incs; s.out=out; s.units={}; s.errs=[]; s.warn=[]; s.matrix=[]
        g=Scope(); s.g=g
        for n,t in dict(integer=i16,smallint=i16,shortint=i8,byte=u8,word=u16,longint=i32,cardinal=u32,longword=u32,dword=u32,int64=i64,qword=u64,comp=i64,char=CH,ansichar=CH,boolean=BO,bytebool=BO,real=F8,double=F8,extended=F8,single=F4,ansistring=AS,pointer=PTR,text=TEXT,textfile=TEXT,file=FILE,pchar=PCH,pansichar=PCH,
            pbyte=T('ptr',to=u8,size=8),pword=T('ptr',to=u16,size=8),plongint=T('ptr',to=i32,size=8),pinteger=T('ptr',to=i16,size=8),pint64=T('ptr',to=i64,size=8),psmallint=T('ptr',to=i16,size=8),ptrint=i64,codepointer=PTR,ptruint=u64,sizeuint=u64,sizeint=i64,nativeint=i64,shortstring=S255).items(): g[n]=Sym('type',n,t=t)
        g['string']=Sym('type','string',t=None)
        g['true']=Sym('const','true',t=BO,v=1); g['false']=Sym('const','false',t=BO,v=0)
        g['maxint']=Sym('const','maxint',t=i16,v=32767); g['maxlongint']=Sym('const','x',t=i32,v=2147483647); g['pi']=Sym('const','pi',t=F8,v=3.141592653589793)
        g['directoryseparator']=Sym('const','x',t=LIT,v=b'\\'); g['lineending']=Sym('const','x',t=LIT,v=b'\r\n')
        for n,t in dict(stderr=TEXT,errorcode=u16,output=TEXT,input=TEXT,exitproc=PTR,exitcode=i32,erroraddr=PTR,filemode=u8,randseed=u32,inoutres=i32).items(): g[n]=Sym('var',n,t=t,unit=None,c='rt::'+{'output':'Output','stderr':'Output','input':'Input','errorcode':'exitcode'}.get(n,n))
        s.u=None; s.fn=None; s.mode='tp'
    def e_(s,n,m):
        x=f'{s.u.name if s.u else ""}:{getattr(n,"file","")}:{getattr(n,"line",0)}: {m}'; raise PErr(x)
    # ---------- types
    def ctype(s,t):
        if t.name and t.k in('record','object','array','enum','set','proc','file') : return t.name
        k=t.k
        if k in('int','char','bool','real','astr','text','void'): return t.c
        if k=='sstr': return f'rt::PStr<{t.n}>'
        if k=='ptr': return 'void*' if t.to is None or t.to.k=='untyped' else s.ctype(t.to)+'*' if t.to.k!='proc' or t.to.name else 'void*'
        if k=='array': return f'rt::Arr<{s.ctype(t.of)},{t.lo},{t.hi}>'
        if k=='set': return f'rt::Set<{t.base},{t.size}>'
        if k=='file': return 'rt::File' if t.of is None else f'rt::TFile<{s.ctype(t.of)}>'
        if k=='dynarr': return f'rt::DynArr<{s.ctype(t.of)}>'
        if k=='openarr': return f'rt::Open<{s.ctype(t.of)}>'
        if k=='proc': return t.name or s.anonproc(t)
        if k in('untyped','nil'): return 'void*'
        raise PErr(f'ctype {t}')
    def anonproc(s,t):
        t.name=s.tname('TProcAnon'); s.tyout.append(f'using {t.name.split("::")[-1]} = {s.fsig(t)};'); return t.name
    def fsig(s,t): return f'{s.ctype(t.ret) if t.ret else "void"} (*)({", ".join(s.pdecl(p,False) for p in t.params)})'
    def canon(s,t):
        return s.ctype(t) if not(t.k=='enum') else t.c
    def tname(s,n):
        b=cn(n); i=0; x=b
        while x in s.u.tnames: i+=1; x=f'{b}_{i}'
        s.u.tnames.add(x); return f'{s.u.ns}::{x}'
    def size(s,t):
        if t.k=='record' or t.k=='object': return t.size
        if t.k=='array': return s.size(t.of)*(t.hi-t.lo+1)
        return t.size
    def align(s,t):
        if t.k=='array': return s.align(t.of)
        if t.k=='record': return t.al
        if t.k in('sstr','set'): return 1 if t.k=='sstr' or t.size not in(2,4) else t.size
        return min(8,max(1,t.size))
    def rngt(s,lo,hi):
        for t in(u8,i8,u16,i16,i32,u32,i64):
            if t.lo<=lo and hi<=t.hi: 
                r=T('int',c=t.c,size=t.size,lo=lo,hi=hi); return r
    def mkt(s,n,nm='anon',decl=None):
        """AST type -> T; hoists struct/enum definitions into s.tyout"""
        k=n.k
        if k=='name':
            if getattr(n,'q',None): return s.sc.find(n.q.lower()).u.scope[n.name.lower()].t
            s.need(n.name.lower()); y=s.sc.find(n.name.lower())
            if not y or y.k!='type': s.e_(n,f'type {n.name}?')
            return y.t if y.t is not None else S255
        if k=='sstr': return S255 if n.n is None else SS(s.cint_(n.n))
        if k=='astr': return AS
        if k=='ptr':
            t=T('ptr',to=None,size=8)
            if n.to.k=='name':
                l=n.to.name.lower(); it=s.fwd.get(l) if s.fwd else None
                if it is None or it.type.k not in('record','object'): s.need(l)
                y=s.sc.find(l)
                if not y or y.k!='type': s.e_(n,f'ptr to {n.to.name}?')
                t.to=y.t or S255
            else: t.to=s.mkt(n.to,nm+'_t')
            return t
        if k=='range':
            a=s.const(n.lo); b=s.const(n.hi)
            if a.t.k=='enum': r=T('enum',c=a.t.c,size=a.t.size,n=a.t.n,names=a.t.names); r.name=a.t.name; r.rlo=a.cv; r.rhi=b.cv; return r
            if a.t.k in('lit','char'): r=T('char',c='Char',size=1); r.lo=s.ordv(a); r.hi=s.ordv(b); return r
            if a.t.k=='bool': return BO
            return s.rngt(a.cv,b.cv)
        if k=='enum':
            t=T('enum',size=(1 if len(n.names)<=256 else 2) if s.mode=='tp' else 4,n=len(n.names),names=n.names); t.name=s.tname(nm); t.c=t.name
            s.tyout.append(f'enum {t.name.split("::")[-1]} : { {1:"u8",2:"u16",4:"i32"}[t.size]} {{ {", ".join(cn(x)+(f" = {s.cint_(n.vals[x])}" if x in n.vals else "") for x in n.names)} }};'); q=-1; t.vals=[]
            for x in n.names: q=s.cint_(n.vals[x]) if x in n.vals else q+1; t.vals.append(q)
            t.n=max(t.vals)+1
            for i,x in zip(t.vals,n.names): s.sc[x.lower()]=Sym('const',x,t=t,v=i,c=f'{s.u.ns}::{cn(x)}')
            return t
        if k=='array':
            it=s.mkt(n.idx,nm+'_i'); lo,hi=s.ordrange(it); of=s.mkt(n.of,nm+'_e'); return T('array',it=it,lo=lo,hi=hi,of=of)
        if k=='set':
            it=s.mkt(n.of,nm+'_i'); lo,hi=s.ordrange(it)
            if s.mode=='tp': base=lo&~7; size=hi//8-lo//8+1
            else: base=0; size=4 if hi<32 else 32
            return T('set',of=it,base=base,size=size)
        if k=='file': return FILE if n.of is None else T('file',of=s.mkt(n.of,nm+'_r'),size=632)
        if k=='dynarr': return T('dynarr',of=s.mkt(n.of,nm+'_e'),size=8)
        if k=='openarr': return T('openarr',of=s.mkt(n.of,nm+'_e'),size=0)
        if k=='proctype':
            t=T('proc',size=8,params=s.mkparams(n.params),ret=s.mkt(n.ret) if n.ret else None); return t
        if k=='record':
            t=decl or T('record',fields={},order=[]); t.name=t.name or s.tname(nm); sh=t.name.split('::')[-1]
            pack=1 if getattr(n,'packed',False) or n.pack==1 else 8
            out=[]; off,al=s.recfields(t,n.fields,0,pack,out,'  ',nm); 
            if pack!=1 and off%al: off+=al-off%al
            t.size=off; t.al=al if pack!=1 else 1; t.pack=pack
            s.tyout.append(('#pragma pack(push,1)\n' if pack==1 else '')+f'struct {sh} {{\n'+'\n'.join(out)+'\n};'+('\n#pragma pack(pop)' if pack==1 else '')+f'\nstatic_assert(sizeof({sh})=={off});')
            s.fwdst.append(sh); return t
        if k=='object': return s.mkobj(n,nm,decl)
        s.e_(n,'type kind '+k)
    def recfields(s,t,fs,off,pack,out,ind,nm):
        al=1
        def place(ft):
            nonlocal off,al
            a=min(pack,s.align(ft)); al=max(al,a); off=(off+a-1)//a*a; o=off; off+=s.size(ft); return o
        i=0
        while i<len(fs):
            f=fs[i]
            if f.k=='var':
                ft=s.mkt(f.type,nm+'_'+f.name); names=[f.name]
                while i+1<len(fs) and fs[i+1].k=='var' and fs[i+1].type is f.type: i+=1; names.append(fs[i].name)
                for x in names: t.fields[x.lower()]=(cn(x),ft,place(ft))
                cm=s.lcm(f)
                out.append(f'{ind}{s.ctype(ft)} {", ".join(cn(x) if "*" not in s.ctype(ft) or q==0 else "*"*(len(s.ctype(ft))-len(s.ctype(ft).rstrip("*")))+cn(x) for q,x in enumerate(names))};{cm}')
            else:
                tt=s.mkt(f.tagt)
                if f.tag: t.fields[f.tag.lower()]=(cn(f.tag),tt,place(tt)); out.append(f'{ind}{s.ctype(tt)} {cn(f.tag)};')
                start=off; mx=off; out.append(ind+'union {')
                for arm in f.arms:
                    if not arm: continue
                    o2=[]; e,a2=s.recfields(t,arm,start,pack,o2,ind+'    ',nm); al=max(al,a2); mx=max(mx,e)
                    out+= [ind+'  struct {']+o2+[ind+'  };']
                out.append(ind+'};'); off=mx
            i+=1
        return off,al
    def lcm(s,n):
        return ''
    def mkobj(s,n,nm,decl):
        t=decl or T('object',fields={},methods={},base=None,size=0); t.name=t.name or s.tname(nm); sh=t.name.split('::')[-1]
        if n.base: y=s.sc.find(n.base.lower()); t.base=y.t
        out=[]; hasv=False
        for m in n.members:
            if m.k=='var':
                ft=s.mkt(m.type,nm+'_'+m.name); t.fields[m.name.lower()]=(cn(m.name),ft,0); out.append(f'  {s.ctype(ft)} {cn(m.name)};')
            else:
                y=Sym('proc',m.name,params=s.mkparams(m.params),ret=s.mkt(m.ret) if m.ret else None,c=cn(m.name),kind=m.kind,cls=t,virt=m.virt); t.methods[m.name.lower()]=y; hasv|=m.virt
                y.node=m; y.unit=s.u; y.nested=False
                out.append(f'  {"virtual " if m.virt else ""}{s.ctype(y.ret) if y.ret else "void"} {y.c}({", ".join(s.pdecl(p) for p in y.params)});')
        b=f' : {t.base.name}' if t.base else ''
        s.tyout.append(f'struct {sh}{b} {{\n'+'\n'.join(out)+'\n};'); s.fwdst.append(sh); return t
    def ordrange(s,t):
        if t.k=='int': return t.lo,t.hi
        if t.k=='char': return getattr(t,'lo',0),getattr(t,'hi',255)
        if t.k=='bool': return 0,1
        if t.k=='enum': return getattr(t,'rlo',0),getattr(t,'rhi',t.n-1)
        raise PErr(f'ordrange {t}')
    def mkparams(s,ps):
        r=[]; last=None
        for p in ps:
            if p.type is None: t=UNT
            elif last and last[0] is p.type: t=last[1]
            else: t=s.mkt(p.type,'par'); 
            last=(p.type,t); r.append(Sym('param',p.name,t=t,mode=p.mode,c=cn(p.name),dflt=getattr(p,'dflt',None)))
        return r
    def pdecl(s,p,name=True):
        t=p.t; x=' '+p.c if name else ''
        if t.k=='untyped': return 'void*'+x
        if t.k=='openarr': return s.ctype(t)+x
        c=s.ctype(t)
        if p.mode=='var': return c+'&'+x
        if p.mode=='const' and t.k in('sstr','astr','record','array','object','set'): return 'const '+c+'&'+x
        return c+x
    # ---------- constants
    def const(s,n):
        e=s.ex(n)
        if e.cv is None: s.e_(n,'constant expected: '+e.c)
        return e
    def ordv(s,e): return e.cv[0] if isinstance(e.cv,bytes) else int(e.cv)
    def cint_(s,n): return s.ordv(s.const(n))
    def kint(s,v,c=None):
        t=s.rngt(v,v) if v<(1<<63) else u64; 
        r=E(c or cint(v),i64 if t is None else t,v,v,not fits32(v,v),cv=v,p=20 if v>=0 or c else 14); return r
    def kreal(s,v,c=None): t=F4 if isf4(v) else F8; return E(c or creal(v,t),t,cv=float(v),p=20 if v>=0 or c else 14)
    def kstr(s,b): return E(None,LIT,cv=b)
    # ---------- expression helpers
    def sv(s,e,n=None):
        t=e.t
        if t.k=='lit': return f'rt::lit({cstr(e.cv)})' if e.raw is None else e.raw
        if t.k=='char': return f'rt::chs({e.c})'
        if t.k in('sstr','astr'): return e.c if e.c.startswith('rt::cat(') else f'rt::sv({e.c})'
        if t.k=='array' and t.of.k=='char': return f'rt::sv({e.c})'
        if t.k=='ptr' and t.to and t.to.k=='char': return f'rt::pcs({e.c})'
        s.e_(n,f'string expected, {t} {e.c}')
    def isstr(s,t): return t.k in('lit','char','sstr','astr') or (t.k=='array' and t.of.k=='char') or (t.k=='ptr' and t.to is not None and t.to.k=='char')
    def chv(s,e):
        if e.t.k=='lit': return cchar(e.cv[0])
        return e.c
    def num(s,e,n=None):
        """integer code usable in arithmetic"""
        if e.t.k=='int': return e
        s.e_(n,f'number expected {e.t} {e.c}')
    def flt(s,e,t,n=None):
        if e.t.k=='int':
            if e.cv is not None: return E(creal(e.cv,t),t,cv=float(e.cv),p=20 if e.cv>=0 else 14)
            return E(f'({t.c}){P(e,15)}',t,p=15)
        if e.t.k=='real':
            if e.cv is not None: return E(creal(e.cv,t),t,cv=e.cv,p=20 if e.cv>=0 else 14)
            if e.t.size==t.size: return e
            return E(f'({t.c}){P(e,15)}',t,p=15)
        s.e_(n,f'float expected {e.t}')
    def conv(s,e,t,n=None):
        """value of e as type t (assignment compatible)"""
        k=t.k; ek=e.t.k
        if k=='int':
            if ek!='int': s.e_(n,f'int expected, got {e.t} {e.c}')
            return e.c
        if k=='real': return s.flt(e,F4 if t.size==4 else F8,n).c
        if k=='char':
            if ek=='lit':
                if len(e.cv)!=1: s.e_(n,'char expected')
                return cchar(e.cv[0])
            if ek!='char': s.e_(n,f'char expected {e.t}')
            return e.c
        if k=='bool':
            if ek!='bool': s.e_(n,f'bool expected {e.t} {e.c}')
            return e.c
        if k=='enum':
            if ek!='enum': s.e_(n,f'enum expected {e.t} {e.c}')
            return e.c if s.ctype(e.t)==s.ctype(t) else f'({s.ctype(t)}){P(e,15)}'
        if k=='sstr':
            if ek=='sstr' and e.t.n==t.n: return e.c
            return f'{s.ctype(t)}({s.sv(e,n)})'
        if k=='astr':
            if ek=='astr': return e.c
            return f'rt::AStr({s.sv(e,n)})'
        if k=='ptr':
            if ek=='nil': return 'nullptr'
            if ek=='lit' and t.to and t.to.k=='char': return f'(Char*){cstr(e.cv)}'
            if ek=='array' and t.to and t.to.k=='char': return f'(Char*)&{P(e,15)}'
            if ek=='proc' : return f'(void*){P(e,15)}'
            if ek=='int': return f'({s.ctype(t)})(i64){P(e,15)}'
            if ek!='ptr': s.e_(n,f'pointer expected {e.t} {e.c}')
            a=s.ctype(t); return e.c if a==s.ctype(e.t) or a=='void*' else f'({a}){P(e,15)}'
        if k=='proc':
            if ek=='nil': return 'nullptr'
            if ek=='proc' and s.ctype(e.t)==s.ctype(t): return e.c
            return f'({s.ctype(t)}){P(e,15)}'
        if k=='set':
            if ek=='setlit': return f'{s.ctype(t)}({e.c})'
            if s.ctype(e.t)==s.ctype(t): return e.c
            return f'{s.ctype(t)}({e.c})'
        if k=='array' and t.of.k=='char' and ek in('lit','sstr','astr','char'): return f'rt::tochars<{s.ctype(t)}>({s.sv(e,n)})'
        if k in('record','array','object','dynarr'):
            if ek!=k: s.e_(n,f'{t} expected, got {e.t} {e.c}')
            return e.c if s.ctype(t)==s.ctype(e.t) else f'rt::as<{s.ctype(t)}>({e.c})'
        s.e_(n,f'conv {e.t}->{t}')
    def cast(s,t,e,n,lvalue=False):
        k=t.k; c=s.ctype(t); ek=e.t.k
        if ek=='untyped': r=E(f'(*({c}*){P(e,15)})',t,lv=True); return r
        if e.cv is not None and not isinstance(e.cv,(list,)) and k in('int','char','bool','enum') and ek in('int','char','bool','enum','lit') and not(ek=='lit' and len(e.cv)!=1):
            v=s.ordv(e)
            if k=='int':
                v&=(1<<(t.size*8))-1
                full={1:(i8,u8),2:(i16,u16),4:(i32,u32),8:(i64,u64)}[t.size]
                if t.c[0]=='i' and v>=1<<(t.size*8-1): v-=1<<(t.size*8)
                r=s.kint(v); r.t=t; return r
            if k=='char': return E(cchar(v&255),CH,cv=v&255)
            if k=='bool': return E('true' if v else 'false',BO,cv=v)
            return E(f'({c}){v}',t,cv=v,p=15)
        if lvalue or (e.lv and k in('record','array','object','sstr','set')) :
            if not e.lv: s.e_(n,f'cast lvalue {e.c}')
            return E(f'rt::as<{c}>({e.c})',t,lv=True)
        if k in('int','char','enum'):
            if ek=='lit': s.e_(n,'cast lit')
            if ek in('ptr','proc'): return E(f'({c})(i64){P(e,15)}',t,p=15,l=t.size==8)
            if ek=='real': s.e_(n,'cast real->int')
            if ek in('array','sstr','record','set'): return E(f'rt::as<{c}>({e.c})',t,lv=e.lv)
            r=E(f'({c}){P(e,15)}',t,p=15,l=k=='int' and t.size==8); 
            if e.lv: r.raw=e
            if k=='int' and ek=='int' and t.lo<=e.lo and e.hi<=t.hi: r.lo,r.hi=e.lo,e.hi
            return r
        if k=='bool': return E(f'(Bool)({e.c})',t,p=15)
        if k=='ptr' or k=='proc':
            if ek=='nil': return E(f'({c})nullptr',t,p=15)
            if ek in('int',): return E(f'({c})(u64){P(e,15)}',t,p=15)
            if ek in('astr',): return E(f'rt::pchar({e.c})',t)
            if ek=='lit': return E(f'(Char*){cstr(e.cv)}',t,p=15)
            r=E(f'({c}){P(e,15)}',t,p=15); 
            if e.lv: r.raw=e
            return r
        if k=='real': 
            if ek=='int' or ek=='real': return s.flt(e,F4 if t.size==4 else F8,n)
        if k in('sstr','astr'): return E(s.conv(e,t,n),t)
        if k=='set': return E(f'rt::as<{c}>({e.c})',t)
        s.e_(n,f'cast {e.t}->{t}')
    def addr(s,e,n):
        if e.t.k=='untyped': return e.c
        if e.raw is not None and isinstance(e.raw,E): e=e.raw
        if not e.lv: s.e_(n,f'address of {e.c}')
        if e.c.startswith('(*') and e.c.endswith(')') and s.bal(e.c[2:-1]):
            x=e.c[2:-1]
            return ('('+x[7:-1]+')' if not re.fullmatch(r"[\w:.>-]+",x[7:-1]) else x[7:-1]) if x.startswith('rt::nn(') and s.bal(x[7:-1]) else x
        return '&'+P(e,15)
    def bal(s,c):
        d=0
        for ch in c:
            if ch=='(': d+=1
            if ch==')': d-=1
            if d<0: return False
        return d==0
    # ---------- identifiers
    def path(s,fr):
        """prefix to reach variables of frame fr from the current function"""
        p=''; f=s.fn
        if f is None: return ''
        if f.frame is fr: return ''      # own frame: members or plain locals
        f2=f; 
        # the current function runs inside a struct if it has nested procs or is nested
        cur=f
        first=True
        while cur is not None and cur.frame is not fr:
            if cur.hasnest or False: p+='up.' 
            cur=cur.parent
        if cur is None: raise PErr('frame path')
        return p
    def symc(s,y):
        if y.k in('local','param','result') :
            pre=s.path(y.frame) if y.frame is not s.fn.frame else ''
            return pre+y.c
        if y.k=='var' and y.unit is not None and getattr(y,'st',None): return f'{y.unit.ns}::{y.st}.{y.c}'
        return y.c
    def lookup(s,n):
        l=n.lower()
        return s.sc.find(l)
    def fromsym(s,y,n,call=True):
        k=y.k
        if k=='const':
            t=y.t; v=y.v; c=getattr(y,'c',None)
            if t.k=='int': r=s.kint(v,c); return r
            if t.k=='real': return s.kreal(v,c)
            if t.k=='lit': r=s.kstr(v); r.raw=c; return r
            if t.k=='bool': return E(c or ('true' if v else 'false'),BO,cv=v)
            if t.k=='char': return E(c or cchar(v),CH,cv=v)
            if t.k=='enum': return E(c,t,cv=v)
            if t.k=='nil': return E('nullptr',NILT,cv=0)
            if t.k=='setlit': return E(c,SETL,cv=v)
        if k in('var','local','param','result'):
            if getattr(y,'abs',None) is not None:
                b=y.abs()
                if b.t.k=='untyped': return E(f'(*({s.ctype(y.t)}*){P(b,15)})',y.t,lv=True)
                return E(f'rt::as<{s.ctype(y.t)}>({b.c})',y.t,lv=True)
            r=E(s.symc(y),y.t,lv=True); r.sym=y
            return r
        if k=='field': r=E(f'{y.base}{y.c}',y.t,lv=True); return r
        if k=='proc':
            if call: return s.call(y,[],n)
            r=E(s.procref(y),T('procsym')); r.sym=y; return r
        s.e_(n,f'symbol {y.k} {y.name}')
    def procref(s,y):
        if y.nested: return s.path(y.home.frame)+y.c if y.home.frame is not s.fn.frame else y.c
        if getattr(y,'cls',None): return getattr(y,'base','')+y.c
        return f'{y.unit.ns}::{y.c}'
    # ---------- calls
    def arg(s,p,a,n):
        t=p.t
        if t.k=='untyped':
            e=s.ex(a)
            if e.lv or e.t.k=='untyped' or isinstance(e.raw,E): return '(void*)'+(lambda q:q if q[0]!='(' or s.bal(q[1:-1]) else '('+q+')')(s.addr(e,a)) if not (e.lv and False) else ''
            if e.t.k=='lit': return f'(void*){cstr(e.cv)}'
            return f'(void*)&rt::tmp({e.c})' 
        if t.k=='openarr':
            if a.k=='setlit': 
                it=[s.conv(s.ex(x),t.of,a) for x,_ in a.items]; return f'rt::Open<{s.ctype(t.of)}>{{std::initializer_list<{s.ctype(t.of)}>{{{", ".join(it)}}}}}'
            e=s.ex(a)
            if e.t.k=='openarr': return e.c
            return f'rt::open({e.c})'
        if t.k=='proc':
            e=s.ex(a,nocall=True)
            if e.t.k=='procsym':
                if e.sym.params and not t.params or e.sym.ret is t: e=s.call(e.sym,[],a)
                else: return s.addrproc(e.sym,t,a)
            return s.conv(e,t,a)
        e=s.ex(a)
        if p.mode=='var':
            if isinstance(e.raw,E): e=E(f'rt::as<{s.ctype(e.t)}>({e.raw.c})',e.t,lv=True)
            if not e.lv: s.e_(a,f'var argument {e.c}')
            if e.t.k=='untyped': return f'*({s.ctype(t)}*){P(e,15)}'
            if s.canon(e.t)!=s.canon(t): return f'rt::as<{s.ctype(t)}>({e.c})'
            return e.c
        return s.conv(e,t,a)
    def addrproc(s,y,t,n):
        if y.nested: s.e_(n,'address of nested procedure '+y.name)
        c='&'+s.procref(y); return c if t.name is None or True and s.sigeq(y,t) else f'({s.ctype(t)}){c}'
    def sigeq(s,y,t):
        return [s.pdecl(p,False) for p in y.params]==[s.pdecl(p,False) for p in t.params] and (s.ctype(y.ret) if y.ret else 0)==(s.ctype(t.ret) if t.ret else 0)
    def call(s,y,args,n,pre=None):
        if getattr(y,'special',None): pass
        if len(args)<len(y.params) and all(q.dflt is not None for q in y.params[len(args):]): args=list(args)+[q.dflt for q in y.params[len(args):]]
        if len(args)!=len(y.params): s.e_(n,f'{y.name}: {len(args)} args for {len(y.params)}')
        c=(pre+y.c if pre is not None else s.procref(y))+'('+', '.join(s.arg(p,a,n) for p,a in zip(y.params,args))+')'
        if getattr(y,'iochk',False) and getattr(n,'io',False): pass
        return E(c,y.ret or VOID,l=bool(y.ret and y.ret.k=='int' and y.ret.size==8))
    def field(s,e,f,n):
        t=e.t; l=f.lower()
        if t.k=='ptr' and t.to is not None and t.to.k in('object','record') and s.mode!='tp': 
            e=E(f'(*{P(e,15)})',t.to,lv=True); t=t.to
        if t.k=='record' or t.k=='object':
            b=t
            while b is not None:
                if l in b.fields: nm,ft,_=b.fields[l]; return E(s.dot(e)+nm,ft,lv=True)
                if b.k=='object' and l in b.methods: y=b.methods[l]; r=E(s.dot(e),T('procsym')); r.sym=y; r.raw=s.dot(e); return r
                b=getattr(b,'base',None)
        s.e_(n,f'field {f} of {t} {e.c}')
    def dot(s,e):
        if e.c.startswith('(*') and s.bal(e.c[2:-1]) and e.c.endswith(')'):
            x=e.c[2:-1]
            if x.startswith('rt::nn(') and x.endswith(')') and s.bal(x[7:-1]): return x+'->'
            if re.fullmatch(r"[\w:.]+(\[[^\[\]]*\]|->\w+|\.\w+)*",x): return x+'->'
            return '('+x+')->'
        return P(e,18)+'.'
    # ---------- expressions
    def ex(s,n,nocall=False):
        k=n.k
        if k=='int': return s.kint(n.v)
        if k=='real': return s.kreal(n.v)
        if k=='str': return s.kstr(n.v)
        if k=='nil': return E('nullptr',NILT,cv=0)
        if k=='paren':
            e=s.ex(n.a); return e
        if k=='id':
            y=s.lookup(n.v)
            if y is None:
                b=BUILT.get(n.v.lower())
                if b: return b(s,n,[],[])
                s.e_(n,f'unknown {n.v}')
            if y.k=='unit' or y.k=='type': r=E('',T('sym')); r.sym=y; return r
            if y.k=='proc' and s.fn and (not nocall or getattr(n,'isres',0)):
                f=s.fn
                while f:
                    if f.sym is getattr(y,'orig',y) and y.ret is not None and (y.params or s.mode!='tp' or getattr(n,'isres',0)): return s.fromsym(f.result,n)
                    f=f.parent
            r=s.fromsym(y,n,not nocall)
            return r
        if k=='fld':
            a=s.ex(n.a)
            if a.t.k=='sym':
                if a.sym.k=='unit':
                    y=a.sym.u.scope.get(n.f.lower()) if a.sym.u else s.g.get(n.f.lower())
                    if y is None:
                        if a.sym.name.lower()=='system' and n.f.lower() in BUILT: return BUILT[n.f.lower()](s,n,[],[])
                        s.e_(n,f'{a.sym.name}.{n.f}?')
                    return s.fromsym(y,n,not nocall)
                s.e_(n,'type.')
            r=s.field(a,n.f,n)
            if r.t.k=='procsym' and not nocall: return s.call(r.sym,[],n,r.raw)
            return r
        if k=='deref':
            a=s.ex(n.a)
            if a.t.k!='ptr': s.e_(n,f'deref {a.t} {a.c}')
            if a.t.to is None: return E(a.c,UNT,p=a.p)
            return E(f'(*rt::nn({a.c}))',a.t.to,lv=True)
        if k=='idx':
            a=s.ex(n.a); i=s.ex(n.i); ic=cchar(i.cv[0]) if i.t.k=='lit' else i.c; t=a.t
            if t.k=='untyped': s.e_(n,'index untyped')
            if t.k=='array' or t.k=='openarr' or t.k=='dynarr': return E(f'{P(a,18)}[{ic}]',t.of,lv=True)
            if t.k in('sstr','astr'): return E(f'{P(a,18)}[{ic}]',CH,lv=True)
            if t.k=='ptr' and t.to: return E(f'{P(a,18)}[{ic}]',t.to,lv=True)
            if t.k=='lit': return E(f'{s.sv(a)}[{ic}]',CH)
            s.e_(n,f'index {t}')
        if k=='addr':
            if n.a.k=='apply' and False: pass
            a=s.ex(n.a,nocall=True)
            if a.t.k=='procsym':
                r=E('&'+(s.procref(a.sym)),T('ptr',to=None,size=8),p=15); 
                if a.sym.nested: s.e_(n,'@nested '+a.sym.name)
                r.c='(void*)'+r.c; r.sym=a.sym; return r
            if a.t.k=='proc' and s.mode=='tp' : 
                return E(f'(void*){P(a,15)}',PTR,p=15)
            if a.t.k=='lit': return E(f'(void*){cstr(a.cv)}',PTR,p=15)
            to=a.t if a.t.k!='untyped' else None
            return E(s.addr(a,n),T('ptr',to=to,size=8,anyp=True),p=15)
        if k=='not':
            a=s.ex(n.a)
            if a.t.k=='bool':
                if a.cv is not None: return E('false' if a.cv else 'true',BO,cv=0 if a.cv else 1)
                return E('!'+P(a,15),BO,p=15)
            a=s.num(a,n)
            if a.cv is not None:
                full={1:u8,2:u16,4:u32,8:u64}[a.t.size]; 
                v=~a.cv
                return s.kint(v)
            t=a.t; full={'i':{1:i8,2:i16,4:i32,8:i64},'u':{1:u8,2:u16,4:u32,8:u64}}[t.c[0]][t.size]
            return E(f'({t.c})~{P(a,15)}',full,p=15,l=t.size==8)
        if k=='neg':
            a=s.ex(n.a)
            if a.t.k=='real':
                if a.cv is not None: return s.kreal(-a.cv)
                return E('-'+P(a,15),a.t,p=14)
            a=s.num(a,n)
            if a.cv is not None: return s.kint(-a.cv)
            if a.t is u32 or a.c and a.t.c=='u32' and not a.l: return E(f'-(i64){P(a,15)}',i64,-a.hi,-a.lo,True,p=14)
            if not a.l and not fits32(-a.hi,-a.lo): return E(f'-(i64){P(a,15)}',i64,-a.hi,-a.lo,True,p=14)
            return E('-'+P(a,15) if not P(a,15).startswith('-') else f'-({a.c})',i64,-a.hi,-a.lo,a.l,p=14)
        if k=='setlit':
            parts=[]; cv=set()
            for a,b in n.items:
                x=s.ex(a); xc=cchar(x.cv[0]) if x.t.k=='lit' else x.c
                if b is not None:
                    y=s.ex(b); yc=cchar(y.cv[0]) if y.t.k=='lit' else y.c
                    parts.append(f'{{{xc},{yc}}}')
                    if cv is not None and x.cv is not None and y.cv is not None: cv|=set(range(s.ordv(x),s.ordv(y)+1))
                    else: cv=None
                else:
                    parts.append(f'{{{xc},{xc}}}')
                    if cv is not None and x.cv is not None: cv.add(s.ordv(x))
                    else: cv=None
            r=E('rt::mkset({'+', '.join(parts)+'})',SETL,cv=frozenset(cv) if cv is not None else None); r.raw=parts; return r
        if k=='apply': return s.apply(n)
        if k=='bin': return s.binop(n)
        if k=='inherited':
            m=n.v or s.fn.sym.name; b=s.fn.sym.cls.base; r=E('',T('procsym')); 
            while m.lower() not in b.methods: b=b.base
            r.sym=b.methods[m.lower()]; r.raw=b.name+'::'
            return r if nocall else s.call(r.sym,[],n,r.raw)
        s.e_(n,'expr '+k)
    def apply(s,n):
        f=n.f
        if f.k=='id':
            y=s.lookup(f.v); l=f.v.lower()
            if y is None or (y.k=='type' and False):
                b=BUILT.get(l)
                if not b: s.e_(n,f'unknown function {f.v}')
                n.ion=getattr(n,'io',False); return b(s,n,n.args,n.fmt)
            if y.k=='type':
                t=y.t if y.t is not None else (AS if getattr(f,'ho',False) else S255)
                if len(n.args)!=1: s.e_(n,'cast args')
                e=s.ex(n.args[0],nocall=t.k=='proc')
                if e.t.k=='procsym': return E(f'({s.ctype(t)})&{s.procref(e.sym)}',t,p=15)
                return s.cast(t,e,n)
            if y.k=='proc': return s.call(y,n.args,n)
            e=s.fromsym(y,f)
        else:
            if f.k=='fld' and f.a.k=='id':
                u=s.lookup(f.a.v)
                if u and u.k=='unit' and (u.u is None or f.f.lower() not in u.u.scope):
                    b=BUILT.get(f.f.lower())
                    if b: return b(s,n,n.args,n.fmt)
            e=s.ex(f,nocall=True)
        if e.t.k=='procsym': return s.call(e.sym,n.args,n,e.raw)
        if e.t.k=='proc':
            t=e.t; c=P(e,18)+'('+', '.join(s.arg(p,a,n) for p,a in zip(t.params,n.args))+')'; return E(c,t.ret or VOID)
        s.e_(n,f'call of {e.t} {e.c}')
    def binop(s,n):
        op=n.op; a=s.ex(n.a); b=s.ex(n.b); ak=a.t.k; bk=b.t.k
        if op=='in':
            x=cchar(a.cv[0]) if ak=='lit' else a.c
            if bk=='setlit':
                if a.cv is not None and b.cv is not None: v=s.ordv(a) in b.cv; return E('true' if v else 'false',BO,cv=int(v))
                if b.raw and isinstance(b.raw,list): return E(f'rt::in({x}, {{{", ".join(b.raw)}}})',BO)
            return E(f'{P(b,18)}.has({x})',BO)
        if ak in('set','setlit') or bk in('set','setlit'):
            if op in('+','-','*'):
                fn={'+':'su','-':'sd','*':'si'}[op]; cv=None
                if a.cv is not None and b.cv is not None: cv={'+':a.cv|b.cv,'-':a.cv-b.cv,'*':a.cv&b.cv}[op]
                return E(f'rt::{fn}({a.c}, {b.c})',SETL,cv=cv)
            f={'=':'rt::seq','<>':'!rt::seq','<=':'rt::sle'}.get(op)
            if op=='>=': return E(f'rt::sle({b.c}, {a.c})',BO)
            return E(f'{f}({a.c}, {b.c})',BO,p=15)
        if op in('=','<>','<','>','<=','>='):
            cop={'=':'==','<>':'!='}.get(op,op); 
            if s.isstr(a.t) and s.isstr(b.t):
                ptrs=[x for x in(a,b) if x.t.k=='ptr']
                if len(ptrs)==2: return E(f'{P(a,10)} {cop} {P(b,10)}',BO,p=9)
                if all(x.t.k=='char' or (x.t.k=='lit' and len(x.cv)==1) for x in(a,b)):
                    return E(f'{s.chv(a)} {cop} {s.chv(b)}',BO,p=9)
                for x,y in((a,b),(b,a)):
                    if y.t.k=='lit' and y.cv==b'' and op in('=','<>') and x.t.k in('sstr','astr') and x.lv: return E(f'{"!" if op=="<>" else ""}rt::empty({x.c})',BO,p=15)
                return E(f'rt::cmp({s.sv(a,n)}, {s.sv(b,n)}) {cop} 0',BO,p=9)
            if ak in('ptr','nil','proc') or bk in('ptr','nil','proc'):
                ca,cb=a.c,b.c
                if ak in('ptr','proc') and bk in('ptr','proc') and s.ctype(a.t)!=s.ctype(b.t): ca='(void*)'+P(a,15); cb='(void*)'+P(b,15); return E(f'{ca} {cop} {cb}',BO,p=9)
                return E(f'{P(a,10)} {cop} {P(b,10)}',BO,p=9)
            if ak in('bool','enum','char') and bk in('bool','enum','char'):
                if a.cv is not None and b.cv is not None:
                    v=eval(f'{int(a.cv)}{cop}{int(b.cv)}'); return E('true' if v else 'false',BO,cv=int(v))
                return E(f'{P(a,10)} {cop} {P(b,10)}',BO,p=9)
            if 'real' in(ak,bk):
                t=s.rt(a,b); x=s.flt(a,t,n); y=s.flt(b,t,n); return E(f'{P(x,10)} {cop} {P(y,10)}',BO,p=9)
            a=s.num(a,n); b=s.num(b,n)
            if a.cv is not None and b.cv is not None:
                v=eval(f'{a.cv}{cop}{b.cv}'); return E('true' if v else 'false',BO,cv=int(v))
            ca,cb=P(a,10),P(b,10)
            if (a.t.c=='u32' or b.t.c=='u32') and not (a.l and b.l):
                if a.t.c=='u32' and not a.l and a.cv is None: ca='(i64)'+P(a,15)
                if b.t.c=='u32' and not b.l and b.cv is None: cb='(i64)'+P(b,15)
            return E(f'{ca} {cop} {cb}',BO,p=9)
        if op in('and','or','xor') and ak=='bool' and bk=='bool':
            if a.cv is not None and b.cv is not None:
                v={'and':a.cv&b.cv,'or':a.cv|b.cv,'xor':a.cv^b.cv}[op]; return E('true' if v else 'false',BO,cv=v)
            if op=='and': return E(f'{P(a,5)} && {P(b,6)}',BO,p=5)
            if op=='or': return E(f'{P(a,5) if a.p!=5 else "("+a.c+")"} || {P(b,5) if b.p!=5 else "("+b.c+")"}',BO,p=4)
            return E(f'{P(a,10)} != {P(b,10)}',BO,p=9)
        if op=='+' and (s.isstr(a.t) or s.isstr(b.t)) and not (ak=='ptr' or bk=='ptr'):
            if a.cv is not None and b.cv is not None:
                f=lambda e: e.cv if isinstance(e.cv,bytes) else bytes([e.cv]); return s.kstr(f(a)+f(b))
            an='astr' in(ak,bk)
            l=[]
            for x in(a,b):
                pre='rt::cata(' if an else 'rt::cat('
                if x.c and x.c.startswith(pre) and x.p==20 and x.raw=='cat': l.append(x.c[len(pre):-1])
                else: l.append(s.sv(x,n))
            r=E(('rt::cata(' if an else 'rt::cat(')+', '.join(l)+')',AS if an else S255); r.raw='cat'; return r
        if ak=='ptr' or bk=='ptr':
            if op=='+' and bk=='int' or op=='-' and bk=='int':
                if a.t.to is None or getattr(a.t,'anyp',False): return E(f'(void*)((u8*){P(a,15)} {op} {P(b,12)})',a.t,p=15)
                return E(f'{P(a,11)} {op} {P(b,12)}',a.t,p=11)
            if op=='+' and ak=='int': return E(f'{P(b,11)} + {P(a,12)}',b.t,p=11)
            if op=='-': return E(f'(i64)({P(a,11)} - {P(b,12)})',i64,l=True,p=15)
        if op=='/':
            t=F8 if ak=='int' and bk=='int' else s.rt(a,b)
            if a.cv is not None and b.cv is not None and b.cv: return s.kreal(a.cv/b.cv)
            x=s.flt(a,t,n); y=s.flt(b,t,n)
            if y.cv: return E(f'{P(x,12)} / {P(y,13)}',t,p=12)
            return E(f'rt::fdiv({x.c}, {y.c})',t)
        if 'real' in(ak,bk):
            t=s.rt(a,b)
            if t is F4 and a.cv is not None and b.cv is not None: a.cv,b.cv=[struct.unpack('f',struct.pack('f',q))[0] for q in(a.cv,b.cv)]
            if a.cv is not None and b.cv is not None: return s.kreal({'+':a.cv+b.cv,'-':a.cv-b.cv,'*':a.cv*b.cv}[op])
            x=s.flt(a,t,n); y=s.flt(b,t,n); p=12 if op=='*' else 11
            return E(f'{P(x,p)} {op} {P(y,p+1)}',t,p=p)
        a=s.num(a,n); b=s.num(b,n)
        if a.cv is not None and b.cv is not None:
            x,y=a.cv,b.cv
            if op in('div','mod'):
                q=abs(x)//abs(y); q=-q if (x<0)!=(y<0) else q; v=q if op=='div' else x-q*y
            else: v={'+':x+y,'-':x-y,'*':x*y,'and':x&y,'or':x|y,'xor':x^y,'shl':x<<(y&63),'shr':x>>(y&63) if x>=0 else (x&0xffffffff)>>(y&31)}[op]
            return s.kint(v)
        def wide(e): return E('(i64)'+P(e,15),e.t,e.lo,e.hi,True,p=15)
        def pr(e): return wide(e) if e.t.c=='u32' and not e.l and e.cv is None else e
        if op in('+','-','*'):
            a=pr(a); b=pr(b)
            if op=='+': lo,hi=a.lo+b.lo,a.hi+b.hi
            elif op=='-': lo,hi=a.lo-b.hi,a.hi-b.lo
            else: q=[a.lo*b.lo,a.lo*b.hi,a.hi*b.lo,a.hi*b.hi]; lo,hi=min(q),max(q)
            l=a.l or b.l
            if not l and not fits32(lo,hi):
                if a.cv is None: a=wide(a)
                else: b=wide(b)
                l=True
            lo=max(lo,-(1<<63)); hi=min(hi,(1<<63)-1); p=12 if op=='*' else 11
            return E(f'{P(a,p)} {op} {P(b,p+1)}',i64,lo,hi,l,p=p)
        if op in('div','mod'):
            a=pr(a); b=pr(b); m=max(abs(a.lo),abs(a.hi)); l=a.l or b.l
            if op=='div':
                lo,hi=(-m if a.lo<0 or b.lo<0 else 0),m
                if b.cv: 
                    d=lambda x,y:int(abs(x)//abs(y))*(1 if (x<0)==(y<0) else -1); q=[d(a.lo,b.cv),d(a.hi,b.cv)]; lo,hi=min(q),max(q)
            else:
                mb=max(abs(b.lo),abs(b.hi))-1; hi=min(m,mb) if a.hi>0 else 0; lo=-min(m,mb) if a.lo<0 else 0
            co='/' if op=='div' else '%'
            if b.cv: return E(f'{P(a,12)} {co} {P(b,13)}',i64,lo,hi,l,p=12)
            return E(f'rt::{"idiv" if op=="div" else "imod"}({a.c}, {b.c})',i64,lo,hi,True)
        if op in('and','or','xor'):
            co={'and':'&','or':'|','xor':'^'}[op]; p={'and':8,'or':6,'xor':7}[op]
            same=a.t.c==b.t.c
            def isu(e): return e.lo>=0
            if same and a.t.k=='int' and a.cv is None and b.cv is None: t=[x for x in(i8,u8,i16,u16,i32,u32,i64,u64) if x.c==a.t.c][0]
            elif isu(a) and isu(b): t=s.rngt(0,max(a.hi,b.hi)) if max(a.hi,b.hi)<(1<<63) else u64; t=[x for x in(u8,u16,u32,i64,u64) if x.hi>=max(a.hi,b.hi)][0]
            else: t=i64
            a=pr(a); b=pr(b); l=a.l or b.l
            if isu(a) and isu(b): 
                lo=0; hi=min(a.hi,b.hi) if op=='and' else (1<<max(a.hi,b.hi).bit_length())-1
            elif op=='and' and (isu(a) or isu(b)): lo=0; hi=a.hi if isu(a) else b.hi
            else: m=max(a.hi,b.hi,-a.lo-1,-b.lo-1); m=(1<<m.bit_length())-1; lo,hi=-m-1,m
            return E(f'{P(a,p+1) if a.p!=p else a.c} {co} {P(b,p+1)}',t,lo,hi,l,p=p)
        if op in('shl','shr'):
            if a.t.size==8:
                # 64 bit operand (arithmetic results are 64 bit)
                if op=='shl': return E(f'rt::shl64({a.c}, {b.c})',i64,l=True)
                if a.lo>=0: return E(f'rt::shr64({a.c}, {b.c})',i64,0,a.hi>>(b.cv or 0),True)
                return E(f'rt::shr64({a.c}, {b.c})',i64,l=True)
            sg=a.lo<0 or a.cv is not None and a.t.c!='u32'
            if a.t.k=='int' and a.t.c[0]=='i' and a.cv is None: sg=True
            t=i32 if sg else u32
            if op=='shr' and a.lo>=0 and b.cv is not None and 0<=b.cv<32 and a.t.c!='u32': return E(f'{P(a,10.5)} >> {P(b,11)}',t,a.lo>>b.cv,a.hi>>b.cv,a.l,p=10)
            if op=='shl' and b.cv is not None and 0<=b.cv<32 and a.lo>=0 and (a.hi<<b.cv)<(1<<31): return E(f'{P(a,10.5)} << {P(b,11)}',t,a.lo<<b.cv,a.hi<<b.cv,a.l,p=10)
            f=f'rt::{op}{"s" if sg else "u"}({a.c}, {b.c})'
            if op=='shr' and b.cv: return E(f,t,0,((1<<32)-1)>>(b.cv&31))
            return E(f,t)
        s.e_(n,f'op {op} {a.t} {b.t}')
    def rt(s,a,b):
        z=[x.t.size for x in(a,b) if x.t.k=='real']; return F4 if max(z)==4 else F8
exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'builtins_.py')).read())
exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'emit.py')).read())
if __name__=='__main__': main()
