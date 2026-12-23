class Fn:
    def __init__(s,sym,parent): s.sym=sym; s.parent=parent; s.frame=s; s.hasnest=False; s.result=None
class WScope(Scope):
    def __init__(s,up,base,t): super().__init__(up); s.base=base; s.t=t
    def __contains__(s,l):
        t=s.t
        while t is not None:
            if l in t.fields or (t.k=='object' and l in t.methods): return True
            t=getattr(t,'base',None)
        return False
    def __getitem__(s,l):
        t=s.t
        while t is not None:
            if l in t.fields: c,ft,_=t.fields[l]; return Sym('field',l,base=s.base,c=c,t=ft)
            if t.k=='object' and l in t.methods:
                y=t.methods[l]; z=Sym('proc',y.name); z.__dict__.update(y.__dict__); z.base=s.base; z.orig=y; return z
            t=getattr(t,'base',None)
def dec(b):
    try: return b.decode('utf8')
    except UnicodeDecodeError: return b.decode('cp437')
def _m(f): setattr(Trans,f.__name__,f); return f
@_m
def nm(s,n):
    f=n.f if n.k=='apply' else n
    if f.k not in('fld','id'): return ''
    return (f.f if f.k=='fld' else f.v).lower()
@_m
def markres(s,n):
    while n.k in('fld','idx','paren'): n=n.a
    if n.k=='id': n.isres=True
    if n.k=='apply' and n.f.k=='id' and len(n.args)==1:
        y=s.lookup(n.f.v)
        if y and y.k=='type': s.markres(n.args[0])
@_m
def uarg(s,a):
    s.markres(a); e=s.ex(a)
    if e.t.k=='lit': return cstr(e.cv)
    if not e.lv and e.t.k!='untyped' and not isinstance(e.raw,E): return f'&rt::tmp({e.c})'
    c=s.addr(e,a); return c if e.t.k!='untyped' or e.p>=15 else f'({c})'
@_m
def need(s,l):
    if s.fwd and l in s.fwd:
        it=s.fwd[l]
        if it in s.active: s.e_(it,'recursive type '+l)
        s.defit(it)
@_m
def defit(s,it):
    l=it.name.lower()
    if l not in s.fwd: return
    s.active.append(it); y=s.sc.get(l); pre=y.t if y and y.k=='type' and it.type.k in('record','object') else None
    sf=s.fwd
    t=s.mkt(it.type,it.name,pre)
    s.active.pop(); del s.fwd[l]
    if y is None or pre is None:
        s.sc[l]=Sym('type',it.name,t=t,unit=s.u)
        if t.k not in('record','object','enum') or t.name and it.type.k=='name':
            c=s.ctype(t); nm=s.tname(it.name); s.tyout.append(f'using {nm.split("::")[-1]} = {c if t.k!="proc" or t.name else s.fsig(t)};')
            if t.k in('array','set','proc','file') and not t.name and it.type.k!='name' and t is not FILE: t.name=nm
@_m
def dotypes(s,g):
    s.fwd={i.name.lower():i for i in g.items}; s.active=[]
    for i in g.items:
        if i.type.k in('record','object'):
            t=T('record',fields={},order=[]) if i.type.k=='record' else T('object',fields={},methods={},base=None,size=0)
            t.name=s.tname(i.name); s.sc[i.name.lower()]=Sym('type',i.name,t=t,unit=s.u)
        else: s.sc.pop(i.name.lower(),None)
    for i in g.items: s.defit(i)
    s.fwd=None
