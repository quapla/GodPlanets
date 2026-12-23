{ Sin, Cos, ArcTan, Exp, Ln: bit patterns of many arguments }
program mathf;
var i,k : longint; x,y : double; h : array[1..5] of int64; q : int64 absolute y; s : double;
procedure add (n:longint);
  begin h[n]:=(h[n] shl 5) xor (h[n] shr 59) xor q; if i<40 then write(q,' ') end;
begin
  for k:=1 to 5 do h[k]:=k;
  for i:=0 to 400000 do
  begin
    case i mod 4 of
      0: x:=i*pi/180;
      1: x:=(i-200000)*0.00137;
      2: x:=-i*pi/7200;
    else x:=(i*7919 mod 100003)*0.01+i*0.000001; end;
    y:=sin(x); add(1); y:=cos(x); add(2); y:=arctan(x/57); add(3); y:=arctan(x*0.001); add(3);
    s:=x/3000; y:=exp(s*10); add(4); y:=exp(s*0.01); add(4);
    if x<0 then x:=-x; y:=ln(x+0.0001); add(5); y:=ln(1+x*0.00001); add(5);
    if i<40 then writeln;
    if i mod 20000=0 then writeln(i,' ',h[1],' ',h[2],' ',h[3],' ',h[4],' ',h[5]);
  end;
end.
