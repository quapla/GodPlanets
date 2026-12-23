# builtin (System unit) routines
BUILT={}
def bi(*names):
    def d(f):
        for x in names: BUILT[x]=f
        return f
    return d
def lv(s,a):
    s.markres(a); e=s.ex(a,nocall=True) if a.k=='id' else s.ex(a)
    if isinstance(e.raw,E): e=E(f'rt::as<{s.ctype(e.t)}>({e.raw.c})',e.t,lv=True)
    if not e.lv: s.e_(a,f'variable expected {e.c}')
    return e
def V_(c): return E(c,VOID)
def st32(e): return e.t.k=='int' and e.t.size<=4 and not e.l
@bi('inc','dec')
def b_inc(s,n,a,f):
    x=lv(s,a[0]); up=s.nm(n)=='inc'
    if len(a)==1:
        if x.t.k in('int','ptr') and not(x.t.k=='ptr' and x.t.to is None): return V_(('++' if up else '--')+P(x,15))
        if x.t.k=='char': return V_(('++' if up else '--')+P(x,15))
        return V_(f'rt::inc({x.c}, {1 if up else -1})')
    y=s.ex(a[1])
    if x.t.k in('int','char') or (x.t.k=='ptr' and x.t.to is not None): return V_(f'{x.c} {"+" if up else "-"}= {y.c}')
    return V_(f'rt::inc({x.c}, {"" if up else "-"}{P(y,15)})')
@bi('ord')
def b_ord(s,n,a,f):
    e=s.ex(a[0])
    if e.cv is not None: return s.kint(s.ordv(e))
    if e.t.k=='int': return e
    lo,hi=s.ordrange(e.t); return E(e.c if e.t.k=='char' else f'(int){P(e,15)}',u8 if hi<256 else i32,0,hi,p=e.p if e.t.k=='char' else 15)
@bi('chr')
def b_chr(s,n,a,f):
    e=s.ex(a[0]); return E(cchar(e.cv&255),CH,cv=e.cv&255) if e.cv is not None else E(f'(Char){P(e,15)}',CH,p=15)
@bi('length')
def b_len(s,n,a,f):
    e=s.ex(a[0])
    if e.t.k=='lit': return s.kint(len(e.cv))
    if e.t.k=='sstr': return E(f'{P(e,18)}.len' if e.lv else f'rt::length({e.c})',u8)
    if e.t.k=='array': return s.kint(e.t.hi-e.t.lo+1)
    if e.t.k=='dynarr': return E(f'{P(e,18)}.size()',i64,0,(1<<31)-1)
    return E(f'rt::length({s.sv(e,n)})',i64,0,(1<<31)-1)
@bi('copy')
def b_copy(s,n,a,f):
    e=s.ex(a[0]); an=e.t.k in('astr','ptr'); k=[s.ex(x).c for x in a[1:]]
    if len(k)<2: k.append('0x7FFFFFFF')
    return E(f'rt::{"copya" if an else "copy"}({s.sv(e,n)}, {", ".join(k)})',AS if an else S255)
@bi('pos')
def b_pos(s,n,a,f): return E(f'rt::pos({", ".join(s.sv(s.ex(x),n) for x in a[:2])}{"".join(", "+s.ex(x).c for x in a[2:])})',i32,0,(1<<31)-1)
@bi('delete')
def b_del(s,n,a,f): return V_(f'rt::del({lv(s,a[0]).c}, {s.ex(a[1]).c}, {s.ex(a[2]).c})')
@bi('insert')
def b_ins(s,n,a,f): return V_(f'rt::ins({s.sv(s.ex(a[0]),n)}, {lv(s,a[1]).c}, {s.ex(a[2]).c})')
@bi('concat')
def b_cat(s,n,a,f): r=E('rt::cat('+', '.join(s.sv(s.ex(x),n) for x in a)+')',S255); r.raw='cat'; return r
@bi('upcase')
def b_up(s,n,a,f):
    e=s.ex(a[0])
    if e.t.k=='char' or (e.t.k=='lit' and len(e.cv)==1): return E(f'rt::upcase({s.chv(e)})',CH)
    return E(f'rt::upcases({s.sv(e,n)})',S255)
