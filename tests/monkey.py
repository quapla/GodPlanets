#!/usr/bin/env python3
"""random keys and clicks for the port (address sanitizer build): monkey.py SEED COUNT [host]"""
import random,subprocess,sys,os,re
G=os.path.dirname(os.path.dirname(os.path.abspath(__file__))); seed,n=int(sys.argv[1]),int(sys.argv[2]); r=random.Random(seed); host=sys.argv[3] if len(sys.argv)>3 else 'thost'
K=[13]*6+[27]*8+[32,9,8]+list(range(33,127))+[0x3B00+256*i for i in range(10)]+[0x4700,0x4800,0x4900,0x4B00,0x4D00,0x4F00,0x5000,0x5100,0x5200,0x5300]*3+[0x1000+256*i for i in range(0,41) if i not in(29,)]+[0x5400+256*i for i in range(30)]+list(range(1,27))+[0x7800+256*i for i in range(10)]
K=[k for k in K if k not in(0x2D00,0x6B00)]
a=[f'key:{r.choice(K)}' if r.random()<.88 else f'{r.choice(["click","rclick","move"])}:{r.randrange(640)},{r.randrange(480)}' for _ in range(n)]
w=f'/tmp/monkey-{seed}-{host}'; e=dict(os.environ,B=os.environ.get('VB','/opt/godplanets/build/vpa_asan'),ASAN_OPTIONS='detect_leaks=0:halt_on_error=0:detect_stack_use_after_return=0',GENARGS='--host '+host)
p=subprocess.run(['bash',G+'/tests/vpa_port.sh',w,'1']+a,env=e,capture_output=True)
t=p.stderr.decode('latin1'); s=set()
for m in re.finditer(r'ERROR: AddressSanitizer: (\S+)[^\n]*\n(.*?)\n\n',t,re.S):
    f=[x for x in re.findall(r'in (GodPlanet::\S+)[^\n]* (\S+/src/\w+\.cpp:\d+)',m[2])]; s.add((m[1],)+tuple(f[:2]))
open(w+'/args.txt','w').write('\n'.join(a)); print(seed,host,'exit',p.returncode,p.stdout[-40:].decode('latin1').strip().splitlines()[-1:], 'findings:',len(s))
for x in s: print('  ',x)
