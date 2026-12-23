# GodPlanet - Pascal (Turbo/Free Pascal) -> C++ translator, front end.
# (C) 2026 GodPlanet project. MPL 2.0.
import re, os
class PErr(Exception): pass
KW=set("""and array asm begin case const constructor destructor div do downto else end file for function goto if implementation in inline
interface label mod nil not object of or packed procedure program record repeat set shl shr string then to type unit until uses var while with xor
try except finally raise class initialization finalization""".split())
class Tok:
    __slots__=('k','v','line','cm','io','file','ho')
    def __repr__(s): return f'{s.k}:{s.v}@{s.line}'
TOKRE=re.compile(rb"""(?P<ws>[ \t\r\n\x1a\x0c]+)|(?P<c1>\{[^}]*\})|(?P<c2>\(\*.*?\*\))|(?P<c3>//[^\n]*)|(?P<real>\d+\.\d+([eE][+-]?\d+)?|\d+[eE][+-]?\d+)|(?P<int>\d+|\$[0-9a-fA-F]+|%[01]+)|(?P<str>('[^'\n]*'|\#\$[0-9a-fA-F]+|\#\d+|\^[A-Z@\[\]](?=['\#]))+)|(?P<id>&?[A-Za-z_][A-Za-z_0-9]*)|(?P<op>:=|<=|>=|<>|\.\.|\+=|-=|\*=|[-+*/=<>()\[\],;:.^@])""",re.S)
PATCH={}   # file name -> [(old bytes, new bytes)], set from the configuration
def evif(arg,defs):
    d=lambda m:str(m.group(1).lower() in defs)
    ex=re.sub(r'\bdeclared\s*\(\s*\w+\s*\)','False',arg,flags=re.I); ex=re.sub(r'\bdefined\s*\(\s*(\w+)\s*\)',d,ex,flags=re.I); ex=re.sub(r'\bdefined\s+(\w+)',d,ex,flags=re.I)
    ex=re.sub(r'\b(and|or|not)\b',lambda m:m.group(1).lower(),ex,flags=re.I)
    try: return bool(eval(ex,{}))
    except Exception: return False
