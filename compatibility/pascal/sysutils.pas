{$H+}
unit SysUtils;
{ GodPlanet: interface; implementation compatibility/gp_dos.cpp }
interface
type TFileName=ansistring; TDateTime=double;
     TSearchRec = record Time:longint; Size:int64; Attr:longint; Name:ansistring; ExcludeAttr:longint; Handle:pointer; end;
const faAnyFile=63; faDirectory=16; fmOpenRead=0; fmOpenWrite=1; fmOpenReadWrite=2; fmShareDenyNone=64;
function IntToStr (v:int64) : ansistring;
function StrToInt (const s:ansistring) : longint;
function StrToIntDef (const s:ansistring; d:longint) : longint;
function UpperCase (const s:ansistring) : ansistring;
function LowerCase (const s:ansistring) : ansistring;
function Trim (const s:ansistring) : ansistring;
function TrimLeft (const s:ansistring) : ansistring;
function TrimRight (const s:ansistring) : ansistring;
function FileExists (const s:ansistring) : boolean;
function DirectoryExists (const s:ansistring) : boolean;
function DeleteFile (const s:ansistring) : boolean;
function RenameFile (const a,b:ansistring) : boolean;
function CreateDir (const a:ansistring) : boolean;
function GetCurrentDir : ansistring;
function SetCurrentDir (const s:ansistring) : boolean;
function FileAge (const s:ansistring) : longint;
function FileDateToDateTime (l:longint) : double;
function Now : double;
function ExtractFilePath (const s:ansistring) : ansistring;
function ExtractFileName (const s:ansistring) : ansistring;
function ExtractFileExt (const s:ansistring) : ansistring;
function ChangeFileExt (const s,e:ansistring) : ansistring;
function ExpandFileName (const s:ansistring) : ansistring;
function IncludeTrailingPathDelimiter (const s:ansistring) : ansistring;
function ExcludeTrailingPathDelimiter (const s:ansistring) : ansistring;
function GetEnvironmentVariable (const s:ansistring) : ansistring;
function GetTickCount64 : qword;
procedure Sleep (ms:longint);
function FileOpen (const s:ansistring; m:longint) : int64;
function FileCreate (const s:ansistring) : int64;
function FileRead (h:int64; var buf; n:longint) : longint;
function FileWrite (h:int64; const buf; n:longint) : longint;
function FileSeek (h,ofs:int64; org:longint) : int64;
procedure FileClose (h:int64);
function FileGetAttr (const s:ansistring) : longint;
function FindFirst (const p:ansistring; attr:longint; var r:TSearchRec) : longint;
function FindNext (var r:TSearchRec) : longint;
procedure FindClose (var r:TSearchRec);
implementation
end.