@bi('sizeof')
def b_size(s,n,a,f):
    e=s.ex(a[0],nocall=True)
    if e.t.k=='sym': t=e.sym.t or S255; 
    elif e.t.k=='procsym': t=e.sym.ret
    else: t=e.t
    if t.k=='object': return E(f'(int)sizeof({s.ctype(t)})',i32,0,65535,p=15)
    z=s.size(t); r=s.kint(z); r.c=f'(int)sizeof({s.ctype(t)})' if t.k in('record','array') and t.name else str(z); r.p=15 if r.c[0]=='(' else 20; return r
@bi('abs')
def b_abs(s,n,a,f):
    e=s.ex(a[0])
    if e.t.k=='real': return E(f'rt::fabs_({e.c})',e.t) if e.cv is None else s.kreal(abs(e.cv))
    if e.cv is not None: return s.kint(abs(e.cv))
    m=max(abs(e.lo),abs(e.hi)); lo=0 if e.lo<=0<=e.hi else min(abs(e.lo),abs(e.hi))
    if e.t.size<=4 and e.t.c!='u32': return E(f'rt::abs32({e.c})',i32,lo,min(m,(1<<31)-1))
    return E(f'rt::abs64({e.c})',i64,lo,min(m,(1<<63)-1),True)
@bi('sqr')
def b_sqr(s,n,a,f):
    e=s.ex(a[0])
    if e.t.k=='real': return E(f'rt::fsqr({e.c})',e.t)
    if e.cv is not None: return s.kint(e.cv*e.cv)
    m=max(abs(e.lo),abs(e.hi))**2
    if e.t.size<=4 and e.t.c!='u32': return E(f'rt::sqr32({e.c})',i32,0 if m<(1<<31) else -(1<<31),min(m,(1<<31)-1))
    return E(f'rt::sqr64({e.c})',i64,0 if m<(1<<63) else -(1<<63),min(m,(1<<63)-1),True)
def fl1(nm,single=False):
    def b(s,n,a,f):
        e=s.ex(a[0])
        if e.cv is not None and nm=='sqrt_': return s.kreal(e.cv**0.5)
        if e.cv is not None and nm in('sin_','cos_','atan_','exp_','ln_'):   # fpc folds these while compiling
            import math; return s.kreal(dict(sin_=math.sin,cos_=math.cos,atan_=math.atan,exp_=math.exp,ln_=math.log)[nm](e.cv))
        t=F4 if single and e.t.k=='real' and e.t.size==4 else F8
        return E(f'rt::{nm}({s.flt(e,t,n).c})',t)
    return b
for k_,v_ in dict(sqrt=('sqrt_',1),sin=('sin_',0),cos=('cos_',0),arctan=('atan_',0),ln=('ln_',0),exp=('exp_',0),int=('int_',0),frac=('frac_',0)).items(): BUILT[k_]=fl1(*v_)
@bi('trunc','round')
def b_trunc(s,n,a,f):
    e=s.ex(a[0]); w=s.nm(n)
    if e.t.k=='int': return e
    if e.cv is not None and w=='trunc': return s.kint(int(e.cv))
    return E(f'rt::{w}_({s.flt(e,F8,n).c})',i64,l=True)
@bi('odd')
def b_odd(s,n,a,f): return E(f'({s.ex(a[0]).c} & 1) != 0' if s.ex(a[0]).p>9 else f'(({s.ex(a[0]).c}) & 1) != 0',BO,p=9)
@bi('succ','pred')
def b_succ(s,n,a,f):
    e=s.ex(a[0]); d=1 if s.nm(n)=='succ' else -1
    if e.t.k=='int':
        if e.cv is not None: return s.kint(e.cv+d)
        return E(f'{P(e,11)} {"+" if d>0 else "-"} 1',i64,e.lo+d,e.hi+d,e.l,p=11)
    c='Char' if e.t.k=='char' else s.ctype(e.t); 
    if e.t.k=='lit': return E(cchar(e.cv[0]+d),CH,cv=e.cv[0]+d)
    return E(f'({c})({e.c} {"+" if d>0 else "-"} 1)',e.t,cv=None if e.cv is None else e.cv+d,p=15)