def lex(path,defs,incdirs,state=None):
    src=open(path,'rb').read()
    for a,b in PATCH.get(os.path.basename(path).lower(),[]):
        if src.count(a)!=1: raise PErr(f'patch for {path} does not fit: {a[:40]!r}')
        src=src.replace(a,b)
    out=[]; pos=0; line=1; cm=[]
    st=state or {'io':True,'h':False,'pack':0,'mode':'tp'}
    cond=[]  # stack of (active, seen_true, parent_active)
    act=True; fn=os.path.basename(path)
    while pos<len(src):
        m=TOKRE.match(src,pos)
        if not m:
            if not act: pos+=1; continue
            raise PErr(f'{path}:{line}: lex {src[pos:pos+30]!r}')
        k=m.lastgroup; v=m.group(k) if k else m.group(0); t=m.group(0)
        if m.group('real'): k='real'
        elif m.group('str'): k='str'
        elif m.group('int'): k='int'
        ln=line; line+=t.count(b'\n'); pos=m.end()
        if k=='ws': continue
        if k in('c1','c2','c3'):
            body=t[1:-1] if k=='c1' else t[2:-2] if k=='c2' else t[2:]
            if k!='c3' and body[:1]==b'$':
                for d in ([body[1:]] ):
                    d=d.decode('latin1').strip(); w=re.match(r'[A-Za-z_]+',d); w=w.group(0).lower() if w else ''; arg=d[len(w):].strip()
                    def ev(a):
                        return a.split()[0].lower() in defs if a.split() else False
                    if w in('ifdef','ifndef','if','ifopt'):
                        if w=='if': c=evif(arg,defs)
                        elif w=='ifopt': c=False
                        else: c=ev(arg)^(w=='ifndef')
                        cond.append((act,c)); act=act and c
                    elif w=='else': p,c=cond[-1]; act=p and not c; cond[-1]=(p,True)
                    elif w=='elseif': p,c=cond[-1]; q=evif(arg,defs); act=p and not c and q; cond[-1]=(p,c or q)
                    elif w in('endif','ifend'): act=cond.pop()[0]
                    elif act:
                        if w=='define': defs.add(arg.split()[0].lower())
                        elif w=='undef': defs.discard(arg.split()[0].lower())
                        elif w=='mode': st['mode']=arg.lower()
                        elif w=='packrecords': st['pack']=int(arg) if arg.isdigit() else 0
                        elif w in('i','include') and arg and arg[0] not in '+-':
                            f=arg.split()[0].strip("'")
                            for dd in [os.path.dirname(path)]+incdirs:
                                c=[x for x in os.listdir(dd) if x.lower()==f.lower()]
                                if c: 
                                    out+=lex(os.path.join(dd,c[0]),defs,incdirs,st)[:-1]; break
                            else: raise PErr(f'{path}:{ln}: include {f}')
                        else:
                            for x in d.split(','):
                                x=x.strip().upper()
                                if x[:2]=='I+': st['io']=True
                                elif x[:2]=='I-': st['io']=False
                                elif x[:2]=='H+': st['h']=True
                                elif x[:2]=='H-': st['h']=False
                continue
            if act: cm.append(body)
            continue
        if not act: continue
        T=Tok(); T.line=ln; T.cm=cm; cm=[]; T.io=st['io']; T.file=fn; T.ho=st['h']
        if k=='id':
            s=t.decode(); T.v=s.lstrip('&'); lo=T.v.lower()
            T.k=lo if lo in KW and s[0]!='&' else 'id'
            if T.k=='class' and st['mode']!='objfpc': T.k='id'
            if T.k in('try','except','finally','raise','initialization','finalization') and st['mode'] not in('objfpc','delphi'): T.k='id'
        elif k=='int':
            s=t.decode(); T.k='int'; T.v=int(s[1:],16) if s[0]=='$' else int(s[1:],2) if s[0]=='%' else int(s)
        elif k=='real': T.k='real'; T.v=t.decode()
        elif k=='str':
            b=bytearray(); i=0
            while i<len(t):
                c=t[i:i+1]
                if c==b"'":
                    j=t.index(b"'",i+1); b+=t[i+1:j]; i=j+1
                    if t[i:i+1]==b"'": b+=b"'"
                elif c==b'^': b.append(t[i+1]^64); i+=2
                else:
                    mm=re.match(rb'#(\$[0-9a-fA-F]+|\d+)',t[i:]); x=mm.group(1).decode(); b.append((int(x[1:],16) if x[0]=='$' else int(x))&255); i+=mm.end()
            T.k='str'; T.v=bytes(b)
        else: T.k=t.decode(); T.v=T.k
        out.append(T)
    T=Tok(); T.k='eof'; T.v=''; T.line=line; T.cm=cm; T.io=True; T.file=fn; T.ho=False; out.append(T)
    return out
class N:
    def __init__(s,k,line=0,**kw): s.k=k; s.line=line; s.__dict__.update(kw)
    def __repr__(s): return 'N('+', '.join(f'{a}={b!r}' for a,b in s.__dict__.items() if a not in('line','cm','file'))+')'