@_m
def init(s,n,t):
    """typed constant initialiser -> C++"""
    if n.k=='paren' and t.k in('array','record'): n=N('arrinit',n.line,items=[n.a]); n.file=''
    if n.k=='arrinit':
        if t.k=='set' or t.k!='array': 
            if len(n.items)==1: return s.init(n.items[0],t)
            s.e_(n,'arrinit')
        if len(n.items)!=t.hi-t.lo+1: s.e_(n,f'array init {len(n.items)} for {t.lo}..{t.hi}')
        x=[s.init(i,t.of) for i in n.items]; o='{{'; w=0
        for i,y in enumerate(x):
            if i: o+=', '; w+=2
            if w+len(y)>150: o+='\n        '; w=0
            o+=y; w+=len(y)
        return o+'}}'
    if n.k=='recinit':
        o=[]
        for f,v in n.f: c,ft,_=t.fields[f.lower()]; o.append(f'.{c} = {s.init(v,ft)}')
        return '{'+', '.join(o)+'}'
    if t.k=='array' and t.of.k!='char':
        e=s.ex(n)
        if e.t.k=='lit' and t.of.k=='array': s.e_(n,'init')
        return s.conv(e,t,n)
    e=s.ex(n,nocall=t.k in('proc','ptr'))
    if e.t.k=='procsym':
        if t.k=='proc': return s.addrproc(e.sym,t,n)
        return '(void*)&'+s.procref(e.sym)
    if t.k=='sstr': return f'rt::PStr<{t.n}>({s.sv(e,n)})' if not(e.t.k=='lit' and e.cv==b'') else '{}'
    if t.k=='int' and e.t.k=='int' and e.cv is not None and not(t.lo<=e.cv<=t.hi): return f'({t.c})({e.c})'
    return s.conv(e,t,n)
@_m
def newlab(s): s.nlab+=1; return f'brk{s.nlab}'
@_m
def asg(s,l,r,n):
    t=l.t
    if isinstance(l.raw,E): l=E(f'rt::as<{s.ctype(t)}>({l.raw.c})',t,lv=True)
    if not l.lv: s.e_(n,f'assign to {l.c}')
    if t.k=='sstr':
        if r.t.k=='lit' and r.cv==b'': return f'{P(l,18)}.len = 0'
        return f'rt::sassign({l.c}, {s.sv(r,n)})'
    if t.k=='astr': return f'{l.c} = {s.sv(r,n)}' if r.t.k!='astr' else f'{l.c} = {r.c}'
    if t.k=='array' and t.of.k=='char' and r.t.k in('lit','sstr','astr','char'): return f'rt::cassign({l.c}, {s.sv(r,n)})'
    c=s.conv(r,t,n)
    if t.k=='int' and r.cv is not None and r.t.k=='int' and not t.lo<=r.cv<=t.hi: c=f'({t.c}){P(r,15)}'
    return f'{l.c} = {c}'
@_m
def out_(s,x): s.body.append('  '*s.ind+x)
@_m
def comm(s,cm):
    for b in cm or []:
        t=dec(b)
        ls=[x.strip() for x in t.replace('\r','').split('\n')]
        for x in ls:
            if x: s.out_('// '+x.rstrip('\\'))
@_m
def stmts(s,l):
    for x in l: s.st(x)
@_m
def blk(s,n):
    """statement as the body of a control structure"""
    s.ind+=1
    if n.k=='block': s.comm(n.cm); s.stmts(n.b)
    else: s.st(n)
    s.ind-=1