@bi('high','low')
def b_high(s,n,a,f):
    e=s.ex(a[0],nocall=True); t=e.sym.t if e.t.k=='sym' else e.t; w=s.nm(n)
    if t.k=='openarr': return E(f'{e.c}.hi',i64,0,(1<<31)-1) if w=='high' else s.kint(0)
    if t.k=='dynarr': return E(f'({e.c}.size() - 1)',i64,-1,(1<<31)-1) if w=='high' else s.kint(0)
    if t.k=='array': lo,hi=t.lo,t.hi
    elif t.k=='sstr': lo,hi=0,t.n
    else:
        lo,hi=s.ordrange(t)
        if t.k=='enum': v=hi if w=='high' else lo; return E(f'({s.ctype(t)}){v}',t,cv=v,p=15)
    return s.kint(hi if w=='high' else lo)
@bi('hi','lo')
def b_hi(s,n,a,f):
    e=s.ex(a[0]); w=s.nm(n); z=e.t.size
    if z<=2: return E(f'(u8)({e.c}{" >> 8" if w=="hi" and z==2 else ""})' if e.p>=11 else f'(u8)(({e.c}){" >> 8" if w=="hi" else ""})',u8,p=15) if not(w=='hi' and z==1) else E(f'(u8)({P(e,15)} >> 4)',u8,p=15)
    if z==4: return E(f'(u16)({P(e,15)}{" >> 16" if w=="hi" else ""})',u16,p=15)
    return E(f'(u32)({P(e,15)}{" >> 32" if w=="hi" else ""})',u32,p=15)
@bi('swap')
def b_swap(s,n,a,f): return E(f'rt::swap16({s.ex(a[0]).c})',u16)
@bi('random')
def b_rnd(s,n,a,f):
    if not a: return E('rt::random()',F8)
    e=s.ex(a[0]); 
    if e.t.size==8: return E(f'rt::random64({e.c})',i64,l=True)
    return E(f'rt::random32({e.c})',i32,min(e.lo,0),max(e.hi-1,0) if e.hi<(1<<31) else (1<<31)-1)
@bi('randomize')
def b_rz(s,n,a,f): return V_('rt::randomize()')
def lim(s,x,n):
    """byte count for writing into variable x: a local variable of the original may be overrun there (into its stack
    neighbours); here the count is limited to the variable, reported as a warning if the constant count is too large"""
    e=s.ex(x); c=s.ex(n)
    if x.k!='id' or e.sym is None or e.sym.k!='local' or e.t.k in('ptr','untyped','openarr','dynarr','object'): return c.c
    z=s.size(e.t)
    if c.cv is not None:
        if c.cv<=z: return c.c
        s.warn.append(f'{s.u.name}:{getattr(x,"file","")}:{x.line}: {c.cv} bytes into {x.v} ({z} bytes)'); return str(z)
    return f'rt::lim({c.c}, {z})'
@bi('move')
def b_move(s,n,a,f): return V_(f'rt::move({s.uarg(a[0])}, {s.uarg(a[1])}, {lim(s,a[1],a[2])})')
@bi('fillchar')
def b_fill(s,n,a,f):
    v=s.ex(a[2]); return V_(f'rt::fill({s.uarg(a[0])}, {lim(s,a[0],a[1])}, {s.chv(v) if v.t.k=="lit" else "(int)"+P(v,15)})')
@bi('fillword')
def b_fillw(s,n,a,f): return V_(f'rt::fillw({s.uarg(a[0])}, {s.ex(a[1]).c}, {s.ex(a[2]).c})')
@bi('comparebyte')
def b_cb(s,n,a,f): return E(f'rt::cmpbyte({s.uarg(a[0])}, {s.uarg(a[1])}, {s.ex(a[2]).c})',i64,l=True)
@bi('getmem')
def b_gm(s,n,a,f):
    x=lv(s,a[0]); return V_(f'rt::getmem({x.c}, {s.ex(a[1]).c})')