class Parser:
    def __init__(s,path,defs,incdirs):
        s.path=path; s.st={'io':True,'h':False,'pack':0,'mode':'tp'}
        s.t=lex(path,set(defs),incdirs,s.st); s.i=0; s.pack=s.st['pack']
    @property
    def c(s): return s.t[s.i]
    def err(s,m): raise PErr(f'{s.path}: {s.c.file}:{s.c.line}: {m}, got {s.c}')
    def eat(s,k):
        t=s.c
        if t.k!=k: s.err('expected '+k)
        s.i+=1; return t
    def opt(s,k):
        if s.c.k==k: s.i+=1; return True
        return False
    def isid(s,*n): return s.c.k=='id' and s.c.v.lower() in n
    def ident(s):
        if s.c.k in('string','object','file') and False: pass
        return s.eat('id').v
    def nd(s,k,**kw):
        n=N(k,s.c.line,**kw); n.file=s.c.file; return n
    # --- unit
    def unit(s):
        cm=s.c.cm; u=N('unit',cm=cm,uses1=[],uses2=[],intf=[],impl=[],init=None,fini=None,prog=False)
        if s.opt('program'):
            u.name=s.ident(); u.prog=True
            if s.opt('('):
                while not s.opt(')'): s.i+=1
            s.eat(';'); u.uses1=s.uses(); u.impl=s.decls(); u.init=s.block(); return u
        s.eat('unit'); u.name=s.ident(); s.eat(';'); s.eat('interface'); u.uses1=s.uses(); u.intf=s.decls(True)
        if s.c.k=='eof': return u
        s.eat('implementation'); u.uses2=s.uses(); u.impl=s.decls()
        if s.c.k=='begin': u.init=s.block()
        elif s.opt('initialization'):
            u.init=N('block',b=s.stmts())
            if s.opt('finalization'): u.fini=N('block',b=s.stmts())
            s.eat('end')
        else: s.eat('end')
        return u
    def uses(s):
        r=[]
        if s.opt('uses'):
            while True:
                r.append(s.ident())
                if not s.opt(','): break
            s.eat(';')
        return r
    def decls(s,intf=False):
        out=[]
        while True:
            k=s.c.k; cm=s.c.cm
            if k=='const':
                s.i+=1
                while s.c.k=='id':
                    n=s.nd('const',cm=s.c.cm+(cm or [])); cm=None; n.name=s.ident(); n.type=None
                    if s.opt(':'): n.type=s.type()
                    s.eat('='); n.val=s.constval() if n.type else s.expr(); s.eat(';'); out.append(n)
            elif k=='type':
                s.i+=1; g=s.nd('types',items=[]); 
                while s.c.k=='id':
                    n=s.nd('type',cm=s.c.cm); n.name=s.ident(); s.eat('='); n.type=s.type(); s.eat(';'); g.items.append(n)
                out.append(g)
            elif k=='var':
                s.i+=1
                while s.c.k=='id': out+=s.vardecl()
            elif k=='label':
                s.i+=1
                while True:
                    s.i+=1
                    if not s.opt(','): break
                s.eat(';')
            elif k in('procedure','function','constructor','destructor') or (k=='id' and s.c.v.lower()=='class' and s.t[s.i+1].k in('procedure','function')):
                out.append(s.proc(intf))
            else: return out
    def vardecl(s):
        n0=s.nd('var',cm=s.c.cm); names=[s.ident()]
        while s.opt(','): names.append(s.ident())
        s.eat(':'); t=s.type(); ab=None; init=None
        if s.isid('absolute'): s.i+=1; ab=s.expr()
        if s.opt('='): init=s.constval()
        if s.c.k==';': s.i+=1
        elif s.c.k!='end' and s.c.k!=')': s.err('; in var')
        r=[]
        for x in names:
            n=N('var',n0.line,name=x,type=t,abs=ab,init=init,cm=n0.cm); n.file=n0.file; n0.cm=[]; r.append(n)
        return r
    def constval(s):
        # typed constant: structured initialiser or expression
        if s.c.k=='(':
            j=s.i; s.i+=1
            if s.c.k=='id' and s.t[s.i+1].k==':':
                f=[]
                while not s.opt(')'):
                    nm=s.ident(); s.eat(':'); f.append((nm,s.constval())); s.opt(';')
                return s.nd('recinit',f=f)
            items=[]
            try:
                while True:
                    items.append(s.constval())
                    if s.opt(','): continue
                    break
                s.eat(')')
                if s.c.k in(',',')',';'): return s.nd('arrinit',items=items)
            except PErr: pass
            s.i=j
        return s.expr()
    def params(s):
        ps=[]
        if s.opt('('):
            while s.c.k!=')':
                mode='val'; cm=s.c.cm
                if s.opt('var'): mode='var'
                elif s.opt('const'): mode='const'
                elif s.isid('out') and s.t[s.i+1].k=='id': s.i+=1; mode='var'
                names=[s.ident()]
                while s.opt(','): names.append(s.ident())
                t=None
                if s.opt(':'):
                    if s.c.k=='array' and s.t[s.i+1].k=='of':
                        s.i+=2; t=s.nd('openarr'); t.of=s.type()
                    else: t=s.type()
                    dflt=s.expr() if s.opt('=') else None
                else: dflt=None
                for x in names: ps.append(N('param',name=x,type=t,mode=mode,dflt=dflt))
                if not s.opt(';'): break
            s.eat(')')
        return ps
    def proc(s,intf=False):
        n=s.nd('proc',cm=s.c.cm); 
        if s.c.v.lower()=='class': s.i+=1
        n.kind=s.c.k; s.i+=1; n.name=s.ident(); n.cls=None
        if s.opt('.'): n.cls=n.name; n.name=s.ident()
        n.params=s.params(); n.ret=None; n.body=None; n.decls=[]; n.fwd=intf; n.virt=False
        if s.opt(':'): n.ret=s.type()
        s.eat(';'); inh=s.st
        ext=False
        while s.c.k=='id' or s.c.k=='inline':
            v=s.c.v.lower()
            if v in('forward','far','near','virtual','abstract','overload','override','stdcall','cdecl','assembler','inline','external','interrupt','export','noreturn'):
                s.i+=1
                if v=='forward': n.fwd=True
                if v=='external': ext=True
                if v in('virtual','override'): n.virt=True
                while s.c.k!=';': s.i+=1
                s.eat(';')
            else: break
        n.ext=ext
        if n.fwd or ext: return n
        n.decls=s.decls(); n.body=s.block(); s.eat(';'); return n
    # --- types
    def type(s):
        k=s.c.k; n=s.nd('?')
        if s.opt('packed'): t=s.type(); t.packed=True; return t
        if k=='^': s.i+=1; n.k='ptr'; n.to=s.type(); return n
        if k=='array':
            s.i+=1; dims=[]
            if s.opt('['):
                while True:
                    dims.append(s.ordtype())
                    if not s.opt(','): break
                s.eat(']')
            s.eat('of'); t=s.type()
            if not dims: n.k='dynarr'; n.of=t; return n
            for d in reversed(dims): t=N('array',n.line,idx=d,of=t)
            return t
        if k in('record',): s.i+=1; n.k='record'; n.pack=s.pack; n.fields=s.fields('end'); s.eat('end'); return n
        if k in('object','class'):
            s.i+=1; n.k='object'; n.base=None; n.isclass=k=='class'; n.pack=s.pack; n.members=[]
            if s.opt('('): n.base=s.ident(); s.eat(')')
            if s.c.k==';' : return n
            while not s.opt('end'):
                if s.isid('private','public','protected','published') and s.t[s.i+1].k!=':': s.i+=1; continue
                if s.c.k in('procedure','function','constructor','destructor'): n.members.append(s.proc(True))
                else: n.members+=s.vardecl()
            return n
        if k=='set': s.i+=1; s.eat('of'); n.k='set'; n.of=s.ordtype(); return n
        if k=='file':
            s.i+=1; n.k='file'; n.of=None
            if s.opt('of'): n.of=s.type()
            return n
        if k=='string':
            h=s.c.ho; s.i+=1
            if s.opt('['): n.k='sstr'; n.n=s.expr(); s.eat(']')
            else: n.k='astr' if h else 'sstr'; n.n=None
            return n
        if k in('procedure','function'):
            s.i+=1; n.k='proctype'; n.params=s.params(); n.ret=None
            if s.opt(':'): n.ret=s.type()
            if s.opt('of'): s.eat('object')
            while s.c.k==';' and s.t[s.i+1].k=='id' and s.t[s.i+1].v.lower() in('far','stdcall','cdecl'): s.i+=2
            return n
        return s.ordtype()
    def ordtype(s):
        n=s.nd('?')
        if s.c.k=='(' and s.t[s.i+1].k=='id' and s.t[s.i+2].k in(',',')','=',':='):
            s.i+=1; n.k='enum'; n.names=[]; n.vals={}
            while True:
                n.names.append(s.ident())
                if s.opt(':=') or s.opt('='): n.vals[n.names[-1]]=s.expr()
                if not s.opt(','): break
            s.eat(')'); return n
        if s.c.k=='id' and s.t[s.i+1].k not in('..','+','-','*','div','(','.','shl') :
            n.k='name'; n.name=s.ident(); return n
        if s.c.k=='id' and s.t[s.i+1].k=='.' and s.t[s.i+2].k=='id': n.q=s.ident(); s.eat('.'); n.k='name'; n.name=s.ident(); return n
        a=s.simple(); s.eat('..'); b=s.simple(); n.k='range'; n.lo=a; n.hi=b; return n
    def fields(s,end):
        out=[]
        while s.c.k not in(end,'end',')'):
            if s.opt('case'):
                v=s.nd('variant',tag=None,arms=[])
                if s.t[s.i+1].k==':': v.tag=s.ident(); s.eat(':')
                v.tagt=s.type(); s.eat('of')
                while s.c.k not in('end',')'):
                    while True:
                        s.expr()
                        if s.opt('..'): s.expr()
                        if not s.opt(','): break
                    s.eat(':'); s.eat('('); v.arms.append(s.fields(')')); s.eat(')'); s.opt(';')
                out.append(v)
            else: out+=s.vardecl()
        return out
    # --- statements
    def block(s):
        n=s.nd('block',cm=s.c.cm)
        if s.c.k=='asm': return s.asm()
        s.eat('begin'); n.b=s.stmts(); s.endcm=s.c.cm; s.eat('end'); return n
    def asm(s):
        n=s.nd('asm'); 
        while s.c.k!='end': s.i+=1
        s.i+=1; return n
    def stmts(s):
        r=[]
        while True:
            while s.opt(';'): pass
            if s.c.k in('end','until','except','finally','finalization','else','eof'): return r
            r.append(s.stmt())
            if s.c.k not in(';','end','until','except','finally','finalization','else'): s.err('; expected')
    def stmt(s):
        t=s.c; k=t.k; n=s.nd('?',cm=t.cm)
        if k in(';','end','until','else'): n.k='empty'; return n
        if k=='begin': b=s.block(); return b
        if k=='asm': return s.asm()
        if k=='if':
            s.i+=1; n.k='if'; n.c=s.expr(); s.eat('then'); n.a=s.stmt(); n.b=None
            if s.opt('else'): n.b=s.stmt()
            return n
        if k=='while': s.i+=1; n.k='while'; n.c=s.expr(); s.eat('do'); n.b=s.stmt(); return n
        if k=='repeat': s.i+=1; n.k='repeat'; n.b=s.stmts(); s.eat('until'); n.c=s.expr(); return n
        if k=='for':
            s.i+=1; n.k='for'; n.v=s.expr(); s.eat(':='); n.lo=s.expr(); n.down=s.c.k=='downto'
            if not s.opt('to'): s.eat('downto')
            n.hi=s.expr(); s.eat('do'); n.b=s.stmt(); return n
        if k=='with':
            s.i+=1; n.k='with'; n.e=[s.expr()]
            while s.opt(','): n.e.append(s.expr())
            s.eat('do'); n.b=s.stmt(); return n
        if k=='case':
            s.i+=1; n.k='case'; n.e=s.expr(); s.eat('of'); n.arms=[]; n.els=None
            while s.c.k not in('end','else'):
                ls=[]; cm=s.c.cm
                while True:
                    a=s.simple(); b=None
                    if s.opt('..'): b=s.simple()
                    ls.append((a,b))
                    if not s.opt(','): break
                s.eat(':'); n.arms.append((ls,s.stmt(),cm))
                if not s.opt(';'): break
            if s.opt('else'): n.els=s.stmts()
            while s.opt(';'): pass
            s.eat('end'); return n
        if k=='goto': s.i+=1; n.k='goto'; n.l=str(s.c.v); s.i+=1; return n
        if k=='try':
            s.i+=1; n.k='try'; n.b=s.stmts(); n.fin=None; n.exc=None
            if s.opt('finally'): n.fin=s.stmts()
            else: s.eat('except'); n.exc=s.stmts()
            s.eat('end'); return n
        if k in('id','int') and s.t[s.i+1].k==':' : 
            n.k='label'; n.l=str(t.v); s.i+=2; n.s=s.stmt(); return n
        e=s.postfix()
        for op in(':=','+=','-=','*='):
            if s.opt(op):
                n.k='assign'; n.l=e; n.r=s.expr(); n.op=op
                if op!=':=': n.r=N('bin',e.line,op=op[0],a=e,b=n.r)
                return n
        n.k='call'; n.e=e; n.io=t.io; return n
    # --- expressions
    def expr(s):
        a=s.simple()
        while s.c.k in('=','<>','<','>','<=','>=','in'):
            n=s.nd('bin',op=s.c.k); s.i+=1; n.a=a; n.b=s.simple(); a=n
        return a
    def simple(s):
        sg=None
        if s.c.k in('+','-'): sg=s.c.k; s.i+=1
        a=s.term()
        if sg=='-':
            a=s.nd('neg',a=a)
        while s.c.k in('+','-','or','xor'):
            n=s.nd('bin',op=s.c.k); s.i+=1; n.a=a; n.b=s.term(); a=n
        return a
    def term(s):
        a=s.factor()
        while s.c.k in('*','/','div','mod','and','shl','shr') or s.isid('as'):
            n=s.nd('bin',op=s.c.k); s.i+=1; n.a=a; n.b=s.factor(); a=n
        return a
    def factor(s):
        t=s.c; k=t.k
        if k=='not': n=s.nd('not'); s.i+=1; n.a=s.factor(); return n
        if k=='-': n=s.nd('neg'); s.i+=1; n.a=s.factor(); return n
        if k=='+': s.i+=1; return s.factor()
        if k=='@': n=s.nd('addr'); s.i+=1; n.a=s.factor(); return n
        return s.postfix()
    def postfix(s):
        t=s.c; k=t.k
        if k=='int': n=s.nd('int',v=t.v); s.i+=1
        elif k=='real': n=s.nd('real',v=float(t.v)); s.i+=1
        elif k=='str': n=s.nd('str',v=t.v); s.i+=1
        elif k=='nil': n=s.nd('nil'); s.i+=1
        elif k=='(' : s.i+=1; n=s.nd('paren'); n.a=s.expr(); s.eat(')')
        elif k=='[':
            s.i+=1; n=s.nd('setlit',items=[])
            while s.c.k!=']':
                a=s.expr(); b=None
                if s.opt('..'): b=s.expr()
                n.items.append((a,b))
                if not s.opt(','): break
            s.eat(']'); return n
        elif k in('string','file'):
            n=s.nd('id',v=k); n.ho=t.ho; s.i+=1
        elif k=='id':
            if t.v.lower()=='inherited':
                s.i+=1; n=s.nd('inherited',v=s.ident() if s.c.k=='id' else None)
            else: n=s.nd('id',v=t.v); s.i+=1
            n.io=t.io
        else: s.err('expression')
        while True:
            k=s.c.k
            if k=='.':
                s.i+=1; m=s.nd('fld',a=n); 
                m.f=s.c.v if s.c.k=='id' else str(s.c.v); s.i+=1; m.io=t.io; n=m
            elif k=='^': s.i+=1; n=s.nd('deref',a=n)
            elif k=='[':
                s.i+=1
                while True:
                    m=s.nd('idx',a=n); m.i=s.expr(); n=m
                    if not s.opt(','): break
                s.eat(']')
            elif k=='(':
                s.i+=1; m=s.nd('apply',f=n,args=[],fmt=[]); m.io=t.io
                while s.c.k!=')':
                    if s.c.k in('constructor',): pass
                    a=s.expr(); f=[]
                    while s.opt(':'): f.append(s.expr())
                    m.args.append(a); m.fmt.append(f)
                    if not s.opt(','): break
                s.eat(')'); n=m
            else: return n
if __name__=='__main__':
    import sys
    b='/opt/godplanets/orig/src/'
    D={'windows','win64','vpa','vpacc','fpc','cpux86_64','cpu64'}
    inc=[b+'vpa64/src/vpa',b+'vpa64/src/cc']
    fs=[os.path.join(d,f) for d in[b+'vpa64/src/'+x for x in('vpa','cc','unit','vhlp')]+[b+'randmax64/src',b+'randgen64',b+'suite'] for f in sorted(os.listdir(d)) if f.endswith('.pas')]
    for f in fs:
        try: p=Parser(f,D|({'randmax'} if 'randmax' in f else set()),inc); u=p.unit(); print('ok',f[len(b):],len(u.intf),len(u.impl))
        except (PErr,IndexError) as e: print('FAIL',e)
