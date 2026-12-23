{$V-}{$I-}{$PACKRECORDS 1}
program strings_;
type r=record a:byte; s:string[7]; case b:byte of 0:(x:integer);1:(y:longint) end; col=(red,green,blue);
var s,t:string; q:string[5]; a:array[0..5] of char; b:array[1..5] of char; i,j:integer; l:longint; d:double; g:single; f:file; tx:text; rr:r; w:word; cs:set of char; st:set of 1..40; c:col; p:^r; by:byte;
procedure outer(var x:integer);
 var k:integer;
 procedure inner(n:integer); begin inc(k,n); if n>0 then inner(n-1); x:=k end;
 begin k:=0; inner(4) end;
function fac(n:longint):longint; begin if n<2 then fac:=1 else fac:=n*fac(n-1) end;
begin
 s:='hello'; t:=copy(s,2,3)+'X'; writeln(t,'|',copy(s,0,2),'|',copy(s,9,2),'|',copy(s,3,99)); delete(s,2,2); writeln(s); insert('abc',s,2); writeln(s); insert('Z',s,99); writeln(s); insert('Y',s,-3); writeln(s);
 q:='1234567'; insert('AB',q,2); writeln(q); delete(q,0,2); writeln(q); writeln(pos('b','abc'),pos('','abc'),pos('zz','abc'));
 a:='abc'; s:=a; writeln(s,length(s)); b:='ab'; s:=b; writeln(length(s)); if b='ab' then writeln('eq') else writeln('ne'); a:='abcdef'; s:=a; writeln(s);
 if 'abc'<'abd' then writeln('lt'); if 'ab'<'abc' then writeln('lt2'); if 'B'>'a' then writeln('gt') else writeln('le');
 for i:=-3 to 3 do write(-7 div 2+i mod 2,' ',(i*1000) div 7,' '); writeln;
 l:=-100000; writeln(l div 7,' ',l mod 7,' ',l shr 4,' ',l and $FFFF,' ',word(l),' ',byte(l),' ',shortint(l)); w:=l; writeln(w); i:=l; writeln(i); by:=300-55; inc(by,20); writeln(by);
 for i:=0 to 12 do begin d:=(i-6)*0.35; write(round(d),' ',trunc(d),' ',d:0:1,' ',d:7:2,' ',(d*1000):0:0,'; ') end; writeln;
 g:=1.1; d:=g; writeln(d:0:12,' ',(g*g):0:10,' ',(g*2):0:10,' ',(g/3):0:10,' ',(g+1.1):0:10,' ',(7*0.5):0:4,' ',sqrt(2.0):0:12,' ',exp(1.5):0:10,' ',ln(10):0:10,' ',arctan(1)*4:0:12,' ',sin(1):0:12,' ',cos(1):0:12);
 writeln(d,' ',g,' ',d:15,' ',1.0e-5:0:7,' ',123456789.125:0:2,' ',0.005:0:2,' ',0.015:0:2,' ',0.045:0:2,' ',-0.04:0:1,' ',1e20:0:0);
 val('3.5',d,i); writeln(d:0:3,' ',i); val('3.5x',d,i); writeln(d:0:3,' ',i); val('-12',l,i); writeln(l,' ',i); val('1e3',d,i); writeln(d:0:1,i); val('.5',d,i); writeln(d:0:2,i); val('5.',d,i); writeln(d:0:2,i); val('abc',l,i); writeln(l,' ',i); val('-',l,i); writeln(i);val('4000000000',l,i); writeln(l,' ',i);
 outer(i); writeln(i,' ',fac(10));
 cs:=['a'..'f','z']; if 'c' in cs then write('in '); cs:=cs-['c']; if not('c' in cs) then writeln('out'); st:=[1,5..9,40]; i:=0; for j:=0 to 45 do if j in st then inc(i,j); writeln(i,' ',sizeof(st),' ',sizeof(rr));
 for c:=red to blue do write(ord(c)); writeln(ord(succ(red)),ord(high(col)));
 new(p); fillchar(p^,sizeof(p^),0); with p^ do begin a:=1; s:='xyz'; y:=$01020304; writeln(x,' ',s,' ',a) end; rr:=p^; writeln(rr.y); dispose(p);
 assign(f,'t.bin'); rewrite(f,1); blockwrite(f,rr,sizeof(rr)); seek(f,2); l:=77; blockwrite(f,l,4); writeln(filesize(f),' ',filepos(f)); close(f); reset(f,1); blockread(f,rr,100,w); writeln(w,' ',ioresult,' ',length(rr.s)); blockread(f,rr,1); writeln(ioresult); close(f); reset(f,4); writeln(filesize(f)); close(f); erase(f); reset(f); writeln(ioresult);
 assign(tx,'t.txt'); rewrite(tx); writeln(tx,'line 1'); write(tx,12,' ',34:5); writeln(tx); write(tx,'end'); close(tx); append(tx); writeln(tx,'!'); close(tx); reset(tx); readln(tx,s); writeln(s); read(tx,i,l); writeln(i,' ',l,eoln(tx)); readln(tx); read(tx,q); writeln(q,eof(tx)); readln(tx); writeln(eof(tx)); close(tx); erase(tx); assign(tx,'nix.txt'); reset(tx); writeln(ioresult);
 case 5 of 1..4: writeln('a'); 5,7: writeln('b') else writeln('c') end;
 i:=5; repeat dec(i); if i=3 then continue; case i of 1: break; else write(i) end until i<0; writeln('.',i); while i<10 do begin inc(i); if odd(i) then continue; if i>7 then break end; writeln(i);
 s:=''; for i:=1 to 300 do s:=s+chr(65+i mod 26); writeln(length(s)); i:=32767; inc(i); writeln(i); i:=-32768; writeln(abs(i),' ',-i,' ',sqr(i)); l:=65536; writeln(sqr(l),' ',l*l); writeln(hi(w),lo(w),swap(258),upcase('q'),not 5,' ',not w,' ',5 xor 3,' ',$ff shl 4,' ',1 shl 31); 
 randseed:=99; for i:=1 to 5 do write(random(100),' ',random(i+1),' '); writeln(random:0:10); writeln(5/2:0:2,' ',7 div 2/2:0:2,' ',int(-2.5):0:1,' ',frac(-2.75):0:2); writeln(true,' ',3>4,' ',ord(true)); writeln('x':3,'ab':1,5:4,-5:4,true:7,2.5:8:2);
end.