@_m
def st(s,n):
    k=n.k
    if k!='asm' and getattr(n,'cm',None): s.comm(n.cm); n.cm=None
    if k=='empty': s.out_(';'); return
    if k=='block': s.out_('{'); s.blk(n); s.out_('}'); return
    if k=='assign':
        s.markres(n.l); l=s.ex(n.l,nocall=True)
        if l.t.k=='procsym': s.e_(n,'assign to proc '+l.sym.name)
        if l.t.k=='proc':
            r=s.ex(n.r,nocall=True)
            if r.t.k=='procsym':
                if r.sym.ret is l.t: r=s.call(r.sym,[],n)
                else: s.out_(f'{l.c} = {s.addrproc(r.sym,l.t,n)};'); return
        else: r=s.ex(n.r)
        s.out_(s.asg(l,r,n)+';'); return
    if k=='call':
        e=s.ex(n.e); c=e.c
        if e.t.k=='procsym': c=s.call(e.sym,[],n).c
        elif e.t.k=='proc': c=P(e,18)+'()'
        if e.lv and e.t.k!='proc': s.e_(n,'statement '+c)
        s.out_(c+';' if not c.endswith('}') or not c.startswith('{') else c)
        b=n.e
        if n.io:
            q=s.nm(b) if b.k in('apply','id','fld') else ''
            if q in BUILT and getattr(BUILT[q],'io',False) and not(s.lookup(q)): s.out_('rt::iochk();')
        return
    if k=='if':
        e=s.ex(n.c); s.out_(f'if ({s.conv(e,BO,n)}) {{'); s.blk(n.a); b=n.b
        while b is not None:
            if b.k=='if' and not b.cm:
                e=s.ex(b.c); s.out_(f'}} else if ({s.conv(e,BO,b)}) {{'); s.blk(b.a); b=b.b
            else: s.out_('} else {'); s.blk(b); b=None
        s.out_('}'); return
    if k in('while','repeat','for'):
        s.loops.append({'sw':0,'lab':None})
        if k=='while': s.out_(f'while ({s.conv(s.ex(n.c),BO,n)}) {{'); s.blk(n.b); s.out_('}')
        elif k=='repeat':
            s.out_('do {'); s.ind+=1; s.stmts(n.b); s.ind-=1; e=s.ex(n.c)
            s.out_(f'}} while ({"true" if e.cv==0 else "!"+P(e,15)});')
        else:
            v=s.ex(n.v); a=s.ex(n.lo); b=s.ex(n.hi); s.nfor+=1
            f=lambda e: e.c if e.t.k!='lit' else cchar(e.cv[0])
            s.out_(f'for (rt::{"Down" if n.down else "Up"} f{s.nfor}({v.c}, {f(a)}, {f(b)}); f{s.nfor}.go; f{s.nfor}.next()) {{'); s.blk(n.b); s.out_('}')
        L=s.loops.pop()
        if L['lab']: s.out_(L['lab']+':;')
        return
    if k=='with':
        s.out_('{'); s.ind+=1; sv=s.sc
        for x in n.e:
            e=s.ex(x); t=e.t
            if t.k not in('record','object'): s.e_(n,f'with {t} {e.c}')
            if re.fullmatch(r'\w+',e.c) and e.lv: s.sc=WScope(s.sc,e.c+'.',t); continue
            s.nw+=1; w=f'w{s.nw}'; s.out_(f'{"const auto&" if not e.lv else "auto&"} {w} = {e.c};'); s.sc=WScope(s.sc,w+'.',t)
        if n.b.k=='block': s.comm(n.b.cm); s.stmts(n.b.b)
        else: s.st(n.b)
        s.sc=sv; s.ind-=1; s.out_('}'); return
    if k=='case':
        e=s.ex(n.e); f=lambda a:(cchar(a.cv[0]) if a.t.k=='lit' else a.c)
        s.out_(f'switch ({e.c}) {{')
        if s.loops: s.loops[-1]['sw']+=1
        for ls,b,cm in n.arms:
            s.comm(cm); b.cm=None if b.k!='block' else b.cm
            c=[]
            for a,z in ls:
                x=s.const(a)
                if e.t.k=='int' and x.t.k=='int' and not(e.lo<=x.cv<=e.hi): s.warn.append(f'case label {x.cv} out of range {s.u.name}:{n.line}')
                c.append(f'case {f(x)}'+(f' ... {f(s.const(z))}' if z is not None else '')+':')
            s.out_(' '.join(c)+' {'); s.blk(b); s.ind+=1; s.out_('break;'); s.ind-=1; s.out_('}')
        if n.els is not None: s.out_('default: {'); s.ind+=1; s.stmts(n.els); s.out_('break;'); s.ind-=1; s.out_('}')
        if s.loops: s.loops[-1]['sw']-=1
        s.out_('}'); return
    if k=='goto': s.out_(f'goto L_{n.l.lower()};'); return
    if k=='label': s.out_(f'L_{n.l.lower()}:;'); s.st(n.s); return
    if k=='asm': s.errs.append(f'{s.u.name}:{n.line}: asm'); s.out_('rt::unported_asm();'); return
    if k=='try':
        if n.fin is not None: s.e_(n,'try finally')
        s.out_('try {'); s.ind+=1; s.stmts(n.b); s.ind-=1; s.out_('} catch (rt::Exc&) {'); s.ind+=1; s.stmts(n.exc); s.ind-=1; s.out_('}'); return
    s.e_(n,'stmt '+k)