@bi('freemem')
def b_fm(s,n,a,f): 
    e=s.ex(a[0]); return V_(f'rt::freemem((void*){P(e,15)})')
@bi('new')
def b_new(s,n,a,f):
    e=s.ex(a[0])
    if e.t.k=='sym': t=e.sym.t
    else: t=e.t
    if len(a)==1: return V_(f'rt::new_({e.c})') if e.t.k!='sym' else E(f'rt::newp<{s.ctype(t.to)}>()',t)
    c=a[1]; m=c.f.v if c.k=='apply' else c.v; b=t.to; y=None; o=b
    while o is not None and m.lower() not in o.methods: o=o.base
    y=o.methods[m.lower()]; cl=s.call(y,c.args if c.k=='apply' else [],n,'o_->').c
    r=f'rt::newo<{s.ctype(b)}>([&](auto* o_) {{ {cl}; }})'
    return E(r,t) if e.t.k=='sym' else V_(f'{e.c} = {r}')
@bi('dispose')
def b_disp(s,n,a,f):
    e=s.ex(a[0])
    if len(a)==1: return V_(f'rt::freemem((void*){P(e,15)})')
    c=a[1]; m=c.f.v if c.k=='apply' else c.v; o=e.t.to
    while m.lower() not in o.methods: o=o.base
    return V_(f'rt::delo({e.c}, [&](auto* o_) {{ {s.call(o.methods[m.lower()],[],n,"o_->").c}; }})')
@bi('assigned')
def b_asg(s,n,a,f): e=s.ex(a[0],nocall=True); return E(f'{P(e,10)} != nullptr',BO,p=9)
@bi('exit')
def b_exit(s,n,a,f):
    if a: r=s.fromsym(s.fn.result,n); return V_(f'{{ {s.asg(r,s.ex(a[0]),n)}; return {r.c}; }}')
    return V_('return'+(' '+s.symc(s.fn.result) if s.fn and s.fn.result else ''))
@bi('break')
def b_brk(s,n,a,f):
    L=s.loops[-1]
    if L['sw']: L['lab']=L['lab'] or s.newlab(); return V_('goto '+L['lab'])
    return V_('break')
@bi('continue')
def b_cont(s,n,a,f): return V_('continue')
@bi('halt','runerror')
def b_halt(s,n,a,f): return V_(f'rt::{s.nm(n)}({s.ex(a[0]).c if a else "0"})')
@bi('ioresult')
def b_ior(s,n,a,f): return E('rt::ioresult()',u16,0,65535)
def simple(nm,ret,spec):
    def b(s,n,a,f):
        r=[]
        for c,x in zip(spec,a):
            if c=='v': r.append(lv(s,x).c)
            elif c=='s': r.append(s.sv(s.ex(x),n))
            elif c=='i': r.append(s.ex(x).c)
            elif c=='u': r.append(s.uarg(x))
        return E(f'rt::{nm}({", ".join(r)})',ret,l=ret.k=='int' and ret.size==8)
    return b
for k_,v_ in dict(assign=('assign',VOID,'vs'),reset=('reset',VOID,'vi'),rewrite=('rewrite',VOID,'vi'),append=('append',VOID,'v'),close=('close',VOID,'v'),erase=('erase',VOID,'v'),rename=('rename',VOID,'vs'),
  seek=('seek',VOID,'vi'),filepos=('filepos',i64,'v'),filesize=('filesize',i64,'v'),seekeof=('seekeof',BO,'v'),truncate=('truncate',VOID,'v'),flush=('flush',VOID,'v'),
  paramcount=('paramcount',i32,''),paramstr=('paramstr',S255,'i'),chdir=('chdir',VOID,'s'),mkdir=('mkdir',VOID,'s'),rmdir=('rmdir',VOID,'s'),getdir=('getdir',VOID,'iv'),
  blockread=('blockread',VOID,'vuiv'),blockwrite=('blockwrite',VOID,'vuiv'),settextbuf=('settextbuf',VOID,'vu'),include=('incl',VOID,'vi'),exclude=('excl',VOID,'vi'),strlen=('strlen_',i64,'i'),setlength=('setlength',VOID,'vi')).items(): BUILT[k_]=simple(*v_)
