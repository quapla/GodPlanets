unit Dos;
{ GodPlanet: interface; implementation compatibility/gp_dos.cpp }
interface
const ReadOnly=1; Hidden=2; SysFile=4; VolumeID=8; Directory=16; Archive=32; AnyFile=63;
      FMClosed=$D7B0;
type
  ComStr=string; PathStr=string; DirStr=string; NameStr=string; ExtStr=string;
  DateTime = packed record Year,Month,Day,Hour,Min,Sec:word; end;
  SearchRec = packed record Fill:array[1..21] of byte; Attr:byte; Time:longint; Size:int64; Name:string; Handle:pointer; end;
var DosError : smallint;
    DosExitCode : word;
procedure FindFirst (const path:string; attr:word; var f:SearchRec);
procedure FindNext (var f:SearchRec);
procedure FindClose (var f:SearchRec);
procedure GetDate (var y,m,d,dow:word);
procedure GetTime (var h,m,s,s100:word);
procedure GetFTime (var f; var t:longint);
procedure GetFAttr (var f; var a:word);
procedure SetFTime (var f; t:longint);
procedure UnpackTime (t:longint; var d:DateTime);
procedure PackTime (var d:DateTime; var t:longint);
function  FExpand (const p:string) : string;
procedure FSplit (p:string; var d,n,e:string);
function  FSearch (p,l:string) : string;
function  GetEnv (e:string) : string;
procedure Exec (const p,a:string);
procedure SwapVectors;
implementation
end.