@_m
def usescope(s,names,sc):
    for x in names:
        l=x.lower()
        if l in('windows','ptc','ptcwrapper','mmsystem','crt') and l not in s.srcs: continue
        if l not in s.srcs: s.errs.append(f'unit {x} missing (in {s.u.name})'); continue
        u=s.load(l); n=Scope(sc); n.update(u.scope); sc=n
        sc[l]=Sym('unit',x,u=u) if l not in u.scope else sc[l]
        s.unitsyms[l]=u
    return sc
@_m
def load(s,l):
    if l in s.units: return s.units[l]
    path,flags=s.srcs[l]; p=Parser(path,s.defs|set(flags.get('defs',[])),s.incs); a=p.unit()
    sv=(s.u,getattr(s,'sc',None),s.fn,s.mode,getattr(s,'tyout',None),getattr(s,'fwd',None),getattr(s,'fwdst',None))
    u=Unit(); u.name=a.name; u.l=l; u.ns='u'+a.name; u.ast=a; u.tnames=set(); u.scope=Scope(); u.mode='tp' if (flags.get('mode') or p.st['mode'])=='tp' or 'mode' not in flags and p.st['mode']=='tp' and not flags.get('fpc') else 'objfpc'
    u.stub=flags.get('stub',False); u.uses1=[x.lower() for x in a.uses1 if x.lower() in s.srcs]; u.uses2=[x.lower() for x in a.uses2 if x.lower() in s.srcs]; u.src=path
    s.units[l]=u; s.u=u; s.unitsyms=getattr(s,'unitsyms',{})
    base=Scope(s.g); base['system']=Sym('unit','System',u=None)
    s.u=u; sc=s.usescope(a.uses1,base); s.u=u; s.mode=u.mode; s.fn=None
    u.scope.up=sc; s.sc=u.scope; s.sc[l]=Sym('unit',a.name,u=u); s.fwd=None
    s.tyout=[]; s.fwdst=[]; u.hc=[]; u.vars={'v':[],'c':[]}; u.protos=[]
    s.decls_(a.intf,'v','c',u.hc,u.protos)
    del s.sc[l]; u.hty=s.tyout; u.hfwd=s.fwdst; u.isc=sc
    s.u,s.sc,s.fn,s.mode,s.tyout,s.fwd,s.fwdst=sv
    return u
@_m
def decls_(s,ds,vk,ck,consts,protos):
    u=s.u
    for d in ds:
        if d.k=='types': s.dotypes(d)
        elif d.k=='const':
            if d.type is None: s.defconst(d,consts,u.ns+'::')
            else: s.defvar(d,ck,d.val)
        elif d.k=='var': s.defvar(d,vk,d.init)
        elif d.k=='proc' and d.cls is None:
            l=d.name.lower(); y=s.sc.get(l) if l in s.sc else None
            if y and y.k=='proc' and y.unit is u and y.node.body is None:
                if d.body: 
                    if d.params: y.params=s.mkparams(d.params)
                    y.node=d
                continue
            c=cn(d.name)
            if l in u.scope and u.scope[l].k!='proc': pass
            y=Sym('proc',d.name,params=s.mkparams(d.params),ret=s.mkt(d.ret) if d.ret else None,c=c,unit=u,nested=False,node=d); s.sc[l]=y
            protos.append((y,f'{s.ctype(y.ret) if y.ret else "void"} {c}({", ".join(s.pdecl(p) for p in y.params)});'))
@_m
def defconst(s,d,consts,pre,ind=''):
    e=s.const(d.val); l=d.name.lower(); t=e.t; c=cn(d.name)
    v=e.cv; y=Sym('const',d.name,t=t,v=v,c=pre+c); s.sc[l]=y
    if t.k=='int': consts.append(f'constexpr {"int" if fits32(v,v) else "i64"} {c} = {cint(v) if "sizeof" in e.c else e.c};')
    elif t.k=='real': consts.append(f'constexpr {t.c} {c} = {e.c};')
    elif t.k=='lit': consts.append(f'constexpr rt::SV {c} = {s.sv(e)};')
    elif t.k=='bool': consts.append(f'constexpr Bool {c} = {e.c};')
    elif t.k=='char': consts.append(f'constexpr Char {c} = {e.c};')
    else: y.c=e.c
