{$mode objfpc}{$H-}
unit fpcreal;
{ GodPlanet: wrapper to translate the number conversion of the Free Pascal 3.2.2 run time library
  (rtl/inc/flt_conv.inc, flt_core.inc, flt_pack.inc, (C) 2013 by Max Nazhalov, LGPL with static linking exception) }
interface
type ValReal = double; ValSInt = int64;
     treal_type = (rt_s32real,rt_s64real,rt_s80real,rt_sc80real,rt_c64bit,rt_currency,rt_s128real);
procedure StrReal (len,f:longint; d:double; single_:boolean; var s:string);
implementation
function BSRdword (x:dword) : dword;
  var n:dword;
  begin n:=0; while x>1 do begin x:=x shr 1; inc(n) end; BSRdword:=n end;
function BSRqword (x:qword) : dword;
  var n:dword;
  begin n:=0; while x>1 do begin x:=x shr 1; inc(n) end; BSRqword:=n end;
{$define SUPPORT_DOUBLE}{$define SUPPORT_SINGLE}
{$i flt_conv.inc}
procedure StrReal (len,f:longint; d:double; single_:boolean; var s:string);
  begin
    if single_ then str_real(len,f,d,rt_s32real,s) else str_real(len,f,d,rt_s64real,s);
  end;
end.
