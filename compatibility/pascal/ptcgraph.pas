unit ptcgraph;
{ GodPlanet: interface of the BGI graphics layer; implementation compatibility/gp_graph.cpp }
interface
const
  Black=0; Blue=1; Green=2; Cyan=3; Red=4; Magenta=5; Brown=6; LightGray=7; DarkGray=8; LightBlue=9; LightGreen=10;
  LightCyan=11; LightRed=12; LightMagenta=13; Yellow=14; White=15;
  SolidLn=0; DottedLn=1; CenterLn=2; DashedLn=3; UserBitLn=4; NormWidth=1; ThickWidth=3;
  DefaultFont=0; TriplexFont=1; SmallFont=2; SansSerifFont=3; GothicFont=4; HorizDir=0; VertDir=1;
  LeftText=0; CenterText=1; RightText=2; BottomText=0; TopText=2;
  EmptyFill=0; SolidFill=1; LineFill=2; LtSlashFill=3; SlashFill=4; BkSlashFill=5; LtBkSlashFill=6; HatchFill=7; XHatchFill=8;
  InterleaveFill=9; WideDotFill=10; CloseDotFill=11; UserFill=12;
  NormalPut=0; CopyPut=0; XORPut=1; OrPut=2; AndPut=3; NotPut=4;
  ClipOn=True; ClipOff=False; TopOn=True; TopOff=False;
  VGA=9; VGAHi=2; VGALo=0; VGAMed=1; Detect=0; grOK=0; D4bit=11; m640x480=30006;
type
  ViewPortType = packed record x1,y1,x2,y2:smallint; Clip:boolean; end;
  FillSettingsType = packed record Pattern:word; Color:word; end;
  LineSettingsType = packed record LineStyle:word; Pattern:word; Thickness:word; end;
  TextSettingsType = packed record Font:word; Direction:word; CharSize:word; Horiz:word; Vert:word; end;
  FillPatternType = array [1..8] of byte;
  PointType = packed record x,y:smallint; end;
procedure InitGraph (var d,m:smallint; const path:string);
procedure CloseGraph;
function  GraphResult : smallint;
function  GraphErrorMsg (e:smallint) : string;
function  RegisterBGIFont (font:pointer) : smallint;
function  RegisterBGIDriver (drv:pointer) : smallint;
procedure GraphDefaults;
procedure ClearDevice;
procedure ClearViewPort;
procedure SetViewPort (x1,y1,x2,y2:smallint; clip:boolean);
procedure GetViewSettings (var vp:ViewPortType);
procedure GetFillSettings (var fs:FillSettingsType);
procedure GetLineSettings (var ls:LineSettingsType);
procedure GetTextSettings (var ts:TextSettingsType);
procedure SetColor (c:word);
function  GetColor : word;
procedure SetBkColor (c:word);
function  GetMaxX : smallint;
function  GetMaxY : smallint;
function  GetX : smallint;
function  GetY : smallint;
procedure MoveTo (x,y:smallint);
procedure MoveRel (x,y:smallint);
procedure LineTo (x,y:smallint);
procedure LineRel (x,y:smallint);
procedure Line (x1,y1,x2,y2:smallint);
procedure Rectangle (x1,y1,x2,y2:smallint);
procedure Bar (x1,y1,x2,y2:smallint);
procedure Circle (x,y:smallint; r:word);
procedure Arc (x,y:smallint; a1,a2,r:word);
procedure Ellipse (x,y:smallint; a1,a2,rx,ry:word);
procedure FillEllipse (x,y:smallint; rx,ry:word);
procedure FloodFill (x,y:smallint; border:word);
procedure PutPixel (x,y:smallint; c:word);
function  GetPixel (x,y:smallint) : word;
procedure SetLineStyle (st,pat,th:word);
procedure SetFillStyle (p,c:word);
procedure SetFillPattern (const p:FillPatternType; c:word);
procedure SetWriteMode (m:smallint);
procedure SetTextStyle (font,dir,size:word);
procedure SetTextJustify (h,v:word);
procedure OutText (const s:string);
procedure OutTextXY (x,y:smallint; const s:string);
function  TextWidth (const s:string) : word;
function  TextHeight (const s:string) : word;
function  ImageSize (x1,y1,x2,y2:smallint) : longint;
procedure GetImage (x1,y1,x2,y2:smallint; var buf);
procedure PutImage (x,y:smallint; var buf; mode:word);
procedure SetRGBPalette (n,r,g,b:smallint);
procedure GetRGBPalette (n:smallint; var r,g,b:smallint);
procedure SetPalette (n:word; c:shortint);
procedure SmoothBegin;   { GodPlanet: pixels drawn until SmoothEnd form one glyph }
procedure SmoothEnd;
implementation
end.