@_m
def defvar(s,d,kind,init):
    t=s.mkt(d.type,d.name); l=d.name.lower()
    if d.k=='var' and d.abs is not None:
        n=d.abs; sc=s.sc; fn=s.fn
        def ab():
            o=s.sc; s.sc=sc
            try: return s.ex(n)
            finally: s.sc=o
        s.sc[l]=Sym('var',d.name,t=t,c=cn(d.name),unit=s.u,abs=ab); return None
    y=Sym('var',d.name,t=t,c=cn(d.name),unit=s.u,st=kind)
    s.u.vars.setdefault(kind,[]).append((y,t,init,s.sc,d)); s.sc[l]=y; return y
@_m
def emitvars(s,kind,sn,o):
    L=s.u.vars.get(kind) or []
    if not L: return False
    o.append(f'#pragma pack(push,1)\nstruct {sn} {{')
    sv=s.sc
    for y,t,init,sc,d in L:
        s.sc=sc; i=' = '+s.init(init,t).replace(f'{s.u.ns}::{kind}.','') if init is not None else ''
        o.append(f'  {s.ctype(t)} {y.c}{i};')
    s.sc=sv; o.append('};\n#pragma pack(pop)'); return True
@_m
def fnhead(s,y,name=None): return f'{s.ctype(y.ret) if y.ret else "void"} {name or y.c}({", ".join(s.pdecl(p) for p in y.params)})'
@_m
def func(s,y,d,parent):
    """emit procedure d (symbol y); nested ones become members of the frame structure of the parent"""
    f=Fn(y,parent); svf,svs,svl=s.fn,s.sc,s.loops; s.fn=f; s.loops=[]; line0=len(s.body)
    f.hasnest=any(x.k=='proc' and x.body for x in d.decls)
    cls=getattr(y,'cls',None)
    if cls: s.sc=WScope(s.sc,'',cls)
    s.sc=Scope(s.sc)
    if cls: s.sc['self']=Sym('var','self',t=cls,c='(*this)',unit=None)
    f.home=parent
    for p in y.params: s.sc[p.name.lower()]=Sym('param',p.name,t=p.t,c=p.c,frame=f)
    if y.ret:
        f.result=Sym('result',y.name,t=y.ret,c=cn(y.name)+'_r',frame=f)
        if s.mode!='tp' and 'result' not in s.sc: s.sc['result']=f.result
    s.comm(d.cm); shname=f'{y.c}_F'
    consts=[]; vars_=[]; nest=[]; lk=f'{y.c}_'
    for x in d.decls:
        if x.k=='types': s.dotypes(x)
        elif x.k=='const' and x.type is None: s.defconst(x,consts,'')
        elif x.k=='const':
            z=s.defvar(x,'pc',x.val); z.c=s.u.lname(lk+x.name)
        elif x.k=='var':
            if x.abs is not None: s.defvar(x,'pv',None)
            else:
                t=s.mkt(x.type,y.name+'_'+x.name); z=Sym('local',x.name,t=t,c=cn(x.name),frame=f); s.sc[x.name.lower()]=z; vars_.append((z,x))
        elif x.k=='proc':
            l=x.name.lower(); o=s.sc.get(l)
            if o and o.k=='proc' and o.nested and o.home is f: 
                if x.body: o.node=x; nest.append(o)
                continue
            z=Sym('proc',x.name,params=s.mkparams(x.params),ret=s.mkt(x.ret) if x.ret else None,c=cn(x.name),unit=s.u,nested=True,home=f,node=x); s.sc[l]=z
            if x.body: nest.append(z)
            z.scope=None
    # nested procedures must see only what was declared before them; names declared later are rare enough to be reported by the C++ compiler
    def vdecl(z,x,st):
        t=z.t; c=s.ctype(t)
        i=' = '+s.init(x.init,t) if x.init is not None else ''
        s.out_(f'{c} {z.c}{i};')
    ns='' if parent or cls else ''
    head=s.fnhead(y,(cls.name.split('::')[-1]+'::' if cls else '')+y.c)
    if f.hasnest:
        s.out_(f'struct {shname} {{' if not parent else f'struct {shname} {{'); s.ind+=1
        inits=[]
        if parent: s.out_(f'{s.framename(parent)}& up;'); inits.append('*this')
        if cls: s.e_(d,'nested in method')
        for p in y.params:
            t=p.t; ct='void*' if t.k=='untyped' else s.ctype(t)
            if p.mode=='var' and t.k not in('untyped','openarr'): ct+='&'
            elif p.mode=='const' and t.k in('sstr','astr','record','array','object','set'): ct='const '+ct+'&'
            s.out_(f'{ct} {p.c};'); inits.append(p.c)
        for z,x in vars_: vdecl(z,x,1)
        if y.ret: s.out_(f'{s.ctype(y.ret)} {f.result.c};')
        for c in consts: s.out_('static '+c)
        for z in nest: s.func(z,z.node,f)
        s.out_(f'{s.ctype(y.ret) if y.ret else "void"} run() {{')
        s.ind+=1; s.stbody(d); s.ind-=1; s.out_('}'); s.ind-=1; s.out_('};')
        s.out_(head+' {'); s.ind+=1; s.out_(f'{shname} f_{{{", ".join(inits)}}};'); s.out_('return f_.run();' if y.ret else 'f_.run();'); s.ind-=1; s.out_('}')
    else:
        s.out_(head+' {'); s.ind+=1
        for c in consts: s.out_(c)
        for z,x in vars_: vdecl(z,x,0)
        if y.ret: s.out_(f'{s.ctype(y.ret)} {f.result.c};')
        s.stbody(d); s.ind-=1; s.out_('}')
    s.matrix.append((s.u.name,(parent.sym.name+'.' if parent else (cls.name.split('::')[-1]+'.' if cls else ''))+y.name,d.file,d.line,f'{s.u.name}.cpp',s.u.lineoff+line0+1))
    s.fn,s.sc,s.loops=svf,svs,svl
