import re,glob,json,os
W='/opt/godplanets/build/wide'; M,P=128,80; R=640+M+P; CX=240+M//2; n=0
def cnt(p,r,s):
    global n; s,k=re.subn(p,r,s); n+=k; return s
for f in glob.glob(W+'/src/vpa/*.pas'):
    b=os.path.basename(f); s=open(f,encoding='latin1',newline='').read()
    if b in('scrsaver.pas','greets.pas'): continue
    if b=='screen.pas': s=cnt(r'MX0     = 496;','MX0     = %d;'%(496+M),s); s=cnt(r'Line\(481,0,481,479\)','Line(%d,0,%d,479)'%(481+M,481+M),s); s=cnt(r'\(w>640\)','(w>%d)'%R,s); s=cnt(r'Clear\(480,0','Clear(%d,0'%(480+M),s); s=cnt(r',638-\(','+0,%d-('%(R-2),s) if 0 else cnt(r'638-\(NShows','%d-(NShows'%(R-2),s)
    s=cnt(r'\b(Line|Clear)\((482|483),',lambda m:'%s(%d,'%(m[1],int(m[2])+M),s)
    s=cnt(r'SetViewPort\(0,0,479,479','SetViewPort(0,0,%d,479'%(479+M),s)
    s=cnt(r'\b(Clear|Bar)\((\d+),(\d+),479,479\)',lambda m:'%s(%s,%s,%d,479)'%(m[1],m[2],m[3],479+M),s)
    s=cnt(r'Line\(0,yy,479,yy\)','Line(0,yy,%d,yy)'%(479+M),s)
    s=cnt(r'\b(MouseX|s?x[12]?|xx|b\.x2|sx\[k\]-r|x-r|x\+r)(\s*(?:<=|>=|<|>)\s*)479',lambda m:m[1]+m[2]+str(479+M),s)
    s=cnt(r'\b(x[12])(\s*<\s*)480',lambda m:m[1]+m[2]+str(480+M),s)
    s=cnt(r'x-IIF\(x<240,479,0\)','x-IIF(x<%d,%d,0)'%(CX,479+M),s)
    s=cnt(r'Scr2Abs\(479,479','Scr2Abs(%d,479'%(479+M),s); s=cnt(r'(MoveMouse(?:To)?)\(240,240\)',r'\g<1>(%d,240)'%CX,s); s=cnt(r'MouseX:=240','MouseX:=%d'%CX,s)
    s=cnt(r'(MouseX:=Min\(Max\(MouseX,[01]\),)(47[89])',lambda m:m[1]+str(int(m[2])+M),s); s=cnt(r'sx-240','sx-%d'%CX,s); s=cnt(r'abs\(x2-xx\)<480','abs(x2-xx)<%d'%(480+M),s); s=cnt(r'abs\(x2-xx\)<240','abs(x2-xx)<%d'%CX,s)
    s=cnt(r'\b639\b',str(R-1),s); s=cnt(r'\b640(?=\s*[-),])',str(R),s)
    open(f,'w',encoding='latin1',newline='').write(s)
print('changes',n)
def r(f,*a):
    s=open(W+'/compatibility/'+f,encoding='latin1',newline='').read()
    for x,y in a: assert re.search(x,s),(f,x); s=re.sub(x,y,s)
    open(W+'/compatibility/'+f,'w',encoding='latin1',newline='').write(s)
r('gp_graph.cpp',(r'\b640\b',str(R)),(r'\b639\b',str(R-1))); r('pascal/mouse.pas',(r'RX2:=639','RX2:=%d'%(R-1)))
r('fpgraph/fpgraph.cpp',(r'PTCWidth = 640',f'PTCWidth = {R}'),(r'mode.MaxX = 639',f'mode.MaxX = {R-1}')); r('fpgraph/fpgraph.h',(r'0,307199',f'0,{R*480-1}'))
s=open(W+'/tests/vpa_script.cpp').read().replace('low(), 640, 480','low(), %d, 480'%R); open(W+'/tests/vpa_script.cpp','w').write(s)
c=json.load(open('/opt/godplanets/build/vpa.json')); c['out']=W+'/gen'
j=json.dumps(c).replace('/opt/godplanets/orig/src/vpa64/src/',W+'/src/').replace('/opt/godplanets/orig/src/vpa64/src',W+'/src').replace('/opt/godplanets/GodPlanet/compatibility/',W+'/compatibility/')
open(W+'/c.json','w').write(j)