for k_ in('assign','reset','rewrite','append','close','erase','rename','seek','truncate','chdir','mkdir','rmdir','blockread','blockwrite'): BUILT[k_].io=True
@bi('eof','eoln')
def b_eof(s,n,a,f): return E(f'rt::{s.nm(n)}({lv(s,a[0]).c if a else "rt::Input"})',BO)
@bi('ofs')
def b_ofs(s,n,a,f): return E(f'(i64){s.uarg(a[0])}',i64,l=True,p=15)
@bi('addr')
def b_addr(s,n,a,f): return s.ex(N('addr',n.line,a=a[0]))
@bi('compress_dummy')
def b_dummy(s,n,a,f): return V_('')
def fmt_(s,a,fm,n):
    e=s.ex(a); w=''.join(', '+s.ex(x).c for x in fm); k=e.t.k
    if k=='int': return f'rt::fi({e.c}{w})'
    if k=='char': return f'rt::fc({e.c}{w})'
    if k=='bool': return f'rt::fb({e.c}{w})'
    if k=='real': return f'rt::fr{"s" if e.t.size==4 else ""}({e.c}{w})'
    if k=='enum': return f'rt::fi((int){P(e,15)}{w})'
    return f'rt::fs({s.sv(e,n)}{w})'
@bi('write','writeln')
def b_wr(s,n,a,f):
    w=s.nm(n); dst='rt::Output'
    if a:
        e=s.ex(a[0])
        if e.t.k=='text': dst=e.c; a=a[1:]; f=f[1:]
        elif e.t.k=='file': return V_('; '.join(f'rt::writet({e.c}, {s.conv(s.ex(x),e.t.of,n)})' for x in a[1:]))
    if w=='writeln' and not a: return V_(f'rt::writeln({dst})')
    return V_(f'rt::{w}({dst}, {{{", ".join(fmt_(s,x,y,n) for x,y in zip(a,f))}}})')
b_wr.io=True
@bi('read','readln')
def b_rd(s,n,a,f):
    w=s.nm(n); src='rt::Input'
    if a:
        e=s.ex(a[0])
        if e.t.k=='text': src=e.c; a=a[1:]
        elif e.t.k=='file': return V_('; '.join(f'rt::readt({e.c}, {lv(s,x).c})' for x in a[1:]))
    r=[]
    for x in a:
        e=lv(s,x); r.append(f'rt::rd{"c" if e.t.k=="char" else ""}({src}, {e.c})')
    if w=='readln': r.append(f'rt::readln({src})')
    return V_('; '.join(r))
b_rd.io=True
@bi('str')
def b_str(s,n,a,f):
    d=lv(s,a[1]); return V_(f'rt::str({fmt_(s,a[0],f[0],n)}, {d.c})')
@bi('val')
def b_val(s,n,a,f):
    v=lv(s,a[1]); 
    if len(a)<3: return V_(f'rt::val({s.sv(s.ex(a[0]),n)}, {v.c})')
    return V_(f'rt::val({s.sv(s.ex(a[0]),n)}, {v.c}, {lv(s,a[2]).c})')

@bi('lowercase')
def b_low(s,n,a,f):
    e=s.ex(a[0])
    if e.t.k=='char': return E(f'rt::lowcase({e.c})',CH)
    return E(f'rt::lowers({s.sv(s.ex(a[0]),n)})',S255)
@bi('format')
def b_format(s,n,a,f):
    return E(f'rt::format({s.sv(s.ex(a[0]),n)}, {{{", ".join(fmt_(s,x,[],n) for x,_ in a[1].items)}}})',AS)