@_m
def framename(s,f):
    return f'{f.sym.c}_F'
@_m
def stbody(s,d):
    if d.body.k=='asm': s.errs.append(f'{s.u.name}:{d.line}: asm body'); s.out_('rt::unported_asm();')
    else: s.stmts(d.body.b)
    if s.fn.result: s.out_(f'return {s.fn.result.c};')
@_m
def impl(s,l):
    u=s.units[l]; a=u.ast; s.u=u; s.mode=u.mode; s.fn=None; s.fwd=None
    s.sc=Scope(s.usescope(a.uses2,u.isc)); s.sc.update(u.scope); s.u=u; s.mode=u.mode; s.sc[l]=Sym('unit',a.name,u=u); u.isc2=s.sc
    s.tyout=[]; s.fwdst=[]; consts=[]; protos=[]; s.body=[]; s.ind=0; s.loops=[]; s.nlab=s.nfor=s.nw=0
    lnames=set()
    def lname(x):
        b=x; i=0
        while b.lower() in lnames: i+=1; b=f'{x}{i}'
        lnames.add(b.lower()); return b
    u.lname=lname; u.lineoff=0
    s.decls_(a.impl,'pv','pc',consts,protos)
    for d in a.impl:
        if d.k=='proc' and d.body:
            try:
                if d.cls: y=s.sc.find(d.cls.lower()).t.methods[d.name.lower()]; 
                else: y=s.sc[d.name.lower()]
                if y.node is d or d.cls: s.body.append(''); s.func(y,d,None)
            except PErr as e: s.errs.append(str(e)); s.fn=None; s.sc=u.isc2; s.ind=0
    for b,nm in((a.init,'init_'),(a.fini,'fini_')):
        s.body.append(''); s.out_(f'void {nm}() {{'); s.ind=1
        if b is not None:
            try: s.stmts(b.b)
            except PErr as e: s.errs.append(str(e))
        s.ind=0; s.out_('}')
    o=[]
    pc=s.tail(o,consts,protos)
    return o
@_m
def tail(s,o,consts,protos):
    u=s.u
    o+=['struct '+x+';' for x in s.fwdst]+consts+s.tyout+['static '+p if False else p for y,p in protos]
    ex=[]
    for k,n in(('pv','PV'),('pc','PC')):
        q=[]
        try:
            if s.emitvars(k,n,q): o+=q; o.append(f'static {n} {k};'); ex.append(k)
        except PErr as e: s.errs.append(str(e))
    u.ex=ex; o+=s.body
