{$V-}{$I-}{$PACKRECORDS 1}
program a;
type int=integer; e3=(a1,b1,c1); s1=set of e3; s2=set of 1..12; s3=set of char; s4=set of 1..40; s5=set of byte; s6=set of 100..130;
 r=record a:byte; case b:byte of 0:(x:int);1:(y:longint) end; sub=1..5; sub2=-1..300; sub3=0..70000;
var i,j:int; l:longint; w:word; b:byte; s:single; d:real; x:array[1..3] of byte; q:int64; c:cardinal; h:shortint;
 st:string[5]; e:extended;
procedure t(n:string; v:real); begin writeln(n,' ',v:0:20) end;
begin
 writeln('sizes int ',sizeof(int),' e3 ',sizeof(e3),' s1 ',sizeof(s1),' s2 ',sizeof(s2),' s3 ',sizeof(s3),' s4 ',sizeof(s4),' s5 ',sizeof(s5),' s6 ',sizeof(s6),' r ',sizeof(r),' sub ',sizeof(sub),' ',sizeof(sub2),' ',sizeof(sub3),' real ',sizeof(real),' ext ',sizeof(extended),' comp ',sizeof(comp),' bool ',sizeof(boolean),' ptr ',sizeof(pointer),' text ',sizeof(text),' file ',sizeof(file), ' single*single ',sizeof(s*s),' s*0.5 ',sizeof(s*0.5),' i*0.5 ',sizeof(i*0.5),' i*s ',sizeof(i*s),' i/j ',sizeof(i/j),' s/i ',sizeof(s/i),' sqrt(s) ',sizeof(sqrt(s)),' d*s ',sizeof(d*s), ' 0.1 ',sizeof(0.1),' 0.5 ',sizeof(0.5),' s*0.1 ',sizeof(s*0.1),' i*0.1 ',sizeof(i*0.1));
 writeln('intexpr i*j ',sizeof(i*j),' l*l ',sizeof(l*l),' w*w ',sizeof(w*w),' b+b ',sizeof(b+b),' w shl 1 ',sizeof(w shl 1),' l shl ',sizeof(l shl 1),' not b ',sizeof(not b),' not w ',sizeof(not w),' not i ',sizeof(not i),' b and b ',sizeof(b and b),' w or w ',sizeof(w or w),' -i ',sizeof(-i),' i div j ',sizeof(i div j),' l mod l ',sizeof(l mod l),' abs i ',sizeof(abs(i)),' sqr i ',sizeof(sqr(i)),' trunc ',sizeof(trunc(d)),' b shr ',sizeof(b shr 1), ' c+c ',sizeof(c+c),' c*l ',sizeof(c*l),' q+1 ',sizeof(q+1), ' hi ',sizeof(hi(w)),' ord ',sizeof(ord('a')),' const 5 ',sizeof(5),' 300 ',sizeof(300),' i+1 ',sizeof(i+1));
 l:=2147483647; q:=l+1; writeln('l+1 ',q); q:=l*2; writeln('l*2 ',q); l:=-1; q:=l shr 1; writeln('l shr ',q); i:=-1; q:=i shr 1; writeln('i shr ',q); q:=i shl 20; writeln('i shl 20 ',q); w:=65535; q:=w shl 20; writeln('w shl 20 ',q); q:=not w; writeln('not w ',q); b:=5; q:=not b; writeln('not b ',q); h:=-3; q:=h shr 1; writeln('h shr ',q); q:=not i; writeln(q);
 i:=30000;j:=30000; l:=i*j; writeln('i*j ',l); l:=i+j; writeln(l); c:=1; l:=-2; q:=c*l; writeln('c*l ',q); q:=c-2; writeln(q); w:=1; q:=w-2; writeln('w-2 ',q); if w-2<0 then writeln('neg'); if w>i then; i:=-5; writeln(-5 mod 3,' ',i div 2,' ',i mod 3); q:=w and i; writeln('w and i ',q); w:=65535; i:=-1; if w=i then writeln('w=i') else writeln('w<>i'); if (w and i)=65535 then writeln('and64');
 s:=0.1; t('s=0.1',s); t('s*0.1',s*0.1); t('s*3',s*3); i:=7; t('i*0.1',i*0.1); t('i*0.3+s',i*0.3+s); t('i/3',i/3); t('s/3',s/3); d:=0.1; if s=0.1 then writeln('s=0.1 T') else writeln('s=.1 F'); t('sqrt(i)',sqrt(i)); t('sqrt(s)',sqrt(s)); t('16777217*0.5', 16777217*0.5); l:=16777217; t('l*0.5',l*0.5); t('l*s',l*s); t('sqr s',sqr(s)); t('l+0.5',l+0.5); t('exp',exp(1.0)*0.5);
 writeln(round(0.5),round(1.5),round(2.5),round(-0.5),round(-1.5),' ',trunc(-1.5),' ',d:8:3,'|',d,'|',s,'|',1e10:0:2,'|',i:5,'|',true:6,'|','ab':5,'|',d:12);
 for i:=1 to 3 do; writeln('after for ',i); for i:=1 to 0 do; writeln('empty for ',i); for i:=3 downto 1 do; writeln(i);
 st:='abcdefgh'; writeln(st,length(st)); str(1.25:0:1,st); writeln(st); str(1.35:0:1,st); writeln(st); str(2.5:0:0,st); writeln(st);str(0.125:0:2,st); writeln(st);
 val('12x',i,j); writeln(i,' ',j); val(' 12',i,j); writeln(i,' ',j); val('12 ',i,j); writeln(i,' ',j); val('$1F',i,j); writeln(i,' ',j); val('',i,j); writeln(i,' ',j); val('99999',i,j); writeln(i,' ',j);
 randseed:=1234; for l:=1 to 6 do write(random(1000),' '); writeln(random:0:12); writeln(randseed); l:=5;  writeln(random(l),' ',random(0), ' ',random(1000000),' ',random(int64(1000)));
end.