@_m
def header(s,u):
    s.u=u; s.mode=u.mode; s.sc=u.scope; s.fn=None; s.tyout=[]; s.fwdst=[]; s.fwd=None
    o=[f'// GENERATED by tools/pas2cpp from {u.src.split("/src/",1)[-1]} - do not edit by hand.']+['// '+x.strip() for b in u.ast.cm for x in dec(b).split('\n') if x.strip()]+['#pragma once','#include "rt.h"']+[f'#include "{s.units[x].name}.h"' for x in u.uses1]+['namespace GodPlanet {','namespace '+u.ns+' {']
    u.exh=[]
    body=['struct '+x+';' for x in u.hfwd]+u.hc+u.hty+[p for y,p in u.protos]
    for k,n in(('v','V_'),('c','C_')):
        q=[]
        try:
            if s.emitvars(k,n,q): body+=q; body.append(f'extern {n} {k};'); u.exh.append((k,n))
        except PErr as e: s.errs.append(str(e))
    return o+body+['void init_(); void fini_(); void reset_();','}}']
def main():
    import json
    cfg=json.load(open(sys.argv[1])); out=cfg['out']; os.makedirs(out,exist_ok=True)
    import pasparse
    pasparse.PATCH.update({k:[(a.encode('latin1'),b.encode('latin1')) for a,b in v] for k,v in cfg.get('patches',{}).items()})
    srcs={}
    for x in cfg['units']: srcs[x['name'].lower()]=(x['src'],x)
    t=Trans(srcs,set(cfg['defs']),cfg['incs'],out); mainu=cfg['main'].lower()
    t.fwd=None
    try: t.load(mainu)
    except PErr as e: print('FATAL',e); sys.exit(1)
    order=[]; seen=set(); done=set(); q=[mainu]
    def visit(l):
        if l in seen: return
        seen.add(l); u=t.load(l)
        for x in u.uses1: visit(x)
        for x in u.uses2: visit(x)
        order.append(l)
    visit(mainu)
    for l in list(order):
        u=t.units[l]
        if u.stub: 
            u.impl_=None
        else:
            try: u.impl_=t.impl(l)
            except PErr as e: t.errs.append(str(e)); u.impl_=None
    for l in srcs:
        if srcs[l][1].get('stub') and l not in order: open(f'{out}/{t.load(l).name}.h','w').write('\n'.join(t.header(t.units[l]))+'\n')
    for l in order:
        u=t.units[l]; open(f'{out}/{u.name}.h','w').write('\n'.join(t.header(u))+'\n')
        if u.impl_ is None: continue
        o=[f'// GENERATED by tools/pas2cpp from {u.src.split("/src/",1)[-1]} - do not edit by hand.']+['// '+x.strip() for b in u.ast.cm for x in dec(b).split('\n') if x.strip()]
        o+=[f'#include "{u.name}.h"']+[f'#include "{t.units[x].name}.h"' for x in sorted(set(u.uses2)|set(t.units))if x!=l]+['namespace GodPlanet {','namespace '+u.ns+' {']+[f'{n} {k};' for k,n in u.exh]+u.impl_
        o+=['void reset_() {']+[f'  rt::reinit({k});' for k in [k for k,_ in u.exh]+u.ex]+['}','}}']
        off=sum(x.count('\n')+1 for x in o[:len(o)-len(t.body) if False else 0]); open(f'{out}/{u.name}.cpp','w').write('\n'.join(o)+'\n')
    m=[t.units[l] for l in order]
    r=['// GENERATED: unit initialisation in Free Pascal order']+[f'#include "{u.name}.h"' for u in m]+['namespace GodPlanet { namespace '+cfg['prog']+' {','void reset_all() {']+[f'  {u.ns}::reset_();' for u in m]+['}','void run_all() {']+[f'  {u.ns}::init_();' for u in m]+['}','void fini_all() {']+[f'  {u.ns}::fini_();' for u in reversed(m)]+['}','}}']
    open(f'{out}/{cfg["prog"]}_main.cpp','w').write('\n'.join(r)+'\n')
    json.dump(t.matrix,open(f'{out}/{cfg["prog"]}_matrix.json','w'))
    print(f'{len(order)} units, {len(t.matrix)} routines, {len(t.errs)} errors, {len(t.warn)} warnings')
    for e in t.errs[:int(os.environ.get('NERR','60'))]: print(' ',e)
    for e in t.warn[:40]: print(' w',e)
