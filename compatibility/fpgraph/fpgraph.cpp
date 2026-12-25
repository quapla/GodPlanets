// Part of GodPlanets. First version translated from compatibility/pascal/fpgraph.pas (VPA64 4.1.85); this file is the source now.
#include "fpgraph.h"
#include "gp_screen.h"
#include "Dos.h"
namespace GodPlanet {
namespace ufpgraph {
V_ v;
C_ c;
struct TNewModeList;
struct TNewModeInfo_loHiModeNr_e;
struct TNewModeInfo;
struct TFloodLine;
struct Buffer;
struct TFHeader;
struct THeader;
struct tfontrec;
struct TStroke;
struct tedge;
struct Tpoint;
constexpr rt::SV InternalDriverName = rt::lit("PTCPas");
constexpr int StdBufferSize = 4096;
constexpr int LEFT = 1;
constexpr int RIGHT = 2;
constexpr int BOTTOM = 4;
constexpr int TOP = 8;
constexpr int MaxYRes = 2048;
constexpr int YResDiv = 4;
constexpr int maxfonts = 16;
constexpr int MaxChars = 255;
constexpr int Prefix_Size = 128;
constexpr rt::SV SIGNATURE = rt::lit("+");
using tinttable = rt::Arr<i16,0,16382>;
using pinttable = ufpgraph::tinttable*;
using WordArray = rt::Arr<u16,0,4096>;
using PWordArray = ufpgraph::WordArray*;
using TBitMapChar = rt::Arr<u8,0,7>;
using PNewModelist = ufpgraph::TNewModeList*;
struct TNewModeList {
  ufpgraph::TModeInfo* Mode;
  ufpgraph::TNewModeList* next;
  i16 internModeNumber;
};
static_assert(sizeof(TNewModeList)==24);
struct TNewModeInfo_loHiModeNr_e {
  i16 lo, hi;
};
static_assert(sizeof(TNewModeInfo_loHiModeNr_e)==4);
struct TNewModeInfo {
  rt::Arr<ufpgraph::TNewModeList*,11,21> modeInfo;
  rt::Arr<ufpgraph::TNewModeInfo_loHiModeNr_e,11,21> loHiModeNr;
};
static_assert(sizeof(TNewModeInfo)==136);
using PFloodLine = ufpgraph::TFloodLine*;
struct TFloodLine {
  ufpgraph::TFloodLine* next;
  i16 x1;
  i16 x2;
  i16 y;
};
static_assert(sizeof(TFloodLine)==16);
using TDrawnList = rt::Arr<ufpgraph::TFloodLine*,0,511>;
using PDrawnList = ufpgraph::TDrawnList*;
struct Buffer {
  u16 ByteIndex;
  u16 WordIndex;
  union {
    struct {
      rt::Arr<u8,0,4095> Bytes;
    };
    struct {
      rt::Arr<u16,0,2047> Words;
    };
  };
};
static_assert(sizeof(Buffer)==4100);
#pragma pack(push,1)
struct TFHeader {
  u16 header_size;
  rt::Arr<Char,1,4> font_name;
  u16 font_size;
  u8 font_major;
  u8 font_minor;
  u8 min_major;
  u8 min_minor;
};
#pragma pack(pop)
static_assert(sizeof(TFHeader)==12);
#pragma pack(push,1)
struct THeader {
  Char Signature;
  i16 Nr_chars;
  u8 Reserved;
  u8 First_char;
  i16 cdefs;
  u8 scan_flag;
  i8 org_to_cap;
  i8 org_to_base;
  i8 org_to_dec;
  rt::Arr<Char,1,4> _reserved;
  u8 Unused;
};
#pragma pack(pop)
static_assert(sizeof(THeader)==16);
using TOffsetTable = rt::Arr<i16,0,255>;
using TWidthTable = rt::Arr<u8,0,255>;
#pragma pack(push,1)
struct tfontrec {
  rt::PStr<8> name;
  ufpgraph::THeader header;
  ufpgraph::TFHeader pheader;
  ufpgraph::TOffsetTable offsets;
  ufpgraph::TWidthTable widths;
  i32 instrlength;
  Char* instr;
};
#pragma pack(pop)
static_assert(sizeof(tfontrec)==817);
#pragma pack(push,1)
struct TStroke {
  u8 opcode;
  i16 x;
  i16 y;
};
#pragma pack(pop)
static_assert(sizeof(TStroke)==5);
using TStrokes = rt::Arr<ufpgraph::TStroke,0,1000>;
enum opcodes : i32 { _END_OF_CHAR, _DO_SCAN, _DRAW = 253, _MOVE = 254 };
using PByte = u8*;
using PUint32 = u32*;
using Uint32 = u32;
using pt = rt::Arr<u16,0,268435455>;
using ptw = rt::Arr<i32,0,2>;
using pt_1 = rt::Arr<u16,0,268435455>;
using ptw_1 = rt::Arr<i32,0,2>;
using ppointtype = ufpgraph::PointType*;
using pt_2 = rt::Arr<ufpgraph::PointType,0,8190>;
using pedge = ufpgraph::tedge*;
#pragma pack(push,1)
struct tedge {
  i32 yMin, yMax, x, dX, dY, frac;
};
#pragma pack(pop)
static_assert(sizeof(tedge)==24);
using tedgearray = rt::Arr<ufpgraph::tedge,0,0>;
using pedgearray = ufpgraph::tedgearray*;
using tpedgearray = rt::Arr<ufpgraph::tedge*,0,0>;
using ppedgearray = ufpgraph::tpedgearray*;
struct Tpoint {
  i16 X, Y;
};
static_assert(sizeof(Tpoint)==4);
using pt_3 = rt::Arr<u16,0,268435455>;
using ptw_2 = rt::Arr<i32,0,2>;
using pt_4 = rt::Arr<u16,0,268435455>;
using ptw_3 = rt::Arr<i32,0,2>;
Bool LineClipped(i16& x1, i16& y1, i16& x2, i16& y2, i16 xmin, i16 ymin, i16 xmax, i16 ymax);
void HLineDefault(i16 x, i16 x2, i16 y);
void VLineDefault(i16 x, i16 y, i16 y2);
void DirectPutPixelClip(i16 x, i16 y);
void LineDefault(i16 X1, i16 Y1, i16 X2, i16 Y2);
void DummyPatternLine(i16 x1, i16 x2, i16 y);
void InternalEllipseDefault(i16 X, i16 Y, u16 XRadius, u16 YRadius, u16 stAngle, u16 EndAngle, ufpgraph::TProcAnon_11 pl);
void PatternLineDefault(i16 x1, i16 x2, i16 y);
void ClearViewPortDefault();
void GetScanlineDefault(i16 X1, i16 X2, i16 Y, void* Data);
i32 DefaultImageSize(i16 X1, i16 Y1, i16 X2, i16 Y2);
void DefaultPutImage(i16 X, i16 Y, void* Bitmap, u16 BitBlt);
void DefaultGetImage(i16 X1, i16 Y1, i16 X2, i16 Y2, void* Bitmap);
void SetVisualPageDefault(u16 page);
void SetActivePageDefault(u16 page);
void NotInGraphicsMode();
void DirectPutPixelDefault(i16 X, i16 Y);
u16 GetPixelDefault(i16 X, i16 Y);
void PutPixelDefault(i16 X, i16 Y, u16 Color);
void SetRGBPaletteDefault(i16 ColorNum, i16 RedValue, i16 GreenValue, i16 BlueValue);
void GetRGBPaletteDefault(i16 ColorNum, i16& RedValue, i16& GreenValue, i16& BlueValue);
void OutTextXYDefault(i16 x, i16 y, const rt::PStr<255>& TextString);
void CircleDefault(i16 X, i16 Y, u16 Radius);
void SetBkColorDefault(u16 ColorNum);
u16 GetBkColorDefault();
void SetAllPaletteDefault(const ufpgraph::PaletteType& Palette);
void DefaultHooks();
void InitVars();
void res2Mode(i32 x, i32 y, i32 maxColor, i16& driver, i16& mode);
Bool mode2res(i16 modeNr, i32& x, i32& y);
void addmode(const ufpgraph::TModeInfo& mode);
void initmode(ufpgraph::TModeInfo& mode);
ufpgraph::TModeInfo* searchmode(i16 ReqDriver, i16& reqmode);
void SectorPL(i16 x1, i16 x2, i16 y);
i32 max(i32 a, i32 b);
i32 min(i32 a, i32 b);
void PushPoint(i16 x, i16 y);
void PopPoint(i16& x, i16& y);
void AddLinePoints(i16 x1, i16 x2, i16 y);
Bool AlreadyDrawn(i16 x, i16 y);
void CleanUpDrawnList();
rt::PStr<255> ConvertString(const rt::PStr<255>& OrigString);
Bool testfont(Char* p);
i16 Decode(Char byte1, Char byte2, i16& x, i16& y);
i16 unpack(Char* buf, i16 index, ufpgraph::TStrokes& Stroke);
void GetTextPosition(i32& xpos, i32& ypos, const rt::PStr<255>& TextString);
void internDetectGraph(i16& GraphDriver, i16& GraphMode, Bool calledFromInitGraph);
void GraphExitProc();
void InitializeGraph();
u32 VGA6to8(u32 x);
void* ptc_surface_lock();
void ptc_surface_unlock();
void ptc_update();
void* ptc_palette_lock();
void ptc_palette_unlock();
Bool ClipCoords(i16& X, i16& Y);
void ptc_InitPalette16(Bool UseCGAEmuPalette);
void ptc_SetEGAPalette(i16 ColorNum, i16 Color);
void ptc_SetVGAPalette(i16 ColorNum, i16 ARed, i16 AGreen, i16 ABlue);
void ptc_DirectPixelProc_8bpp(i16 X, i16 Y);
void ptc_PutPixelProc_8bpp(i16 X, i16 Y, u16 Color);
u16 ptc_GetPixelProc_8bpp(i16 X, i16 Y);
void ptc_HLineProc_8bpp(i16 x, i16 x2, i16 y);
void ptc_VLineProc_8bpp(i16 x, i16 y, i16 y2);
void ptc_PatternLineProc_8bpp(i16 x1, i16 x2, i16 y);
void ptc_setrgbpaletteproc(i16 ColorNum, i16 RedValue, i16 GreenValue, i16 BlueValue);
void ptc_getrgbpaletteproc(i16 ColorNum, i16& RedValue, i16& GreenValue, i16& BlueValue);
void ptc_PutImageproc_8bpp(i16 X, i16 Y, void* Bitmap, u16 BitBlt);
void PTC_GetImageProc_8bpp(i16 X1, i16 Y1, i16 X2, i16 Y2, void* Bitmap);
void PTC_GetScanlineProc_8bpp(i16 X1, i16 X2, i16 Y, void* Data);
void ptc_Init640x480x16();
void ptc_none();
#pragma pack(push,1)
struct PV {
  void* charmessagehandler;
  void* ExitSave;
  u16 CurrentColor;
  u16 CurrentBkColor;
  i16 CurrentX;
  i16 CurrentY;
  Bool ClipPixels;
  i16 CurrentWriteMode;
  i16 _GraphResult;
  ufpgraph::LineSettingsType LineInfo;
  ufpgraph::FillSettingsType FillSettings;
  ufpgraph::TextSettingsType CurrentTextInfo;
  float CurrentXRatio;
  float CurrentYRatio;
  i16 installedfonts;
  i16 StartXViewPort;
  i16 StartYViewPort;
  i16 ViewWidth;
  i16 ViewHeight;
  Bool IsGraphMode;
  ufpgraph::ArcCoordsType ArcCall;
  i16 IntCurrentMode;
  i16 IntCurrentDriver;
  i16 IntCurrentNewDriver;
  u16 XAspect;
  u16 YAspect;
  i16 MaxX;
  i16 MaxY;
  i32 MaxColor;
  i32 PaletteSize;
  u8 HardwarePages;
  rt::PStr<255> DriverName;
  Bool DirectColor;
  ufpgraph::TModeInfo* ModeList;
  ufpgraph::TNewModeInfo newModeList;
  Bool DirectVideo;
  ufpgraph::TDrawnList* DrawnList;
  ufpgraph::Buffer Buffer;
  ufpgraph::WordArray* s1;
  ufpgraph::WordArray* s2;
  ufpgraph::WordArray* s3;
  rt::Arr<ufpgraph::tfontrec,1,16> fonts;
  ufpgraph::TStrokes Strokes;
  i16 PTCWidth;
  i16 PTCHeight;
  ufpgraph::TVGAPalette VGAPalette;
  ufpgraph::TEGAPalette EGAPalette;
  Bool EGAPaletteEnabled;
  u16 ColorMask;
  i16 CurrentActivePage;
  i16 CurrentCGABkColor;
};
#pragma pack(pop)
static PV pv;
#pragma pack(push,1)
struct PC {
  Bool firstCallOfInitGraph = true;
  rt::Arr<u8,0,7> BitArray = {{1, 2, 4, 8, 16, 32, 64, 128}};
  rt::Arr<u8,0,7> RevbitArray = {{128, 64, 32, 16, 8, 4, 2, 1}};
  rt::Arr<Bool,0,15> LinePatterns = {{true, true, true, true, true, true, true, true, true, true, true, true, true, true, true, true}};
  rt::PStr<255> BGIPath = rt::PStr<255>(rt::lit("."));
  rt::Arr<ufpgraph::TBitMapChar,0,255> DefaultFontData = {{{{0, 0, 0, 0, 0, 0, 0, 0}}, {{126, 129, 165, 129, 189, 153, 129, 126}}, {{126, 255, 219, 255, 195, 231, 255, 126}}, 
        {{108, 254, 254, 254, 124, 56, 16, 0}}, {{16, 56, 124, 254, 124, 56, 16, 0}}, {{56, 124, 56, 254, 254, 124, 56, 124}}, 
        {{16, 16, 56, 124, 254, 124, 56, 124}}, {{0, 0, 24, 60, 60, 24, 0, 0}}, {{255, 255, 231, 195, 195, 231, 255, 255}}, {{0, 60, 102, 66, 66, 102, 60, 0}}, 
        {{255, 195, 153, 189, 189, 153, 195, 255}}, {{15, 7, 15, 125, 204, 204, 204, 120}}, {{60, 102, 102, 102, 60, 24, 126, 24}}, 
        {{63, 51, 63, 48, 48, 112, 240, 224}}, {{127, 99, 127, 99, 99, 103, 230, 192}}, {{153, 90, 60, 231, 231, 60, 90, 153}}, 
        {{128, 224, 248, 254, 248, 224, 128, 0}}, {{2, 14, 62, 254, 62, 14, 2, 0}}, {{24, 60, 126, 24, 24, 126, 60, 24}}, 
        {{102, 102, 102, 102, 102, 0, 102, 0}}, {{127, 219, 219, 123, 27, 27, 27, 0}}, {{62, 99, 56, 108, 108, 56, 204, 120}}, 
        {{0, 0, 0, 0, 126, 126, 126, 0}}, {{24, 60, 126, 24, 126, 60, 24, 255}}, {{24, 60, 126, 24, 24, 24, 24, 0}}, {{24, 24, 24, 24, 126, 60, 24, 0}}, 
        {{0, 24, 12, 254, 12, 24, 0, 0}}, {{0, 48, 96, 254, 96, 48, 0, 0}}, {{0, 0, 192, 192, 192, 254, 0, 0}}, {{0, 36, 102, 255, 102, 36, 0, 0}}, 
        {{0, 24, 60, 126, 255, 255, 0, 0}}, {{0, 255, 255, 126, 60, 24, 0, 0}}, {{0, 0, 0, 0, 0, 0, 0, 0}}, {{48, 120, 120, 120, 48, 0, 48, 0}}, 
        {{108, 108, 108, 0, 0, 0, 0, 0}}, {{108, 108, 254, 108, 254, 108, 108, 0}}, {{48, 124, 192, 120, 12, 248, 48, 0}}, 
        {{0, 198, 204, 24, 48, 102, 198, 0}}, {{56, 108, 56, 118, 220, 204, 118, 0}}, {{96, 96, 192, 0, 0, 0, 0, 0}}, {{24, 48, 96, 96, 96, 48, 24, 0}}, 
        {{96, 48, 24, 24, 24, 48, 96, 0}}, {{0, 102, 60, 255, 60, 102, 0, 0}}, {{0, 48, 48, 252, 48, 48, 0, 0}}, {{0, 0, 0, 0, 0, 48, 48, 96}}, 
        {{0, 0, 0, 252, 0, 0, 0, 0}}, {{0, 0, 0, 0, 0, 48, 48, 0}}, {{6, 12, 24, 48, 96, 192, 128, 0}}, {{124, 198, 198, 198, 198, 198, 124, 0}}, 
        {{48, 112, 48, 48, 48, 48, 252, 0}}, {{120, 204, 12, 56, 96, 204, 252, 0}}, {{120, 204, 12, 56, 12, 204, 120, 0}}, 
        {{28, 60, 108, 204, 254, 12, 30, 0}}, {{252, 192, 248, 12, 12, 204, 120, 0}}, {{56, 96, 192, 248, 204, 204, 120, 0}}, 
        {{252, 204, 12, 24, 48, 48, 48, 0}}, {{120, 204, 204, 120, 204, 204, 120, 0}}, {{120, 204, 204, 124, 12, 24, 112, 0}}, {{0, 48, 48, 0, 0, 48, 48, 0}}, 
        {{0, 48, 48, 0, 0, 48, 48, 96}}, {{24, 48, 96, 192, 96, 48, 24, 0}}, {{0, 0, 252, 0, 0, 252, 0, 0}}, {{96, 48, 24, 12, 24, 48, 96, 0}}, 
        {{120, 204, 12, 24, 48, 0, 48, 0}}, {{124, 198, 222, 222, 222, 192, 120, 0}}, {{56, 108, 198, 198, 254, 198, 198, 0}}, 
        {{252, 198, 198, 252, 198, 198, 252, 0}}, {{124, 198, 198, 192, 192, 198, 124, 0}}, {{248, 204, 198, 198, 198, 204, 248, 0}}, 
        {{254, 192, 192, 252, 192, 192, 254, 0}}, {{254, 192, 192, 252, 192, 192, 192, 0}}, {{124, 198, 192, 206, 198, 198, 126, 0}}, 
        {{198, 198, 198, 254, 198, 198, 198, 0}}, {{120, 48, 48, 48, 48, 48, 120, 0}}, {{30, 6, 6, 6, 198, 198, 124, 0}}, 
        {{198, 204, 216, 240, 216, 204, 198, 0}}, {{192, 192, 192, 192, 192, 192, 254, 0}}, {{198, 238, 254, 214, 198, 198, 198, 0}}, 
        {{198, 230, 246, 222, 206, 198, 198, 0}}, {{124, 198, 198, 198, 198, 198, 124, 0}}, {{252, 198, 198, 252, 192, 192, 192, 0}}, 
        {{124, 198, 198, 198, 198, 198, 124, 6}}, {{252, 198, 198, 252, 198, 198, 198, 0}}, {{120, 204, 96, 48, 24, 204, 120, 0}}, 
        {{252, 48, 48, 48, 48, 48, 48, 0}}, {{198, 198, 198, 198, 198, 198, 124, 0}}, {{198, 198, 198, 198, 198, 108, 56, 0}}, 
        {{198, 198, 198, 214, 254, 238, 198, 0}}, {{198, 198, 108, 56, 108, 198, 198, 0}}, {{195, 195, 102, 60, 24, 24, 24, 0}}, 
        {{254, 12, 24, 48, 96, 192, 254, 0}}, {{60, 48, 48, 48, 48, 48, 60, 0}}, {{192, 96, 48, 24, 12, 6, 3, 0}}, {{60, 12, 12, 12, 12, 12, 60, 0}}, 
        {{0, 56, 108, 198, 0, 0, 0, 0}}, {{0, 0, 0, 0, 0, 0, 0, 255}}, {{48, 48, 24, 0, 0, 0, 0, 0}}, {{0, 0, 124, 6, 126, 198, 126, 0}}, 
        {{192, 192, 252, 198, 198, 230, 220, 0}}, {{0, 0, 124, 198, 192, 192, 126, 0}}, {{6, 6, 126, 198, 198, 206, 118, 0}}, 
        {{0, 0, 124, 198, 254, 192, 126, 0}}, {{30, 48, 124, 48, 48, 48, 48, 0}}, {{0, 0, 126, 198, 206, 118, 6, 124}}, 
        {{192, 192, 252, 198, 198, 198, 198, 0}}, {{24, 0, 56, 24, 24, 24, 60, 0}}, {{24, 0, 56, 24, 24, 24, 24, 240}}, 
        {{192, 192, 204, 216, 240, 216, 204, 0}}, {{56, 24, 24, 24, 24, 24, 60, 0}}, {{0, 0, 204, 254, 214, 198, 198, 0}}, 
        {{0, 0, 252, 198, 198, 198, 198, 0}}, {{0, 0, 124, 198, 198, 198, 124, 0}}, {{0, 0, 252, 198, 198, 230, 220, 192}}, 
        {{0, 0, 126, 198, 198, 206, 118, 6}}, {{0, 0, 110, 112, 96, 96, 96, 0}}, {{0, 0, 124, 192, 124, 6, 252, 0}}, {{48, 48, 124, 48, 48, 48, 28, 0}}, 
        {{0, 0, 198, 198, 198, 198, 126, 0}}, {{0, 0, 198, 198, 198, 108, 56, 0}}, {{0, 0, 198, 198, 214, 254, 108, 0}}, {{0, 0, 198, 108, 56, 108, 198, 0}}, 
        {{0, 0, 198, 198, 206, 118, 6, 124}}, {{0, 0, 252, 24, 48, 96, 252, 0}}, {{28, 48, 48, 224, 48, 48, 28, 0}}, {{24, 24, 24, 0, 24, 24, 24, 0}}, 
        {{224, 48, 48, 28, 48, 48, 224, 0}}, {{118, 220, 0, 0, 0, 0, 0, 0}}, {{0, 16, 56, 108, 198, 198, 254, 0}}, {{120, 204, 192, 204, 120, 24, 12, 120}}, 
        {{0, 204, 0, 204, 204, 204, 126, 0}}, {{28, 0, 120, 204, 252, 192, 120, 0}}, {{126, 195, 60, 6, 62, 102, 63, 0}}, 
        {{204, 0, 120, 12, 124, 204, 126, 0}}, {{224, 0, 120, 12, 124, 204, 126, 0}}, {{48, 48, 120, 12, 124, 204, 126, 0}}, 
        {{0, 0, 120, 192, 192, 120, 12, 56}}, {{126, 195, 60, 102, 126, 96, 60, 0}}, {{204, 0, 120, 204, 252, 192, 120, 0}}, 
        {{224, 0, 120, 204, 252, 192, 120, 0}}, {{204, 0, 112, 48, 48, 48, 120, 0}}, {{124, 198, 56, 24, 24, 24, 60, 0}}, {{224, 0, 112, 48, 48, 48, 120, 0}}, 
        {{198, 56, 108, 198, 254, 198, 198, 0}}, {{48, 48, 0, 120, 204, 252, 204, 0}}, {{28, 0, 252, 96, 120, 96, 252, 0}}, 
        {{0, 0, 127, 12, 127, 204, 127, 0}}, {{62, 108, 204, 254, 204, 204, 206, 0}}, {{120, 204, 0, 120, 204, 204, 120, 0}}, 
        {{0, 204, 0, 120, 204, 204, 120, 0}}, {{0, 224, 0, 120, 204, 204, 120, 0}}, {{120, 204, 0, 204, 204, 204, 126, 0}}, 
        {{0, 224, 0, 204, 204, 204, 126, 0}}, {{0, 204, 0, 204, 204, 124, 12, 248}}, {{195, 24, 60, 102, 102, 60, 24, 0}}, 
        {{204, 0, 204, 204, 204, 204, 120, 0}}, {{24, 24, 126, 192, 192, 126, 24, 24}}, {{56, 108, 100, 240, 96, 230, 252, 0}}, 
        {{204, 204, 120, 252, 48, 252, 48, 48}}, {{248, 204, 204, 250, 198, 207, 198, 199}}, {{14, 27, 24, 60, 24, 24, 216, 112}}, 
        {{28, 0, 120, 12, 124, 204, 126, 0}}, {{56, 0, 112, 48, 48, 48, 120, 0}}, {{0, 28, 0, 120, 204, 204, 120, 0}}, {{0, 28, 0, 204, 204, 204, 126, 0}}, 
        {{0, 248, 0, 248, 204, 204, 204, 0}}, {{252, 0, 204, 236, 252, 220, 204, 0}}, {{60, 108, 108, 62, 0, 126, 0, 0}}, {{56, 108, 108, 56, 0, 124, 0, 0}}, 
        {{48, 0, 48, 96, 192, 204, 120, 0}}, {{0, 0, 0, 252, 192, 192, 0, 0}}, {{0, 0, 0, 252, 12, 12, 0, 0}}, {{195, 198, 204, 222, 51, 102, 204, 15}}, 
        {{195, 198, 204, 219, 55, 111, 207, 3}}, {{24, 24, 0, 24, 24, 24, 24, 0}}, {{0, 51, 102, 204, 102, 51, 0, 0}}, {{0, 204, 102, 51, 102, 204, 0, 0}}, 
        {{34, 136, 34, 136, 34, 136, 34, 136}}, {{85, 170, 85, 170, 85, 170, 85, 170}}, {{219, 119, 219, 238, 219, 119, 219, 238}}, 
        {{24, 24, 24, 24, 24, 24, 24, 24}}, {{24, 24, 24, 24, 248, 24, 24, 24}}, {{24, 24, 248, 24, 248, 24, 24, 24}}, {{54, 54, 54, 54, 246, 54, 54, 54}}, 
        {{0, 0, 0, 0, 254, 54, 54, 54}}, {{0, 0, 248, 24, 248, 24, 24, 24}}, {{54, 54, 246, 6, 246, 54, 54, 54}}, {{54, 54, 54, 54, 54, 54, 54, 54}}, 
        {{0, 0, 254, 6, 246, 54, 54, 54}}, {{54, 54, 246, 6, 254, 0, 0, 0}}, {{54, 54, 54, 54, 254, 0, 0, 0}}, {{24, 24, 248, 24, 248, 0, 0, 0}}, 
        {{0, 0, 0, 0, 248, 24, 24, 24}}, {{24, 24, 24, 24, 31, 0, 0, 0}}, {{24, 24, 24, 24, 255, 0, 0, 0}}, {{0, 0, 0, 0, 255, 24, 24, 24}}, 
        {{24, 24, 24, 24, 31, 24, 24, 24}}, {{0, 0, 0, 0, 255, 0, 0, 0}}, {{24, 24, 24, 24, 255, 24, 24, 24}}, {{24, 24, 31, 24, 31, 24, 24, 24}}, 
        {{54, 54, 54, 54, 55, 54, 54, 54}}, {{54, 54, 55, 48, 63, 0, 0, 0}}, {{0, 0, 63, 48, 55, 54, 54, 54}}, {{54, 54, 247, 0, 255, 0, 0, 0}}, 
        {{0, 0, 255, 0, 247, 54, 54, 54}}, {{54, 54, 55, 48, 55, 54, 54, 54}}, {{0, 0, 255, 0, 255, 0, 0, 0}}, {{54, 54, 247, 0, 247, 54, 54, 54}}, 
        {{24, 24, 255, 0, 255, 0, 0, 0}}, {{54, 54, 54, 54, 255, 0, 0, 0}}, {{0, 0, 255, 0, 255, 24, 24, 24}}, {{0, 0, 0, 0, 255, 54, 54, 54}}, 
        {{54, 54, 54, 54, 63, 0, 0, 0}}, {{24, 24, 31, 24, 31, 0, 0, 0}}, {{0, 0, 31, 24, 31, 24, 24, 24}}, {{0, 0, 0, 0, 63, 54, 54, 54}}, 
        {{54, 54, 54, 54, 255, 54, 54, 54}}, {{24, 24, 255, 24, 255, 24, 24, 24}}, {{24, 24, 24, 24, 248, 0, 0, 0}}, {{0, 0, 0, 0, 31, 24, 24, 24}}, 
        {{255, 255, 255, 255, 255, 255, 255, 255}}, {{0, 0, 0, 0, 255, 255, 255, 255}}, {{240, 240, 240, 240, 240, 240, 240, 240}}, 
        {{15, 15, 15, 15, 15, 15, 15, 15}}, {{255, 255, 255, 255, 0, 0, 0, 0}}, {{0, 0, 118, 220, 200, 220, 118, 0}}, {{0, 120, 204, 248, 204, 248, 192, 192}}, 
        {{0, 252, 204, 192, 192, 192, 192, 0}}, {{0, 254, 108, 108, 108, 108, 108, 0}}, {{252, 204, 96, 48, 96, 204, 252, 0}}, 
        {{0, 0, 126, 216, 216, 216, 112, 0}}, {{0, 102, 102, 102, 102, 124, 96, 192}}, {{0, 118, 220, 24, 24, 24, 24, 0}}, 
        {{252, 48, 120, 204, 204, 120, 48, 252}}, {{56, 108, 198, 254, 198, 108, 56, 0}}, {{56, 108, 198, 198, 108, 108, 238, 0}}, 
        {{28, 48, 24, 124, 204, 204, 120, 0}}, {{0, 0, 126, 219, 219, 126, 0, 0}}, {{6, 12, 126, 219, 219, 126, 96, 192}}, 
        {{56, 96, 192, 248, 192, 96, 56, 0}}, {{120, 204, 204, 204, 204, 204, 204, 0}}, {{0, 252, 0, 252, 0, 252, 0, 0}}, {{48, 48, 252, 48, 48, 0, 252, 0}}, 
        {{96, 48, 24, 48, 96, 0, 252, 0}}, {{24, 48, 96, 48, 24, 0, 252, 0}}, {{14, 27, 27, 24, 24, 24, 24, 24}}, {{24, 24, 24, 24, 24, 216, 216, 112}}, 
        {{48, 48, 0, 252, 0, 48, 48, 0}}, {{0, 118, 220, 0, 118, 220, 0, 0}}, {{56, 108, 108, 56, 0, 0, 0, 0}}, {{0, 0, 0, 24, 24, 0, 0, 0}}, 
        {{0, 0, 0, 0, 24, 0, 0, 0}}, {{15, 12, 12, 12, 236, 108, 60, 28}}, {{120, 108, 108, 108, 108, 0, 0, 0}}, {{112, 24, 48, 96, 120, 0, 0, 0}}, 
        {{0, 0, 60, 60, 60, 60, 0, 0}}, {{0, 0, 0, 0, 0, 0, 0, 0}}}};
  rt::Arr<ufpgraph::RGBRec,0,255> DefaultColors = {{{.Red = 0, .Green = 0, .Blue = 0}, {.Red = 0, .Green = 0, .Blue = 168}, {.Red = 0, .Green = 168, .Blue = 0}, {.Red = 0, .Green = 168, .Blue = 168}, 
        {.Red = 168, .Green = 0, .Blue = 0}, {.Red = 168, .Green = 0, .Blue = 168}, {.Red = 168, .Green = 84, .Blue = 0}, 
        {.Red = 168, .Green = 168, .Blue = 168}, {.Red = 84, .Green = 84, .Blue = 84}, {.Red = 84, .Green = 84, .Blue = 252}, 
        {.Red = 84, .Green = 252, .Blue = 84}, {.Red = 84, .Green = 252, .Blue = 252}, {.Red = 252, .Green = 84, .Blue = 84}, 
        {.Red = 252, .Green = 84, .Blue = 252}, {.Red = 252, .Green = 252, .Blue = 84}, {.Red = 252, .Green = 252, .Blue = 252}, 
        {.Red = 0, .Green = 0, .Blue = 0}, {.Red = 20, .Green = 20, .Blue = 20}, {.Red = 32, .Green = 32, .Blue = 32}, {.Red = 44, .Green = 44, .Blue = 44}, 
        {.Red = 56, .Green = 56, .Blue = 56}, {.Red = 68, .Green = 68, .Blue = 68}, {.Red = 80, .Green = 80, .Blue = 80}, {.Red = 96, .Green = 96, .Blue = 96}, 
        {.Red = 112, .Green = 112, .Blue = 112}, {.Red = 128, .Green = 128, .Blue = 128}, {.Red = 144, .Green = 144, .Blue = 144}, 
        {.Red = 160, .Green = 160, .Blue = 160}, {.Red = 180, .Green = 180, .Blue = 180}, {.Red = 200, .Green = 200, .Blue = 200}, 
        {.Red = 224, .Green = 224, .Blue = 224}, {.Red = 252, .Green = 252, .Blue = 252}, {.Red = 0, .Green = 0, .Blue = 252}, 
        {.Red = 64, .Green = 0, .Blue = 252}, {.Red = 124, .Green = 0, .Blue = 252}, {.Red = 188, .Green = 0, .Blue = 252}, 
        {.Red = 252, .Green = 0, .Blue = 252}, {.Red = 252, .Green = 0, .Blue = 188}, {.Red = 252, .Green = 0, .Blue = 124}, 
        {.Red = 252, .Green = 0, .Blue = 64}, {.Red = 252, .Green = 0, .Blue = 0}, {.Red = 252, .Green = 64, .Blue = 0}, {.Red = 252, .Green = 124, .Blue = 0}, 
        {.Red = 252, .Green = 188, .Blue = 0}, {.Red = 252, .Green = 252, .Blue = 0}, {.Red = 188, .Green = 252, .Blue = 0}, 
        {.Red = 124, .Green = 252, .Blue = 0}, {.Red = 64, .Green = 252, .Blue = 0}, {.Red = 0, .Green = 252, .Blue = 0}, {.Red = 0, .Green = 252, .Blue = 64}, 
        {.Red = 0, .Green = 252, .Blue = 124}, {.Red = 0, .Green = 252, .Blue = 188}, {.Red = 0, .Green = 252, .Blue = 252}, 
        {.Red = 0, .Green = 188, .Blue = 252}, {.Red = 0, .Green = 124, .Blue = 252}, {.Red = 0, .Green = 64, .Blue = 252}, 
        {.Red = 124, .Green = 124, .Blue = 252}, {.Red = 156, .Green = 124, .Blue = 252}, {.Red = 188, .Green = 124, .Blue = 252}, 
        {.Red = 220, .Green = 124, .Blue = 252}, {.Red = 252, .Green = 124, .Blue = 252}, {.Red = 252, .Green = 124, .Blue = 220}, 
        {.Red = 252, .Green = 124, .Blue = 188}, {.Red = 252, .Green = 124, .Blue = 156}, {.Red = 252, .Green = 124, .Blue = 124}, 
        {.Red = 252, .Green = 156, .Blue = 124}, {.Red = 252, .Green = 188, .Blue = 124}, {.Red = 252, .Green = 220, .Blue = 124}, 
        {.Red = 252, .Green = 252, .Blue = 124}, {.Red = 220, .Green = 252, .Blue = 124}, {.Red = 188, .Green = 252, .Blue = 124}, 
        {.Red = 156, .Green = 252, .Blue = 124}, {.Red = 124, .Green = 252, .Blue = 124}, {.Red = 124, .Green = 252, .Blue = 156}, 
        {.Red = 124, .Green = 252, .Blue = 188}, {.Red = 124, .Green = 252, .Blue = 220}, {.Red = 124, .Green = 252, .Blue = 252}, 
        {.Red = 124, .Green = 220, .Blue = 252}, {.Red = 124, .Green = 188, .Blue = 252}, {.Red = 124, .Green = 156, .Blue = 252}, 
        {.Red = 180, .Green = 180, .Blue = 252}, {.Red = 196, .Green = 180, .Blue = 252}, {.Red = 216, .Green = 180, .Blue = 252}, 
        {.Red = 232, .Green = 180, .Blue = 252}, {.Red = 252, .Green = 180, .Blue = 252}, {.Red = 252, .Green = 180, .Blue = 232}, 
        {.Red = 252, .Green = 180, .Blue = 216}, {.Red = 252, .Green = 180, .Blue = 196}, {.Red = 252, .Green = 180, .Blue = 180}, 
        {.Red = 252, .Green = 196, .Blue = 180}, {.Red = 252, .Green = 216, .Blue = 180}, {.Red = 252, .Green = 232, .Blue = 180}, 
        {.Red = 252, .Green = 252, .Blue = 180}, {.Red = 232, .Green = 252, .Blue = 180}, {.Red = 216, .Green = 252, .Blue = 180}, 
        {.Red = 196, .Green = 252, .Blue = 180}, {.Red = 180, .Green = 252, .Blue = 180}, {.Red = 180, .Green = 252, .Blue = 196}, 
        {.Red = 180, .Green = 252, .Blue = 216}, {.Red = 180, .Green = 252, .Blue = 232}, {.Red = 180, .Green = 252, .Blue = 252}, 
        {.Red = 180, .Green = 232, .Blue = 252}, {.Red = 180, .Green = 216, .Blue = 252}, {.Red = 180, .Green = 196, .Blue = 252}, 
        {.Red = 0, .Green = 0, .Blue = 112}, {.Red = 28, .Green = 0, .Blue = 112}, {.Red = 56, .Green = 0, .Blue = 112}, {.Red = 84, .Green = 0, .Blue = 112}, 
        {.Red = 112, .Green = 0, .Blue = 112}, {.Red = 112, .Green = 0, .Blue = 84}, {.Red = 112, .Green = 0, .Blue = 56}, 
        {.Red = 112, .Green = 0, .Blue = 28}, {.Red = 112, .Green = 0, .Blue = 0}, {.Red = 112, .Green = 28, .Blue = 0}, {.Red = 112, .Green = 56, .Blue = 0}, 
        {.Red = 112, .Green = 84, .Blue = 0}, {.Red = 112, .Green = 112, .Blue = 0}, {.Red = 84, .Green = 112, .Blue = 0}, 
        {.Red = 56, .Green = 112, .Blue = 0}, {.Red = 28, .Green = 112, .Blue = 0}, {.Red = 0, .Green = 112, .Blue = 0}, {.Red = 0, .Green = 112, .Blue = 28}, 
        {.Red = 0, .Green = 112, .Blue = 56}, {.Red = 0, .Green = 112, .Blue = 84}, {.Red = 0, .Green = 112, .Blue = 112}, 
        {.Red = 0, .Green = 84, .Blue = 112}, {.Red = 0, .Green = 56, .Blue = 112}, {.Red = 0, .Green = 28, .Blue = 112}, 
        {.Red = 56, .Green = 56, .Blue = 112}, {.Red = 68, .Green = 56, .Blue = 112}, {.Red = 84, .Green = 56, .Blue = 112}, 
        {.Red = 96, .Green = 56, .Blue = 112}, {.Red = 112, .Green = 56, .Blue = 112}, {.Red = 112, .Green = 56, .Blue = 96}, 
        {.Red = 112, .Green = 56, .Blue = 84}, {.Red = 112, .Green = 56, .Blue = 68}, {.Red = 112, .Green = 56, .Blue = 56}, 
        {.Red = 112, .Green = 68, .Blue = 56}, {.Red = 112, .Green = 84, .Blue = 56}, {.Red = 112, .Green = 96, .Blue = 56}, 
        {.Red = 112, .Green = 112, .Blue = 56}, {.Red = 96, .Green = 112, .Blue = 56}, {.Red = 84, .Green = 112, .Blue = 56}, 
        {.Red = 68, .Green = 112, .Blue = 56}, {.Red = 56, .Green = 112, .Blue = 56}, {.Red = 56, .Green = 112, .Blue = 68}, 
        {.Red = 56, .Green = 112, .Blue = 84}, {.Red = 56, .Green = 112, .Blue = 96}, {.Red = 56, .Green = 112, .Blue = 112}, 
        {.Red = 56, .Green = 96, .Blue = 112}, {.Red = 56, .Green = 84, .Blue = 112}, {.Red = 56, .Green = 68, .Blue = 112}, 
        {.Red = 80, .Green = 80, .Blue = 112}, {.Red = 88, .Green = 80, .Blue = 112}, {.Red = 96, .Green = 80, .Blue = 112}, 
        {.Red = 104, .Green = 80, .Blue = 112}, {.Red = 112, .Green = 80, .Blue = 112}, {.Red = 112, .Green = 80, .Blue = 104}, 
        {.Red = 112, .Green = 80, .Blue = 96}, {.Red = 112, .Green = 80, .Blue = 88}, {.Red = 112, .Green = 80, .Blue = 80}, 
        {.Red = 112, .Green = 88, .Blue = 80}, {.Red = 112, .Green = 96, .Blue = 80}, {.Red = 112, .Green = 104, .Blue = 80}, 
        {.Red = 112, .Green = 112, .Blue = 80}, {.Red = 104, .Green = 112, .Blue = 80}, {.Red = 96, .Green = 112, .Blue = 80}, 
        {.Red = 88, .Green = 112, .Blue = 80}, {.Red = 80, .Green = 112, .Blue = 80}, {.Red = 80, .Green = 112, .Blue = 88}, 
        {.Red = 80, .Green = 112, .Blue = 96}, {.Red = 80, .Green = 112, .Blue = 104}, {.Red = 80, .Green = 112, .Blue = 112}, 
        {.Red = 80, .Green = 104, .Blue = 112}, {.Red = 80, .Green = 96, .Blue = 112}, {.Red = 80, .Green = 88, .Blue = 112}, 
        {.Red = 0, .Green = 0, .Blue = 64}, {.Red = 16, .Green = 0, .Blue = 64}, {.Red = 32, .Green = 0, .Blue = 64}, {.Red = 48, .Green = 0, .Blue = 64}, 
        {.Red = 64, .Green = 0, .Blue = 64}, {.Red = 64, .Green = 0, .Blue = 48}, {.Red = 64, .Green = 0, .Blue = 32}, {.Red = 64, .Green = 0, .Blue = 16}, 
        {.Red = 64, .Green = 0, .Blue = 0}, {.Red = 64, .Green = 16, .Blue = 0}, {.Red = 64, .Green = 32, .Blue = 0}, {.Red = 64, .Green = 48, .Blue = 0}, 
        {.Red = 64, .Green = 64, .Blue = 0}, {.Red = 48, .Green = 64, .Blue = 0}, {.Red = 32, .Green = 64, .Blue = 0}, {.Red = 16, .Green = 64, .Blue = 0}, 
        {.Red = 0, .Green = 64, .Blue = 0}, {.Red = 0, .Green = 64, .Blue = 16}, {.Red = 0, .Green = 64, .Blue = 32}, {.Red = 0, .Green = 64, .Blue = 48}, 
        {.Red = 0, .Green = 64, .Blue = 64}, {.Red = 0, .Green = 48, .Blue = 64}, {.Red = 0, .Green = 32, .Blue = 64}, {.Red = 0, .Green = 16, .Blue = 64}, 
        {.Red = 32, .Green = 32, .Blue = 64}, {.Red = 40, .Green = 32, .Blue = 64}, {.Red = 48, .Green = 32, .Blue = 64}, {.Red = 56, .Green = 32, .Blue = 64}, 
        {.Red = 64, .Green = 32, .Blue = 64}, {.Red = 64, .Green = 32, .Blue = 56}, {.Red = 64, .Green = 32, .Blue = 48}, {.Red = 64, .Green = 32, .Blue = 40}, 
        {.Red = 64, .Green = 32, .Blue = 32}, {.Red = 64, .Green = 40, .Blue = 32}, {.Red = 64, .Green = 48, .Blue = 32}, {.Red = 64, .Green = 56, .Blue = 32}, 
        {.Red = 64, .Green = 64, .Blue = 32}, {.Red = 56, .Green = 64, .Blue = 32}, {.Red = 48, .Green = 64, .Blue = 32}, {.Red = 40, .Green = 64, .Blue = 32}, 
        {.Red = 32, .Green = 64, .Blue = 32}, {.Red = 32, .Green = 64, .Blue = 40}, {.Red = 32, .Green = 64, .Blue = 48}, {.Red = 32, .Green = 64, .Blue = 56}, 
        {.Red = 32, .Green = 64, .Blue = 64}, {.Red = 32, .Green = 56, .Blue = 64}, {.Red = 32, .Green = 48, .Blue = 64}, {.Red = 32, .Green = 40, .Blue = 64}, 
        {.Red = 44, .Green = 44, .Blue = 64}, {.Red = 48, .Green = 44, .Blue = 64}, {.Red = 52, .Green = 44, .Blue = 64}, {.Red = 60, .Green = 44, .Blue = 64}, 
        {.Red = 64, .Green = 44, .Blue = 64}, {.Red = 64, .Green = 44, .Blue = 60}, {.Red = 64, .Green = 44, .Blue = 52}, {.Red = 64, .Green = 44, .Blue = 48}, 
        {.Red = 64, .Green = 44, .Blue = 44}, {.Red = 64, .Green = 48, .Blue = 44}, {.Red = 64, .Green = 52, .Blue = 44}, {.Red = 64, .Green = 60, .Blue = 44}, 
        {.Red = 64, .Green = 64, .Blue = 44}, {.Red = 60, .Green = 64, .Blue = 44}, {.Red = 52, .Green = 64, .Blue = 44}, {.Red = 48, .Green = 64, .Blue = 44}, 
        {.Red = 44, .Green = 64, .Blue = 44}, {.Red = 44, .Green = 64, .Blue = 48}, {.Red = 44, .Green = 64, .Blue = 52}, {.Red = 44, .Green = 64, .Blue = 60}, 
        {.Red = 44, .Green = 64, .Blue = 64}, {.Red = 44, .Green = 60, .Blue = 64}, {.Red = 44, .Green = 52, .Blue = 64}, {.Red = 44, .Green = 48, .Blue = 64}, 
        {.Red = 0, .Green = 0, .Blue = 0}, {.Red = 0, .Green = 0, .Blue = 0}, {.Red = 0, .Green = 0, .Blue = 0}, {.Red = 0, .Green = 0, .Blue = 0}, 
        {.Red = 0, .Green = 0, .Blue = 0}, {.Red = 0, .Green = 0, .Blue = 0}, {.Red = 0, .Green = 0, .Blue = 0}, {.Red = 0, .Green = 0, .Blue = 0}}};
  ufpgraph::TVGAPalette DefaultVGA16Palette = {{{{0, 0, 0}}, {{0, 0, 42}}, {{0, 42, 0}}, {{0, 42, 42}}, {{42, 0, 0}}, {{42, 0, 42}}, {{42, 42, 0}}, {{42, 42, 42}}, {{0, 0, 21}}, {{0, 0, 63}}, 
        {{0, 42, 21}}, {{0, 42, 63}}, {{42, 0, 21}}, {{42, 0, 63}}, {{42, 42, 21}}, {{42, 42, 63}}, {{0, 21, 0}}, {{0, 21, 42}}, {{0, 63, 0}}, {{0, 63, 42}}, 
        {{42, 21, 0}}, {{42, 21, 42}}, {{42, 63, 0}}, {{42, 63, 42}}, {{0, 21, 21}}, {{0, 21, 63}}, {{0, 63, 21}}, {{0, 63, 63}}, {{42, 21, 21}}, 
        {{42, 21, 63}}, {{42, 63, 21}}, {{42, 63, 63}}, {{21, 0, 0}}, {{21, 0, 42}}, {{21, 42, 0}}, {{21, 42, 42}}, {{63, 0, 0}}, {{63, 0, 42}}, {{63, 42, 0}}, 
        {{63, 42, 42}}, {{21, 0, 21}}, {{21, 0, 63}}, {{21, 42, 21}}, {{21, 42, 63}}, {{63, 0, 21}}, {{63, 0, 63}}, {{63, 42, 21}}, {{63, 42, 63}}, 
        {{21, 21, 0}}, {{21, 21, 42}}, {{21, 63, 0}}, {{21, 63, 42}}, {{63, 21, 0}}, {{63, 21, 42}}, {{63, 63, 0}}, {{63, 63, 42}}, {{21, 21, 21}}, 
        {{21, 21, 63}}, {{21, 63, 21}}, {{21, 63, 63}}, {{63, 21, 21}}, {{63, 21, 63}}, {{63, 63, 21}}, {{63, 63, 63}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}}};
  ufpgraph::TVGAPalette DefaultVGA16Palette_CGAEmu = {{{{0, 0, 0}}, {{0, 0, 42}}, {{0, 42, 0}}, {{0, 42, 42}}, {{42, 0, 0}}, {{42, 0, 42}}, {{42, 21, 0}}, {{42, 42, 42}}, {{0, 0, 0}}, {{0, 0, 42}}, 
        {{0, 42, 0}}, {{0, 42, 42}}, {{42, 0, 0}}, {{42, 0, 42}}, {{42, 21, 0}}, {{42, 42, 42}}, {{21, 21, 21}}, {{21, 21, 63}}, {{21, 63, 21}}, 
        {{21, 63, 63}}, {{63, 21, 21}}, {{63, 21, 63}}, {{63, 63, 21}}, {{63, 63, 63}}, {{21, 21, 21}}, {{21, 21, 63}}, {{21, 63, 21}}, {{21, 63, 63}}, 
        {{63, 21, 21}}, {{63, 21, 63}}, {{63, 63, 21}}, {{63, 63, 63}}, {{0, 0, 0}}, {{0, 0, 42}}, {{0, 42, 0}}, {{0, 42, 42}}, {{42, 0, 0}}, {{42, 0, 42}}, 
        {{42, 21, 0}}, {{42, 42, 42}}, {{0, 0, 0}}, {{0, 0, 42}}, {{0, 42, 0}}, {{0, 42, 42}}, {{42, 0, 0}}, {{42, 0, 42}}, {{42, 21, 0}}, {{42, 42, 42}}, 
        {{21, 21, 21}}, {{21, 21, 63}}, {{21, 63, 21}}, {{21, 63, 63}}, {{63, 21, 21}}, {{63, 21, 63}}, {{63, 63, 21}}, {{63, 63, 63}}, {{21, 21, 21}}, 
        {{21, 21, 63}}, {{21, 63, 21}}, {{21, 63, 63}}, {{63, 21, 21}}, {{63, 21, 63}}, {{63, 63, 21}}, {{63, 63, 63}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, {{0, 0, 0}}, 
        {{0, 0, 0}}, {{0, 0, 0}}}};
  ufpgraph::TEGAPalette DefaultEGAPalette = {{0, 1, 2, 3, 4, 5, 20, 7, 56, 57, 58, 59, 60, 61, 62, 63}};
  ufpgraph::TEGAPalette DefaultEGAPalette_200 = {{0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23}};
};
#pragma pack(pop)
static PC pc;

// Top window
// 0 = in window
struct LineClipped_F {
  i16& x1;
  i16& y1;
  i16& x2;
  i16& y2;
  i16 xmin;
  i16 ymin;
  i16 xmax;
  i16 ymax;
  i32 code1;
  i32 code2;
  i32 code;
  i16 newx;
  i16 newy;
  Bool done;
  Bool LineClipped_r;
  i32 outcode(i16 x, i16 y) {
    i32 code;
    i32 outcode_r;
    code = 0;
    if (x < xmin) {
      code = code | ufpgraph::LEFT;
    } else if (x > xmax) {
      code = code | ufpgraph::RIGHT;
    }
    if (y > ymax) {
      code = code | ufpgraph::BOTTOM;
    } else if (y < ymin) {
      code = code | ufpgraph::TOP;
    }
    outcode_r = code;
    return outcode_r;
  }
  Bool run() {
    done = false;
    code1 = outcode(x1, y1);
    code2 = outcode(x2, y2);
    while (!done) {
      // Accept trivially
      // both points are in window
      if (code1 == 0 && code2 == 0) {
        done = true;
        LineClipped_r = false;
        return LineClipped_r;
      } else {
        // Reject trivially
        // Neither points are in window
        if ((code1 & code2) != 0) {
          done = true;
          LineClipped_r = true;
          return LineClipped_r;
        } else {
          // Some points are partially out of the window
          // find the new end point of the lines...
          if (code1 == 0) {
            code = code2;
          } else {
            code = code1;
          }
          if ((code & ufpgraph::LEFT) != 0) {
            newy = y1 + rt::idiv((i64)(y2 - y1) * (xmin - x1), x2 - x1);
            newx = xmin;
          } else if ((code & ufpgraph::RIGHT) != 0) {
            newy = y1 + rt::idiv((i64)(y2 - y1) * (xmax - x1), x2 - x1);
            newx = xmax;
          } else if ((code & ufpgraph::BOTTOM) != 0) {
            newx = x1 + rt::idiv((i64)(x2 - x1) * (ymax - y1), y2 - y1);
            newy = ymax;
          } else if ((code & ufpgraph::TOP) != 0) {
            newx = x1 + rt::idiv((i64)(x2 - x1) * (ymin - y1), y2 - y1);
            newy = ymin;
          }
          if (code1 == code) {
            x1 = newx;
            y1 = newy;
            code1 = outcode(x1, y1);
          } else {
            x2 = newx;
            y2 = newy;
            code2 = outcode(x2, y2);
          }
        }
      }
    }
    LineClipped_r = false;
    return LineClipped_r;
  }
};
Bool LineClipped(i16& x1, i16& y1, i16& x2, i16& y2, i16 xmin, i16 ymin, i16 xmax, i16 ymax) {
  LineClipped_F f_{x1, y1, x2, y2, xmin, ymin, xmax, ymax};
  return f_.run();
}

// Direct access to video memory?
// --------------------------------------------------------------------------
// LINE AND LINE RELATED ROUTINES
// --------------------------------------------------------------------------
void HLineDefault(i16 x, i16 x2, i16 y) {
  i16 xtmp;
  // must we swap the values?
  if (x >= x2) {
    xtmp = x2;
    x2 = x;
    x = xtmp;
  }
  // First convert to global coordinates
  x = x + ufpgraph::pv.StartXViewPort;
  x2 = x2 + ufpgraph::pv.StartXViewPort;
  y = y + ufpgraph::pv.StartYViewPort;
  if (ufpgraph::pv.ClipPixels) {
    if (ufpgraph::LineClipped(x, y, x2, y, ufpgraph::pv.StartXViewPort, ufpgraph::pv.StartYViewPort, ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth, ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight)) {
      return;
    }
  }
  for (rt::Up f1(x, x, x2); f1.go; f1.next()) {
    ufpgraph::v.DirectPutPixel(x, y);
  }
}

void VLineDefault(i16 x, i16 y, i16 y2) {
  i16 ytmp;
  // must we swap the values?
  if (y >= y2) {
    ytmp = y2;
    y2 = y;
    y = ytmp;
  }
  // First convert to global coordinates
  x = x + ufpgraph::pv.StartXViewPort;
  y2 = y2 + ufpgraph::pv.StartYViewPort;
  y = y + ufpgraph::pv.StartYViewPort;
  if (ufpgraph::pv.ClipPixels) {
    if (ufpgraph::LineClipped(x, y, x, y2, ufpgraph::pv.StartXViewPort, ufpgraph::pv.StartYViewPort, ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth, ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight)) {
      return;
    }
  }
  for (rt::Up f2(y, y, y2); f2.go; f2.next()) {
    ufpgraph::v.DirectPutPixel(x, y);
  }
}

void DirectPutPixelClip(i16 x, i16 y) {
  if (!ufpgraph::pv.ClipPixels || (x >= ufpgraph::pv.StartXViewPort && x <= ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth && y >= ufpgraph::pv.StartYViewPort && y <= ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight)) {
    ufpgraph::v.DirectPutPixel(x, y);
  }
}

void LineDefault(i16 X1, i16 Y1, i16 X2, i16 Y2) {
  i16 X;
  i16 Y;
  i16 deltax;
  i16 deltay;
  i16 d;
  i16 dinc1;
  i16 dinc2;
  i16 xinc1;
  i16 xinc2;
  i16 yinc1;
  i16 yinc2;
  i16 i;
  Bool Flag;
  i16 NumPixels;
  i16 PixelCount;
  u16 OldCurrentColor;
  i16 swtmp;
  i16 TmpNumPixels;
  // ******************************************
  // SOLID LINES
  // ******************************************
  if (ufpgraph::pv.LineInfo.linestyle == ufpgraph::SolidLn) {
    // we separate normal and thick width for speed
    // and because it would not be 100% compatible
    // with the TP graph unit otherwise
    if (Y1 == Y2) {
      // ******************************************
      // SOLID LINES HORIZONTAL
      // ******************************************
      if (ufpgraph::pv.LineInfo.thickness == ufpgraph::NormWidth) {
        ufpgraph::v.HLine(X1, X2, Y2);
      } else {
        // thick width
        ufpgraph::v.HLine(X1, X2, Y2 - 1);
        ufpgraph::v.HLine(X1, X2, Y2);
        ufpgraph::v.HLine(X1, X2, Y2 + 1);
      }
    } else if (X1 == X2) {
      // ******************************************
      // SOLID LINES VERTICAL
      // ******************************************
      if (ufpgraph::pv.LineInfo.thickness == ufpgraph::NormWidth) {
        ufpgraph::v.VLine(X1, Y1, Y2);
      } else {
        // thick width
        ufpgraph::v.VLine(X1 - 1, Y1, Y2);
        ufpgraph::v.VLine(X1, Y1, Y2);
        ufpgraph::v.VLine(X1 + 1, Y1, Y2);
      }
    } else {
      // Convert to global coordinates.
      X1 = X1 + ufpgraph::pv.StartXViewPort;
      X2 = X2 + ufpgraph::pv.StartXViewPort;
      Y1 = Y1 + ufpgraph::pv.StartYViewPort;
      Y2 = Y2 + ufpgraph::pv.StartYViewPort;
      // if fully clipped then exit...
      if (ufpgraph::pv.ClipPixels) {
        if (ufpgraph::LineClipped(X1, Y1, X2, Y2, ufpgraph::pv.StartXViewPort, ufpgraph::pv.StartYViewPort, ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth, ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight)) {
          return;
        }
      }
      // ******************************************
      // SLOPED SOLID LINES
      // ******************************************
      OldCurrentColor = ufpgraph::pv.CurrentColor;
      // Calculate deltax and deltay for initialisation
      deltax = rt::abs64(X2 - X1);
      deltay = rt::abs64(Y2 - Y1);
      // Initialize all vars based on which is the independent variable
      if (deltax >= deltay) {
        Flag = false;
        // x is independent variable
        NumPixels = deltax + 1;
        d = 2 * deltay - deltax;
        dinc1 = rt::shls(deltay, 1);
        dinc2 = rt::shl64(deltay - deltax, 1);
        xinc1 = 1;
        xinc2 = 1;
        yinc1 = 0;
        yinc2 = 1;
      } else {
        Flag = true;
        // y is independent variable
        NumPixels = deltay + 1;
        d = 2 * deltax - deltay;
        dinc1 = rt::shls(deltax, 1);
        dinc2 = rt::shl64(deltax - deltay, 1);
        xinc1 = 0;
        xinc2 = 1;
        yinc1 = 1;
        yinc2 = 1;
      }
      // Make sure x and y move in the right directions
      if (X1 > X2) {
        xinc1 = -xinc1;
        xinc2 = -xinc2;
      }
      if (Y1 > Y2) {
        yinc1 = -yinc1;
        yinc2 = -yinc2;
      }
      // Start drawing at <x1, y1>
      X = X1;
      Y = Y1;
      if (ufpgraph::pv.LineInfo.thickness == ufpgraph::NormWidth) {
        // Draw the pixels
        for (rt::Up f3(i, 1, NumPixels); f3.go; f3.next()) {
          ufpgraph::v.DirectPutPixel(X, Y);
          if (d < 0) {
            d = d + dinc1;
            X = X + xinc1;
            Y = Y + yinc1;
          } else {
            d = d + dinc2;
            X = X + xinc2;
            Y = Y + yinc2;
          }
          ufpgraph::pv.CurrentColor = OldCurrentColor;
        }
      } else {
        // Thick width lines
        // Draw the pixels
        for (rt::Up f4(i, 1, NumPixels); f4.go; f4.next()) {
          // all depending on the slope, we can determine
          // in what direction the extra width pixels will be put
          if (Flag) {
            ufpgraph::DirectPutPixelClip(X - 1, Y);
            ufpgraph::DirectPutPixelClip(X, Y);
            ufpgraph::DirectPutPixelClip(X + 1, Y);
          } else {
            ufpgraph::DirectPutPixelClip(X, Y - 1);
            ufpgraph::DirectPutPixelClip(X, Y);
            ufpgraph::DirectPutPixelClip(X, Y + 1);
          }
          if (d < 0) {
            d = d + dinc1;
            X = X + xinc1;
            Y = Y + yinc1;
          } else {
            d = d + dinc2;
            X = X + xinc2;
            Y = Y + yinc2;
          }
          ufpgraph::pv.CurrentColor = OldCurrentColor;
        }
      }
    }
  } else {
    // ******************************************
    // begin patterned lines
    // ******************************************
    // Convert to global coordinates.
    X1 = X1 + ufpgraph::pv.StartXViewPort;
    X2 = X2 + ufpgraph::pv.StartXViewPort;
    Y1 = Y1 + ufpgraph::pv.StartYViewPort;
    Y2 = Y2 + ufpgraph::pv.StartYViewPort;
    // if fully clipped then exit...
    if (ufpgraph::pv.ClipPixels) {
      if (ufpgraph::LineClipped(X1, Y1, X2, Y2, ufpgraph::pv.StartXViewPort, ufpgraph::pv.StartYViewPort, ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth, ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight)) {
        return;
      }
    }
    OldCurrentColor = ufpgraph::pv.CurrentColor;
    PixelCount = 0;
    if (Y1 == Y2) {
      // Check if we must swap
      if (X1 >= X2) {
        swtmp = X1;
        X1 = X2;
        X2 = swtmp;
      }
      if (ufpgraph::pv.LineInfo.thickness == ufpgraph::NormWidth) {
        for (rt::Up f5(PixelCount, X1, X2); f5.go; f5.next()) {
          // optimization: PixelCount mod 16
          if (ufpgraph::pc.LinePatterns[PixelCount & 15] == true) {
            ufpgraph::v.DirectPutPixel(PixelCount, Y2);
          }
        }
      } else {
        for (rt::Up f6(i, -1, 1); f6.go; f6.next()) {
          for (rt::Up f7(PixelCount, X1, X2); f7.go; f7.next()) {
            // Optimization from Thomas - mod 16 = and 15
            // this optimization has been performed by the compiler
            // for while as well (JM)
            if (ufpgraph::pc.LinePatterns[PixelCount & 15] == true) {
              ufpgraph::DirectPutPixelClip(PixelCount, Y2 + i);
            }
          }
        }
      }
    } else if (X1 == X2) {
      // Check if we must swap
      if (Y1 >= Y2) {
        swtmp = Y1;
        Y1 = Y2;
        Y2 = swtmp;
      }
      if (ufpgraph::pv.LineInfo.thickness == ufpgraph::NormWidth) {
        for (rt::Up f8(PixelCount, Y1, Y2); f8.go; f8.next()) {
          // compare if we should plot a pixel here , compare
          // with predefined line patterns...
          if (ufpgraph::pc.LinePatterns[PixelCount & 15] == true) {
            ufpgraph::v.DirectPutPixel(X1, PixelCount);
          }
        }
      } else {
        for (rt::Up f9(i, -1, 1); f9.go; f9.next()) {
          for (rt::Up f10(PixelCount, Y1, Y2); f10.go; f10.next()) {
            // compare if we should plot a pixel here , compare
            // with predefined line patterns...
            if (ufpgraph::pc.LinePatterns[PixelCount & 15] == true) {
              ufpgraph::DirectPutPixelClip(X1 + i, PixelCount);
            }
          }
        }
      }
    } else {
      OldCurrentColor = ufpgraph::pv.CurrentColor;
      // Calculate deltax and deltay for initialisation
      deltax = rt::abs64(X2 - X1);
      deltay = rt::abs64(Y2 - Y1);
      // Initialize all vars based on which is the independent variable
      if (deltax >= deltay) {
        Flag = false;
        // x is independent variable
        NumPixels = deltax + 1;
        d = 2 * deltay - deltax;
        dinc1 = rt::shls(deltay, 1);
        dinc2 = rt::shl64(deltay - deltax, 1);
        xinc1 = 1;
        xinc2 = 1;
        yinc1 = 0;
        yinc2 = 1;
      } else {
        Flag = true;
        // y is independent variable
        NumPixels = deltay + 1;
        d = 2 * deltax - deltay;
        dinc1 = rt::shls(deltax, 1);
        dinc2 = rt::shl64(deltax - deltay, 1);
        xinc1 = 0;
        xinc2 = 1;
        yinc1 = 1;
        yinc2 = 1;
      }
      // Make sure x and y move in the right directions
      if (X1 > X2) {
        xinc1 = -xinc1;
        xinc2 = -xinc2;
      }
      if (Y1 > Y2) {
        yinc1 = -yinc1;
        yinc2 = -yinc2;
      }
      // Start drawing at <x1, y1>
      X = X1;
      Y = Y1;
      if (ufpgraph::pv.LineInfo.thickness == ufpgraph::ThickWidth) {
        TmpNumPixels = NumPixels - 1;
        // Draw the pixels
        for (rt::Up f11(i, 0, TmpNumPixels); f11.go; f11.next()) {
          // all depending on the slope, we can determine
          // in what direction the extra width pixels will be put
          if (Flag) {
            // compare if we should plot a pixel here , compare
            // with predefined line patterns...
            if (ufpgraph::pc.LinePatterns[i & 15] == true) {
              ufpgraph::DirectPutPixelClip(X - 1, Y);
              ufpgraph::DirectPutPixelClip(X, Y);
              ufpgraph::DirectPutPixelClip(X + 1, Y);
            }
          } else {
            // compare if we should plot a pixel here , compare
            // with predefined line patterns...
            if (ufpgraph::pc.LinePatterns[i & 15] == true) {
              ufpgraph::DirectPutPixelClip(X, Y - 1);
              ufpgraph::DirectPutPixelClip(X, Y);
              ufpgraph::DirectPutPixelClip(X, Y + 1);
            }
          }
          if (d < 0) {
            d = d + dinc1;
            X = X + xinc1;
            Y = Y + yinc1;
          } else {
            d = d + dinc2;
            X = X + xinc2;
            Y = Y + yinc2;
          }
        }
      } else {
        // instead of putting in loop , substract by one now
        TmpNumPixels = NumPixels - 1;
        // NormWidth
        for (rt::Up f12(i, 0, TmpNumPixels); f12.go; f12.next()) {
          if (ufpgraph::pc.LinePatterns[i & 15] == true) {
            ufpgraph::v.DirectPutPixel(X, Y);
          }
          if (d < 0) {
            d = d + dinc1;
            X = X + xinc1;
            Y = Y + yinc1;
          } else {
            d = d + dinc2;
            X = X + xinc2;
            Y = Y + yinc2;
          }
        }
      }
    }
    // ******************************************
    // end patterned lines
    // ******************************************
    // restore color
    ufpgraph::pv.CurrentColor = OldCurrentColor;
  }
}

// Line
// ********************************************************
// Procedure DummyPatternLine()
// --------------------------------------------------------
// This is suimply an procedure that does nothing which
// can be passed as a patternlineproc for non-filled
// ellipses
// ********************************************************
void DummyPatternLine(i16 x1, i16 x2, i16 y) {
}

// ********************************************************
// Procedure InternalEllipse()
// --------------------------------------------------------
// This routine first calculates all points required to
// draw a circle to the screen, and stores the points
// to display in a buffer before plotting them. The
// aspect ratio of the screen is taken into account when
// calculating the values.
// --------------------------------------------------------
// INPUTS: X,Y : Center coordinates of Ellipse.
// XRadius - X-Axis radius of ellipse.
// YRadius - Y-Axis radius of ellipse.
// stAngle, EndAngle: Start angle and end angles of the
// ellipse (used for partial ellipses and circles)
// pl: procedure which either draws a patternline (for
// FillEllipse) or does nothing (arc etc)
// --------------------------------------------------------
// NOTE: -
// -
// ********************************************************
void InternalEllipseDefault(i16 X, i16 Y, u16 XRadius, u16 YRadius, u16 stAngle, u16 EndAngle, ufpgraph::TProcAnon_11 pl) {
  constexpr double ConvFac = 0.017453292519943295;
  float j;
  float Delta;
  float DeltaEnd;
  i32 NumOfPixels;
  float TempTerm;
  i16 xtemp;
  i16 ytemp;
  i16 xp;
  i16 yp;
  i16 xm;
  i16 ym;
  i16 xnext;
  i16 ynext;
  i16 plxpyp;
  i16 plxmyp;
  i16 plxpym;
  i16 plxmym;
  u16 BackupColor;
  u16 TmpAngle;
  u16 OldLineWidth;
  Bool CounterClockwise;
  if (ufpgraph::pv.LineInfo.thickness == ufpgraph::ThickWidth) {
    // first draw the two outer ellipses using normwidth and no filling (JM)
    OldLineWidth = ufpgraph::pv.LineInfo.thickness;
    ufpgraph::pv.LineInfo.thickness = ufpgraph::NormWidth;
    ufpgraph::InternalEllipseDefault(X, Y, XRadius, YRadius, stAngle, EndAngle, (ufpgraph::TProcAnon_11)(void*)&ufpgraph::DummyPatternLine);
    ufpgraph::InternalEllipseDefault(X, Y, XRadius + 1, YRadius + 1, stAngle, EndAngle, (ufpgraph::TProcAnon_11)(void*)&ufpgraph::DummyPatternLine);
    if (XRadius > 0 && YRadius > 0) {
      // draw the smallest ellipse last, since that one will use the
      // original pl, so it could possibly draw patternlines (JM)
      --XRadius;
      --YRadius;
    } else {
      return;
    }
    // restore line thickness
    ufpgraph::pv.LineInfo.thickness = OldLineWidth;
  }
  if (XRadius == 0) {
    ++XRadius;
  }
  if (YRadius == 0) {
    ++YRadius;
  }
  // check for an ellipse with negligable x and y radius
  if (XRadius <= 1 && YRadius <= 1) {
    ufpgraph::v.PutPixel(X, Y, ufpgraph::pv.CurrentColor);
    ufpgraph::pv.ArcCall.x = X;
    ufpgraph::pv.ArcCall.y = Y;
    ufpgraph::pv.ArcCall.xstart = X;
    ufpgraph::pv.ArcCall.ystart = Y;
    ufpgraph::pv.ArcCall.xend = X;
    ufpgraph::pv.ArcCall.yend = Y;
    return;
  }
  // check if valid angles
  stAngle = stAngle % 361;
  EndAngle = EndAngle % 361;
  // if impossible angles then swap them!
  if (EndAngle < stAngle) {
    TmpAngle = EndAngle;
    EndAngle = stAngle;
    stAngle = TmpAngle;
    CounterClockwise = true;
  } else {
    CounterClockwise = false;
  }
  // approximate the number of pixels required by using the circumference
  // equation of an ellipse.
  // Changed this formula a it (trial and error), but the net result is that
  // less pixels have to be calculated now
  NumOfPixels = rt::round_(1.7320508075688772 * rt::sqrt_((double)((i64)rt::sqr32(XRadius) + rt::sqr32(YRadius))));
  // Calculate the angle precision required
  Delta = rt::fdiv(90.0f, (float)NumOfPixels);
  // for restoring after PatternLine
  BackupColor = ufpgraph::pv.CurrentColor;
  // removed from inner loop to make faster
  // store some arccall info
  ufpgraph::pv.ArcCall.x = X;
  ufpgraph::pv.ArcCall.y = Y;
  TempTerm = (float)((double)stAngle * 0.017453292519943295);
  ufpgraph::pv.ArcCall.xstart = rt::round_((double)XRadius * rt::cos_((double)TempTerm)) + X;
  ufpgraph::pv.ArcCall.ystart = rt::round_((double)YRadius * rt::sin_((double)TempTerm + 3.141592653589793)) + Y;
  TempTerm = (float)((double)EndAngle * 0.017453292519943295);
  ufpgraph::pv.ArcCall.xend = rt::round_((double)XRadius * rt::cos_((double)TempTerm)) + X;
  ufpgraph::pv.ArcCall.yend = rt::round_((double)YRadius * rt::sin_((double)TempTerm + 3.141592653589793)) + Y;
  // Always just go over the first 90 degrees. Could be optimized a
  // bit if StAngle and EndAngle lie in the same quadrant, left as an
  // exercise for the reader :) (JM)
  j = 0.0f;
  // calculate stop position, go 1 further than 90 because otherwise
  // 1 pixel is sometimes not drawn (JM)
  DeltaEnd = 91.0f;
  // Calculate points
  xnext = XRadius;
  ynext = 0;
  do {
    xtemp = xnext;
    ytemp = ynext;
    // this is used by both sin and cos
    TempTerm = (float)((double)(j + Delta) * 0.017453292519943295);
    // Calculate points
    xnext = rt::round_((double)XRadius * rt::cos_((double)TempTerm));
    ynext = rt::round_((double)YRadius * rt::sin_((double)TempTerm + 3.141592653589793));
    xp = X + xtemp;
    xm = X - xtemp;
    yp = Y + ytemp;
    ym = Y - ytemp;
    plxpyp = ufpgraph::maxsmallint;
    plxmyp = -32768;
    plxpym = ufpgraph::maxsmallint;
    plxmym = -32768;
    if ((j >= (float)stAngle && j <= (float)EndAngle) != CounterClockwise) {
      plxpyp = xp;
      ufpgraph::v.PutPixel(xp, yp, ufpgraph::pv.CurrentColor);
    }
    if ((180.0f - j >= (float)stAngle && 180.0f - j <= (float)EndAngle) != CounterClockwise) {
      plxmyp = xm;
      ufpgraph::v.PutPixel(xm, yp, ufpgraph::pv.CurrentColor);
    }
    if ((j + 180.0f >= (float)stAngle && j + 180.0f <= (float)EndAngle) != CounterClockwise) {
      plxmym = xm;
      ufpgraph::v.PutPixel(xm, ym, ufpgraph::pv.CurrentColor);
    }
    if ((360.0f - j >= (float)stAngle && 360.0f - j <= (float)EndAngle) != CounterClockwise) {
      plxpym = xp;
      ufpgraph::v.PutPixel(xp, ym, ufpgraph::pv.CurrentColor);
    }
    if (ynext != ytemp && xp - xm >= 1) {
      ufpgraph::pv.CurrentColor = ufpgraph::pv.FillSettings.color;
      pl(plxmyp + 1, plxpyp - 1, yp);
      pl(plxmym + 1, plxpym - 1, ym);
      ufpgraph::pv.CurrentColor = BackupColor;
    }
    j = j + Delta;
  } while (!(j > DeltaEnd));
}

void PatternLineDefault(i16 x1, i16 x2, i16 y) {
  i16 NrIterations;
  i16 i;
  i16 j;
  u8 TmpFillPattern;
  u16 OldWriteMode;
  u16 OldCurrentColor;
  // convert to global coordinates ...
  x1 = x1 + ufpgraph::pv.StartXViewPort;
  x2 = x2 + ufpgraph::pv.StartXViewPort;
  y = y + ufpgraph::pv.StartYViewPort;
  // if line was fully clipped then exit...
  if (ufpgraph::LineClipped(x1, y, x2, y, ufpgraph::pv.StartXViewPort, ufpgraph::pv.StartYViewPort, ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth, ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight)) {
    return;
  }
  OldWriteMode = ufpgraph::pv.CurrentWriteMode;
  ufpgraph::pv.CurrentWriteMode = ufpgraph::NormalPut;
  // Get the current pattern
  TmpFillPattern = ufpgraph::c.fillpatternTable[ufpgraph::pv.FillSettings.pattern][(y & 7) + 1];
  switch (TmpFillPattern) {
  case 0: {
    OldCurrentColor = ufpgraph::pv.CurrentColor;
    ufpgraph::pv.CurrentColor = ufpgraph::pv.CurrentBkColor;
    // hline converts the coordinates to global ones, but that has been done
    // already here!!! Convert them back to local ones... (JM)
    ufpgraph::v.HLine(x1 - ufpgraph::pv.StartXViewPort, x2 - ufpgraph::pv.StartXViewPort, y - ufpgraph::pv.StartYViewPort);
    ufpgraph::pv.CurrentColor = OldCurrentColor;
    break;
  }
  case 255: {
    OldCurrentColor = ufpgraph::pv.CurrentColor;
    ufpgraph::pv.CurrentColor = ufpgraph::pv.FillSettings.color;
    ufpgraph::v.HLine(x1 - ufpgraph::pv.StartXViewPort, x2 - ufpgraph::pv.StartXViewPort, y - ufpgraph::pv.StartYViewPort);
    ufpgraph::pv.CurrentColor = OldCurrentColor;
    break;
  }
  default: {
    {
      // number of times to go throuh the 8x8 pattern
      NrIterations = rt::abs64(x2 - x1 + 8) / 8;
      for (rt::Up f13(i, 0, NrIterations); f13.go; f13.next()) {
        for (rt::Up f14(j, 0, 7); f14.go; f14.next()) {
          // x1 mod 8
          if ((ufpgraph::pc.RevbitArray[x1 & 7] & TmpFillPattern) != 0) {
            OldCurrentColor = ufpgraph::pv.CurrentColor;
            ufpgraph::pv.CurrentColor = ufpgraph::pv.FillSettings.color;
            ufpgraph::v.DirectPutPixel(x1, y);
            ufpgraph::pv.CurrentColor = OldCurrentColor;
          } else {
            // According to the TP graph manual, we overwrite everything
            // which is filled up - checked against VGA and CGA drivers
            // of TP.
            OldCurrentColor = ufpgraph::pv.CurrentColor;
            ufpgraph::pv.CurrentColor = ufpgraph::pv.CurrentBkColor;
            ufpgraph::v.DirectPutPixel(x1, y);
            ufpgraph::pv.CurrentColor = OldCurrentColor;
          }
          ++x1;
          if (x1 > x2) {
            ufpgraph::pv.CurrentWriteMode = OldWriteMode;
            return;
          }
        }
      }
    }
    break;
  }
  }
  ufpgraph::pv.CurrentWriteMode = OldWriteMode;
}

void LineRel(i16 Dx, i16 Dy) {
  ufpgraph::v.Line(ufpgraph::pv.CurrentX, ufpgraph::pv.CurrentY, ufpgraph::pv.CurrentX + Dx, ufpgraph::pv.CurrentY + Dy);
  ufpgraph::pv.CurrentX = ufpgraph::pv.CurrentX + Dx;
  ufpgraph::pv.CurrentY = ufpgraph::pv.CurrentY + Dy;
}

void LineTo(i16 x, i16 y) {
  ufpgraph::v.Line(ufpgraph::pv.CurrentX, ufpgraph::pv.CurrentY, x, y);
  ufpgraph::pv.CurrentX = x;
  ufpgraph::pv.CurrentY = y;
}

void Rectangle(i16 x1, i16 y1, i16 x2, i16 y2) {
  i16 tmp;
  if (x1 > x2) {
    tmp = x1;
    x1 = x2;
    x2 = tmp;
  }
  if (y1 > y2) {
    tmp = y1;
    y1 = y2;
    y2 = tmp;
  }
  // Do not draw the end points
  ufpgraph::v.Line(x1, y1, x2 - 1, y1);
  ufpgraph::v.Line(x1, y1 + 1, x1, y2);
  ufpgraph::v.Line(x2, y1, x2, y2 - 1);
  ufpgraph::v.Line(x1 + 1, y2, x2, y2);
}

void GetLineSettings(ufpgraph::LineSettingsType& ActiveLineInfo) {
  ActiveLineInfo = ufpgraph::pv.LineInfo;
}

void SetLineStyle(u16 LineStyle, u16 Pattern, u16 Thickness) {
  u8 i;
  u8 j;
  if (LineStyle > ufpgraph::UserBitLn || (Thickness != ufpgraph::NormWidth && Thickness != ufpgraph::ThickWidth)) {
    ufpgraph::pv._GraphResult = ufpgraph::grError;
  } else {
    ufpgraph::pv.LineInfo.thickness = Thickness;
    ufpgraph::pv.LineInfo.linestyle = LineStyle;
    switch (LineStyle) {
    case ufpgraph::UserBitLn: {
      ufpgraph::pv.LineInfo.pattern = Pattern;
      break;
    }
    case ufpgraph::SolidLn: {
      ufpgraph::pv.LineInfo.pattern = 65535;
      break;
    }
    // -------
    case ufpgraph::DashedLn: {
      ufpgraph::pv.LineInfo.pattern = 63736;
      break;
    }
    // -- -- --
    case ufpgraph::DottedLn: {
      ufpgraph::pv.LineInfo.pattern = 52428;
      break;
    }
    // - - - -
    case ufpgraph::CenterLn: {
      ufpgraph::pv.LineInfo.pattern = 64632;
      break;
    }
    }
    // end case
    // setup pattern styles
    j = 16;
    for (rt::Up f15(i, 0, 15); f15.go; f15.next()) {
      --j;
      // bitwise mask for each bit in the word
      if (((u16)rt::shls(1, i) & ufpgraph::pv.LineInfo.pattern) != 0) {
        ufpgraph::pc.LinePatterns[j] = true;
      } else {
        ufpgraph::pc.LinePatterns[j] = false;
      }
    }
  }
}

// --------------------------------------------------------------------------
// VIEWPORT RELATED ROUTINES
// --------------------------------------------------------------------------
void ClearViewPortDefault() {
  i16 j;
  u16 OldWriteMode;
  u16 OldCurColor;
  ufpgraph::LineSettingsType LineSets;
  // CP is always RELATIVE coordinates
  ufpgraph::pv.CurrentX = 0;
  ufpgraph::pv.CurrentY = 0;
  // Save all old settings
  OldCurColor = ufpgraph::pv.CurrentColor;
  ufpgraph::pv.CurrentColor = ufpgraph::pv.CurrentBkColor;
  OldWriteMode = ufpgraph::pv.CurrentWriteMode;
  ufpgraph::pv.CurrentWriteMode = ufpgraph::NormalPut;
  ufpgraph::GetLineSettings(LineSets);
  // reset to normal line style...
  ufpgraph::SetLineStyle(ufpgraph::SolidLn, 0, ufpgraph::NormWidth);
  // routines are relative here...
  // ViewHeight is Height-1 !
  for (rt::Up f16(j, 0, ufpgraph::pv.ViewHeight); f16.go; f16.next()) {
    ufpgraph::v.HLine(0, ufpgraph::pv.ViewWidth, j);
  }
  // restore old settings...
  ufpgraph::SetLineStyle(LineSets.linestyle, LineSets.pattern, LineSets.thickness);
  ufpgraph::pv.CurrentColor = OldCurColor;
  ufpgraph::pv.CurrentWriteMode = OldWriteMode;
}

void SetViewPort(i16 X1, i16 Y1, i16 X2, i16 Y2, Bool Clip) {
  if (((X1 > ufpgraph::GetMaxX() || X2 > ufpgraph::GetMaxX()) || X1 > X2) || X1 < 0) {
    ufpgraph::pv._GraphResult = ufpgraph::grError;
    return;
  }
  if (((Y1 > ufpgraph::GetMaxY() || Y2 > ufpgraph::GetMaxY()) || Y1 > Y2) || Y1 < 0) {
    ufpgraph::pv._GraphResult = ufpgraph::grError;
    return;
  }
  // CP is always RELATIVE coordinates
  ufpgraph::pv.CurrentX = 0;
  ufpgraph::pv.CurrentY = 0;
  ufpgraph::pv.StartXViewPort = X1;
  ufpgraph::pv.StartYViewPort = Y1;
  ufpgraph::pv.ViewWidth = X2 - X1;
  ufpgraph::pv.ViewHeight = Y2 - Y1;
  ufpgraph::pv.ClipPixels = Clip;
}

void GetViewSettings(ufpgraph::ViewPortType& viewport) {
  viewport.x1 = ufpgraph::pv.StartXViewPort;
  viewport.y1 = ufpgraph::pv.StartYViewPort;
  viewport.x2 = ufpgraph::pv.ViewWidth + ufpgraph::pv.StartXViewPort;
  viewport.y2 = ufpgraph::pv.ViewHeight + ufpgraph::pv.StartYViewPort;
  viewport.Clip = ufpgraph::pv.ClipPixels;
}

void ClearDevice() {
  ufpgraph::ViewPortType ViewPort;
  // Reset the CP
  ufpgraph::pv.CurrentX = 0;
  ufpgraph::pv.CurrentY = 0;
  // save viewport
  ViewPort.x1 = ufpgraph::pv.StartXViewPort;
  ViewPort.x2 = ufpgraph::pv.ViewWidth - ufpgraph::pv.StartXViewPort;
  ViewPort.y1 = ufpgraph::pv.StartYViewPort;
  ViewPort.y2 = ufpgraph::pv.ViewHeight - ufpgraph::pv.StartYViewPort;
  ViewPort.Clip = ufpgraph::pv.ClipPixels;
  // put viewport to full screen
  ufpgraph::pv.StartXViewPort = 0;
  ufpgraph::pv.ViewHeight = ufpgraph::pv.MaxY;
  ufpgraph::pv.StartYViewPort = 0;
  ufpgraph::pv.ViewWidth = ufpgraph::pv.MaxX;
  ufpgraph::pv.ClipPixels = true;
  ufpgraph::v.ClearViewPort();
  // restore old viewport
  ufpgraph::pv.StartXViewPort = ViewPort.x1;
  ufpgraph::pv.ViewWidth = ViewPort.x2 - ViewPort.x1;
  ufpgraph::pv.StartYViewPort = ViewPort.y1;
  ufpgraph::pv.ViewHeight = ViewPort.y2 - ViewPort.y1;
  ufpgraph::pv.ClipPixels = ViewPort.Clip;
}

// --------------------------------------------------------------------------
// BITMAP PUT/GET ROUTINES
// --------------------------------------------------------------------------
void GetScanlineDefault(i16 X1, i16 X2, i16 Y, void* Data) {
  i16 x;
  {
    for (rt::Up f17(x, X1, X2); f17.go; f17.next()) {
      (*(ufpgraph::WordArray*)Data)[x - X1] = ufpgraph::v.GetPixel(x, Y);
    }
  }
}

i32 DefaultImageSize(i16 X1, i16 Y1, i16 X2, i16 Y2) {
  i32 DefaultImageSize_r;
  {
    // each pixel uses two bytes, to enable modes with colors up to 64K
    // to work.
    DefaultImageSize_r = 12 + (i64)(X2 - X1 + 1) * (Y2 - Y1 + 1) * 2;
  }
  return DefaultImageSize_r;
}

void DefaultPutImage(i16 X, i16 Y, void* Bitmap, u16 BitBlt) {
  i32 k;
  u16 oldCurrentColor;
  i16 oldCurrentWriteMode;
  i16 i;
  i16 j;
  i16 y1;
  i16 x1;
  i16 deltaX;
  i16 deltaX1;
  i16 deltaY;
  X += ufpgraph::pv.StartXViewPort;
  Y += ufpgraph::pv.StartYViewPort;
  // width/height are 1-based, coordinates are zero based
  x1 = (i64)(*(ufpgraph::ptw*)Bitmap)[0] + X - 1;
  // get width and adjust end coordinate accordingly
  y1 = (i64)(*(ufpgraph::ptw*)Bitmap)[1] + Y - 1;
  // get height and adjust end coordinate accordingly
  deltaX = 0;
  deltaX1 = 0;
  k = 6;
  // Three reserved longs at start of bitmap
  // check which part of the image is in the viewport
  if (ufpgraph::pv.ClipPixels) {
    if (Y < ufpgraph::pv.StartYViewPort) {
      deltaY = ufpgraph::pv.StartYViewPort - Y;
      k += (x1 - X + 1) * deltaY;
      Y = ufpgraph::pv.StartYViewPort;
    }
    if (y1 > ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight) {
      y1 = ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight;
    }
    if (X < ufpgraph::pv.StartXViewPort) {
      deltaX = ufpgraph::pv.StartXViewPort - X;
      X = ufpgraph::pv.StartXViewPort;
    }
    if (x1 > ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth) {
      deltaX1 = x1 - (ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth);
      x1 = ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth;
    }
  }
  oldCurrentColor = ufpgraph::pv.CurrentColor;
  oldCurrentWriteMode = ufpgraph::pv.CurrentWriteMode;
  ufpgraph::pv.CurrentWriteMode = BitBlt;
  {
    for (rt::Up f18(j, Y, y1); f18.go; f18.next()) {
      k += deltaX;
      for (rt::Up f19(i, X, x1); f19.go; f19.next()) {
        ufpgraph::pv.CurrentColor = (*(ufpgraph::pt*)Bitmap)[k];
        ufpgraph::v.DirectPutPixel(i, j);
        ++k;
      }
      k += deltaX1;
    }
  }
  ufpgraph::pv.CurrentWriteMode = oldCurrentWriteMode;
  ufpgraph::pv.CurrentColor = oldCurrentColor;
}

void DefaultGetImage(i16 X1, i16 Y1, i16 X2, i16 Y2, void* Bitmap) {
  i16 i;
  i16 j;
  i32 k;
  i = X2 - X1 + 1;
  {
    k = 6;
    // Three reserved longs at start of bitmap
    for (rt::Up f20(j, Y1, Y2); f20.go; f20.next()) {
      ufpgraph::v.GetScanLine(X1, X2, j, (void*)&(*(ufpgraph::pt_1*)Bitmap)[k]);
      k += i;
    }
  }
  (*(ufpgraph::ptw_1*)Bitmap)[0] = X2 - X1 + 1;
  // First longint  is width
  (*(ufpgraph::ptw_1*)Bitmap)[1] = Y2 - Y1 + 1;
  // Second longint is height
  (*(ufpgraph::ptw_1*)Bitmap)[2] = 0;
}

void GetArcCoords(ufpgraph::ArcCoordsType& ArcCoords) {
  ArcCoords.x = ufpgraph::pv.ArcCall.x;
  ArcCoords.y = ufpgraph::pv.ArcCall.y;
  ArcCoords.xstart = ufpgraph::pv.ArcCall.xstart;
  ArcCoords.ystart = ufpgraph::pv.ArcCall.ystart;
  ArcCoords.xend = ufpgraph::pv.ArcCall.xend;
  ArcCoords.yend = ufpgraph::pv.ArcCall.yend;
}

void SetVisualPageDefault(u16 page) {
}

void SetActivePageDefault(u16 page) {
}

void NotInGraphicsMode() {
  rt::writeln(rt::Output, {rt::fs(rt::lit("Error: Not in graphics mode (use InitGraph and test GraphResult afterwards)"))});
  rt::iochk();
  rt::halt(1);
}

void DirectPutPixelDefault(i16 X, i16 Y) {
  ufpgraph::NotInGraphicsMode();
}

u16 GetPixelDefault(i16 X, i16 Y) {
  u16 GetPixelDefault_r;
  ufpgraph::NotInGraphicsMode();
  return GetPixelDefault_r;
}

void PutPixelDefault(i16 X, i16 Y, u16 Color) {
  ufpgraph::NotInGraphicsMode();
}

void SetRGBPaletteDefault(i16 ColorNum, i16 RedValue, i16 GreenValue, i16 BlueValue) {
  ufpgraph::NotInGraphicsMode();
}

void GetRGBPaletteDefault(i16 ColorNum, i16& RedValue, i16& GreenValue, i16& BlueValue) {
  ufpgraph::NotInGraphicsMode();
}

void SetAllPaletteDefault(const ufpgraph::PaletteType& Palette) {
  i32 i;
  i32 Size;
  // palette routines do not work in DirectColor mode
  if (ufpgraph::pv.DirectColor) {
    ufpgraph::pv._GraphResult = ufpgraph::grError;
    return;
  }
  Size = Palette.Size;
  // number of entries...
  // first determine if we are not trying to
  // change too much colors...
  if (Palette.Size > ufpgraph::pv.PaletteSize) {
    ufpgraph::pv._GraphResult = ufpgraph::grError;
    return;
  }
  --Size;
  // Color arrays are indexed according to zero
  for (rt::Up f21(i, 0, Size); f21.go; f21.next()) {
    // skip if RGB values are -1 , as stated in the TP manual
    if (Palette.Colors[i].Red != -1 && Palette.Colors[i].Green != -1 && Palette.Colors[i].Blue != -1) {
      ufpgraph::v.SetRGBPalette(i, Palette.Colors[i].Red, Palette.Colors[i].Green, Palette.Colors[i].Blue);
    }
  }
}

// ********************************************************
// Procedure SetPalette()
// --------------------------------------------------------
// This routine changes the colorNum to the default
// palette entry specified in the second parameter.
// For example, SetPalette(0, Lightcyan) makes the
// 0th palette entry to the default Light Cyan Color .
// ********************************************************
void SetPalette(u16 ColorNum, i8 Color) {
  // palette routines do not work in DirectColor mode
  if (ufpgraph::pv.DirectColor) {
    ufpgraph::pv._GraphResult = ufpgraph::grError;
    return;
  }
  // Check if we can actually change that palette color
  if (ColorNum > ufpgraph::pv.PaletteSize) {
    ufpgraph::pv._GraphResult = ufpgraph::grError;
    return;
  } else {
    // Check if the max. default color is reached...
    // no, this disables palette setting for 256 color modes! (JM)
    // if Color > EGAWhite then
    // begin
    // _GraphResult := grError;
    // exit;
    // end;
    ufpgraph::v.SetRGBPalette(ColorNum, ufpgraph::pc.DefaultColors[Color].Red, ufpgraph::pc.DefaultColors[Color].Green, ufpgraph::pc.DefaultColors[Color].Blue);
  }
}

void GetPalette(ufpgraph::PaletteType& Palette) {
  i32 i;
  i32 size;
  // palette routines do not work in DirectColor mode
  if (ufpgraph::pv.DirectColor) {
    ufpgraph::pv._GraphResult = ufpgraph::grError;
    return;
  }
  Palette.Size = ufpgraph::pv.PaletteSize;
  // index at zero
  size = (i64)ufpgraph::pv.PaletteSize - 1;
  for (rt::Up f22(i, 0, size); f22.go; f22.next()) {
    ufpgraph::v.GetRGBPalette(i, Palette.Colors[i].Red, Palette.Colors[i].Green, Palette.Colors[i].Blue);
  }
}

i16 GetPaletteSize() {
  i16 GetPaletteSize_r;
  GetPaletteSize_r = ufpgraph::pv.PaletteSize;
  return GetPaletteSize_r;
}

void GetDefaultPalette(ufpgraph::PaletteType& Palette) {
  rt::move(&ufpgraph::pc.DefaultColors, &Palette.Colors, 1536);
  // The default palette always has 256 entries, but in reality
  // it depends on the number of colors possible.
  Palette.Size = ufpgraph::pv.PaletteSize;
  if (ufpgraph::pv.PaletteSize > 256) {
    Palette.Size = 256;
  }
}

void DefaultHooks() {
  // All default hooks procedures
  // required...
  ufpgraph::v.DirectPutPixel = (ufpgraph::TProcAnon)(void*)&ufpgraph::DirectPutPixelDefault;
  ufpgraph::v.PutPixel = (ufpgraph::TProcAnon_2)(void*)&ufpgraph::PutPixelDefault;
  ufpgraph::v.GetPixel = (ufpgraph::TProcAnon_1)(void*)&ufpgraph::GetPixelDefault;
  ufpgraph::v.SetRGBPalette = (ufpgraph::TProcAnon_20)(void*)&ufpgraph::SetRGBPaletteDefault;
  ufpgraph::v.GetRGBPalette = (ufpgraph::TProcAnon_21)(void*)&ufpgraph::GetRGBPaletteDefault;
  // optional...
  ufpgraph::v.SetAllPalette = (ufpgraph::TProcAnon_22)(void*)&ufpgraph::SetAllPaletteDefault;
  ufpgraph::v.SetActivePage = (ufpgraph::TProcAnon_15)(void*)&ufpgraph::SetActivePageDefault;
  ufpgraph::v.SetVisualPage = (ufpgraph::TProcAnon_16)(void*)&ufpgraph::SetVisualPageDefault;
  ufpgraph::v.ClearViewPort = (ufpgraph::TProcAnon_3)(void*)&ufpgraph::ClearViewPortDefault;
  ufpgraph::v.PutImage = (ufpgraph::TProcAnon_4)(void*)&ufpgraph::DefaultPutImage;
  ufpgraph::v.GetImage = (ufpgraph::TProcAnon_5)(void*)&ufpgraph::DefaultGetImage;
  ufpgraph::v.ImageSize = (ufpgraph::TProcAnon_6)(void*)&ufpgraph::DefaultImageSize;
  ufpgraph::v.GraphFreeMemPtr = nullptr;
  ufpgraph::v.GraphGetMemPtr = nullptr;
  ufpgraph::v.GetScanLine = (ufpgraph::TProcAnon_14)(void*)&ufpgraph::GetScanlineDefault;
  ufpgraph::v.Line = (ufpgraph::TProcAnon_13)(void*)&ufpgraph::LineDefault;
  ufpgraph::v.InternalEllipse = (ufpgraph::TProcAnon_12)(void*)&ufpgraph::InternalEllipseDefault;
  ufpgraph::v.PatternLine = (ufpgraph::TProcAnon_11)(void*)&ufpgraph::PatternLineDefault;
  ufpgraph::v.HLine = (ufpgraph::TProcAnon_9)(void*)&ufpgraph::HLineDefault;
  ufpgraph::v.VLine = (ufpgraph::TProcAnon_10)(void*)&ufpgraph::VLineDefault;
  ufpgraph::v.OutTextXY = (ufpgraph::TProcAnon_23)(void*)&ufpgraph::OutTextXYDefault;
  ufpgraph::v.Circle = (ufpgraph::TProcAnon_24)(void*)&ufpgraph::CircleDefault;
  ufpgraph::v.SetBkColor = (ufpgraph::TProcAnon_25)(void*)&ufpgraph::SetBkColorDefault;
  ufpgraph::v.GetBkColor = (ufpgraph::TProcAnon_26)(void*)&ufpgraph::GetBkColorDefault;
}

void InitVars() {
  ufpgraph::pv.DirectVideo = true;
  // By default use fastest access possible
  ufpgraph::pv.ArcCall.x = 0;
  ufpgraph::pv.ArcCall.y = 0;
  ufpgraph::pv.ArcCall.xstart = 0;
  ufpgraph::pv.ArcCall.ystart = 0;
  ufpgraph::pv.ArcCall.xend = 0;
  ufpgraph::pv.ArcCall.yend = 0;
  // Reset to default values
  ufpgraph::pv.IntCurrentMode = 0;
  ufpgraph::pv.IntCurrentDriver = 0;
  ufpgraph::pv.IntCurrentNewDriver = 0;
  ufpgraph::pv.XAspect = 0;
  ufpgraph::pv.YAspect = 0;
  ufpgraph::pv.MaxX = 0;
  ufpgraph::pv.MaxY = 0;
  ufpgraph::pv.MaxColor = 0;
  ufpgraph::pv.PaletteSize = 0;
  ufpgraph::pv.DirectColor = false;
  ufpgraph::pv.HardwarePages = 0;
  if (ufpgraph::pv.HardwarePages == 0) {
    ;
  }
  // remove note
  ufpgraph::DefaultHooks();
}

// This file is part of the Free Pascal run time library.
// Copyright (c) 1999-2000 by the Free Pascal development team
// This include implements video mode management.
// See the file COPYING.FPC, included in this distribution,
// for details about the copyright.
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
// **********************************************************************
// -----------------------------------------------------------------------
// Internal routines
// -----------------------------------------------------------------------
void res2Mode(i32 x, i32 y, i32 maxColor, i16& driver, i16& mode) {
  i32 l;
  switch (maxColor) {
  case 2: {
    driver = ufpgraph::D1bit;
    break;
  }
  case 4: {
    driver = ufpgraph::D2bit;
    break;
  }
  case 16: {
    driver = ufpgraph::D4bit;
    break;
  }
  case 64: {
    driver = ufpgraph::D6bit;
    break;
  }
  case 256: {
    driver = ufpgraph::D8bit;
    break;
  }
  case 4096: {
    driver = ufpgraph::D12bit;
    break;
  }
  case 32768: {
    driver = ufpgraph::D15bit;
    break;
  }
  case 65536: {
    driver = ufpgraph::D16bit;
    break;
  }
  default: {
    {
      driver = ufpgraph::maxsmallint;
      return;
    }
    break;
  }
  }
  // Check whether this is known/predefined mode
  for (rt::Up f23(l, ufpgraph::lowNewMode, ufpgraph::highNewMode); f23.go; f23.next()) {
    if (ufpgraph::c.resolutions[l].x == x && ufpgraph::c.resolutions[l].y == y) {
      // Found!
      mode = l;
      return;
    }
  }
  // Not Found
  mode = ufpgraph::maxsmallint;
}

Bool mode2res(i16 modeNr, i32& x, i32& y) {
  Bool mode2res_r;
  if (modeNr < ufpgraph::lowNewMode || modeNr > ufpgraph::highNewMode) {
    mode2res_r = false;
    return mode2res_r;
  }
  mode2res_r = true;
  x = ufpgraph::c.resolutions[modeNr].x;
  y = ufpgraph::c.resolutions[modeNr].y;
  return mode2res_r;
}

void addmode(const ufpgraph::TModeInfo& mode) {
  i16 i;
  i16 driverNr;
  i16 modeNr;
  ufpgraph::TNewModeList* prev;
  ufpgraph::TModeInfo* list;
  ufpgraph::TModeInfo* newMode;
  ufpgraph::TNewModeList* newList;
  ufpgraph::TNewModeList* newLst;
  // TP-like mode stuff
  if (!(ufpgraph::pv.ModeList != nullptr)) {
    rt::new_(ufpgraph::pv.ModeList);
    rt::move(&mode, ufpgraph::pv.ModeList, (int)sizeof(ufpgraph::TModeInfo));
    newMode = ufpgraph::pv.ModeList;
  } else {
    list = ufpgraph::pv.ModeList;
    // go to the end of the list
    while (list->next != nullptr) {
      list = list->next;
    }
    rt::new_(newMode);
    list->next = newMode;
    rt::move(&mode, newMode, (int)sizeof(ufpgraph::TModeInfo));
  }
  ufpgraph::res2Mode(mode.MaxX + 1, mode.MaxY + 1, mode.MaxColor, driverNr, modeNr);
  // bitdepth supported?
  if (driverNr != ufpgraph::maxsmallint) {
    // Yes, add the mode
    if (!(ufpgraph::pv.newModeList.modeInfo[driverNr] != nullptr)) {
      rt::new_(ufpgraph::pv.newModeList.modeInfo[driverNr]);
      ufpgraph::pv.newModeList.modeInfo[driverNr]->Mode = newMode;
      ufpgraph::pv.newModeList.modeInfo[driverNr]->next = nullptr;
    } else {
      prev = nullptr;
      newList = ufpgraph::pv.newModeList.modeInfo[driverNr];
      // sort first by x resolution, then by yresolution
      while (newList != nullptr && (newList->Mode->MaxX < mode.MaxX || (newList->Mode->MaxX == mode.MaxX && newList->Mode->MaxY < mode.MaxY))) {
        prev = newList;
        newList = newList->next;
      }
      // mode already exists? -> replace (assume later added modes are
      // better)
      if (newList != nullptr && newList->Mode->MaxX == mode.MaxX && newList->Mode->MaxY == mode.MaxY) {
        // save/restore next, drivernr and drivermode in list
        prev = newList->next;
        newList->Mode = newMode;
        newList->next = prev;
      } else {
        rt::new_(newLst);
        // Increase the number of modes for this driver
        newLst->Mode = newMode;
        newLst->next = newList;
        if (prev != nullptr) {
          prev->next = newLst;
        } else {
          ufpgraph::pv.newModeList.modeInfo[driverNr] = newLst;
        }
      }
    }
    // renumber internmodenumber
    newList = ufpgraph::pv.newModeList.modeInfo[driverNr];
    i = 0;
    while (newList != nullptr) {
      ++i;
      newList->internModeNumber = i;
      newList = newList->next;
    }
    ufpgraph::pv.newModeList.loHiModeNr[driverNr].lo = 1;
    ufpgraph::pv.newModeList.loHiModeNr[driverNr].hi = i;
  }
}

void initmode(ufpgraph::TModeInfo& mode) {
  rt::fill(&mode, (int)sizeof(ufpgraph::TModeInfo), 0x00);
}

ufpgraph::TModeInfo* searchmode(i16 ReqDriver, i16& reqmode) {
  ufpgraph::TModeInfo* list;
  ufpgraph::TModeInfo* lastModeInfo;
  ufpgraph::TNewModeList* newList;
  i32 x;
  i32 y;
  ufpgraph::TModeInfo* searchmode_r;
  if (ReqDriver >= ufpgraph::lowNewDriver && ReqDriver <= ufpgraph::highNewDriver) {
    switch (reqmode) {
    case -32768: {
      reqmode = ufpgraph::pv.newModeList.loHiModeNr[ReqDriver].lo;
      if (ufpgraph::pv.newModeList.modeInfo[ReqDriver] != nullptr) {
        searchmode_r = ufpgraph::pv.newModeList.modeInfo[ReqDriver]->Mode;
      } else {
        searchmode_r = nullptr;
      }
      break;
    }
    case -32767: {
      reqmode = ufpgraph::pv.newModeList.loHiModeNr[ReqDriver].hi;
      searchmode_r = nullptr;
      // Are there any modes available for this driver?
      if (reqmode != -1) {
        newList = ufpgraph::pv.newModeList.modeInfo[ReqDriver];
        while (newList->next != nullptr) {
          newList = newList->next;
        }
        searchmode_r = newList->Mode;
      }
      break;
    }
    default: {
      {
        newList = ufpgraph::pv.newModeList.modeInfo[ReqDriver];
        searchmode_r = nullptr;
        if (!(newList != nullptr)) {
          return searchmode_r;
        }
        if (ufpgraph::mode2res(reqmode, x, y)) {
          x = x - 1;
          y = y - 1;
          while (newList != nullptr && (newList->Mode->MaxX < x || (newList->Mode->MaxX == x && newList->Mode->MaxY < y))) {
            newList = newList->next;
          }
          if ((!(newList != nullptr) || newList->Mode->MaxX != x) || newList->Mode->MaxY != y) {
            newList = nullptr;
          }
          if (newList != nullptr) {
            searchmode_r = newList->Mode;
          } else {
            searchmode_r = nullptr;
          }
        } else {
          while (newList != nullptr && newList->internModeNumber != reqmode) {
            newList = newList->next;
          }
          if (newList != nullptr) {
            searchmode_r = newList->Mode;
          } else {
            searchmode_r = nullptr;
          }
        }
      }
      break;
    }
    }
    return searchmode_r;
  }
  searchmode_r = nullptr;
  list = ufpgraph::pv.ModeList;
  if (list != nullptr) {
    lastModeInfo = list;
  }
  // go to the end of the list
  while (list != nullptr) {
    if ((list->DriverNumber == ReqDriver && (list->ModeNumber == reqmode || reqmode == -32768)) || (reqmode == -32767 && lastModeInfo->DriverNumber == ReqDriver && (list->DriverNumber != lastModeInfo->DriverNumber || !(list->next != nullptr)))) {
      searchmode_r = list;
      if (reqmode == -32768) {
        reqmode = list->ModeNumber;
      } else if (reqmode == -32767) {
        reqmode = lastModeInfo->ModeNumber;
        searchmode_r = lastModeInfo;
      }
      return searchmode_r;
    }
    lastModeInfo = list;
    list = list->next;
  }
  return searchmode_r;
}

// -----------------------------------------------------------------------
// External routines
// -----------------------------------------------------------------------
rt::PStr<255> GetModeName(i16 ModeNumber) {
  ufpgraph::TModeInfo* mode;
  rt::PStr<255> GetModeName_r;
  mode = nullptr;
  GetModeName_r.len = 0;
  // only search in the current driver modes ...
  if (ModeNumber >= ufpgraph::lowNewMode && ModeNumber <= ufpgraph::highNewMode) {
    mode = ufpgraph::searchmode(ufpgraph::pv.IntCurrentNewDriver, ModeNumber);
  } else {
    mode = ufpgraph::searchmode(ufpgraph::pv.IntCurrentDriver, ModeNumber);
  }
  if (mode != nullptr) {
    rt::sassign(GetModeName_r, rt::sv(mode->ModeName));
  } else {
    ufpgraph::pv._GraphResult = ufpgraph::grInvalidMode;
  }
  return GetModeName_r;
}

i16 GetGraphMode() {
  i16 GetGraphMode_r;
  GetGraphMode_r = ufpgraph::pv.IntCurrentMode;
  return GetGraphMode_r;
}

i16 GetMaxMode() {
  i16 i;
  ufpgraph::TModeInfo* mode;
  i16 GetMaxMode_r;
  mode = nullptr;
  i = 0;
  do {
    ++i;
    // mode 0 always exists...
    // start search at 1..
    mode = ufpgraph::searchmode(ufpgraph::pv.IntCurrentNewDriver, i);
  } while (!!(mode != nullptr));
  GetMaxMode_r = i;
  return GetMaxMode_r;
}

void GetModeRange(i16 GraphDriver, i16& LoMode, i16& HiMode) {
  ufpgraph::TModeInfo* mode;
  HiMode = -1;
  mode = nullptr;
  // First search if the graphics driver is supported ..
  // since mode zero is always supported.. if that driver
  // is supported it should return something...
  // not true, e.g. VESA doesn't have a mode 0. Changed so
  // -32768 means "return lowest mode in second parameter
  // also, under VESA some modes may not be supported
  // (e.g. $108 here) while some with a higher number can
  // be supported ($112 and onward), so I also added that
  // -32767 means "return highest mode in second parameter
  // This whole system should be overhauled though to work
  // without such hacks (JM)
  LoMode = -32768;
  mode = ufpgraph::searchmode(GraphDriver, LoMode);
  // driver not supported...
  if (!(mode != nullptr)) {
    LoMode = -1;
    return;
  }
  // now it exists... find highest available mode...
  HiMode = -32767;
  mode = ufpgraph::searchmode(GraphDriver, HiMode);
}

void SetGraphMode(i16 mode) {
  ufpgraph::TModeInfo* modeinfo;
  i16 usedDriver;
  i16 dummyNewModeNr;
  // check if the mode exists...
  // Depending on the modenumber, we search using the old or new
  // graphdriver number (because once we entered graphmode,
  // getgraphmode() returns the old mode number and
  // both setgraphmode(getgraphmode) and setgraphmode(mAAAxBBB)
  // have to work (JM)
  switch (mode) {
  case ufpgraph::detectMode: {
    mode = -32767;
    usedDriver = ufpgraph::pv.IntCurrentNewDriver;
    modeinfo = ufpgraph::searchmode(ufpgraph::pv.IntCurrentNewDriver, mode);
    break;
  }
  case ufpgraph::lowNewMode ... ufpgraph::highNewMode: {
    usedDriver = ufpgraph::pv.IntCurrentNewDriver;
    modeinfo = ufpgraph::searchmode(ufpgraph::pv.IntCurrentNewDriver, mode);
    break;
  }
  default: {
    {
      usedDriver = ufpgraph::pv.IntCurrentDriver;
      modeinfo = ufpgraph::searchmode(ufpgraph::pv.IntCurrentDriver, mode);
    }
    break;
  }
  }
  if (!(modeinfo != nullptr)) {
    ufpgraph::pv._GraphResult = ufpgraph::grInvalidMode;
    return;
  }
  // reset all hooks...
  ufpgraph::DefaultHooks();
  // required hooks - returns error if no hooks to these
  // routines.
  if (modeinfo->DirectPutPixel != nullptr) {
    ufpgraph::v.DirectPutPixel = modeinfo->DirectPutPixel;
  } else {
    ufpgraph::DefaultHooks();
    ufpgraph::pv._GraphResult = ufpgraph::grInvalidMode;
    return;
  }
  if (modeinfo->PutPixel != nullptr) {
    ufpgraph::v.PutPixel = modeinfo->PutPixel;
  } else {
    ufpgraph::DefaultHooks();
    ufpgraph::pv._GraphResult = ufpgraph::grInvalidMode;
    return;
  }
  if (modeinfo->GetPixel != nullptr) {
    ufpgraph::v.GetPixel = modeinfo->GetPixel;
  } else {
    ufpgraph::DefaultHooks();
    ufpgraph::pv._GraphResult = ufpgraph::grInvalidMode;
    return;
  }
  if (modeinfo->SetRGBPalette != nullptr) {
    ufpgraph::v.SetRGBPalette = modeinfo->SetRGBPalette;
  } else {
    ufpgraph::DefaultHooks();
    ufpgraph::pv._GraphResult = ufpgraph::grInvalidMode;
    return;
  }
  if (modeinfo->GetRGBPalette != nullptr) {
    ufpgraph::v.GetRGBPalette = modeinfo->GetRGBPalette;
  } else {
    ufpgraph::DefaultHooks();
    ufpgraph::pv._GraphResult = ufpgraph::grInvalidMode;
    return;
  }
  // optional hooks.
  if (modeinfo->SetAllPalette != nullptr) {
    ufpgraph::v.SetAllPalette = modeinfo->SetAllPalette;
  }
  if (modeinfo->ClearViewPort != nullptr) {
    ufpgraph::v.ClearViewPort = modeinfo->ClearViewPort;
  }
  if (modeinfo->PutImage != nullptr) {
    ufpgraph::v.PutImage = modeinfo->PutImage;
  }
  if (modeinfo->GetImage != nullptr) {
    ufpgraph::v.GetImage = modeinfo->GetImage;
  }
  if (modeinfo->ImageSize != nullptr) {
    ufpgraph::v.ImageSize = modeinfo->ImageSize;
  }
  if (modeinfo->GetScanLine != nullptr) {
    ufpgraph::v.GetScanLine = modeinfo->GetScanLine;
  }
  if (modeinfo->Line != nullptr) {
    ufpgraph::v.Line = modeinfo->Line;
  }
  if (modeinfo->InternalEllipse != nullptr) {
    ufpgraph::v.InternalEllipse = modeinfo->InternalEllipse;
  }
  if (modeinfo->PatternLine != nullptr) {
    ufpgraph::v.PatternLine = modeinfo->PatternLine;
  }
  if (modeinfo->HLine != nullptr) {
    ufpgraph::v.HLine = modeinfo->HLine;
  }
  if (modeinfo->VLine != nullptr) {
    ufpgraph::v.VLine = modeinfo->VLine;
  }
  if (modeinfo->SetVisualPage != nullptr) {
    ufpgraph::v.SetVisualPage = modeinfo->SetVisualPage;
  }
  if (modeinfo->SetActivePage != nullptr) {
    ufpgraph::v.SetActivePage = modeinfo->SetActivePage;
  }
  if (modeinfo->OutTextXY != nullptr) {
    ufpgraph::v.OutTextXY = modeinfo->OutTextXY;
  }
  if (modeinfo->SetBKColor != nullptr) {
    ufpgraph::v.SetBkColor = modeinfo->SetBKColor;
  }
  if (modeinfo->GetBKColor != nullptr) {
    ufpgraph::v.GetBkColor = modeinfo->GetBKColor;
  }
  ufpgraph::pv.IntCurrentMode = modeinfo->ModeNumber;
  // fix by nickysn: always set *both* IntCurrentDriver and IntCurrentNewDriver to the
  // *correct* old & new style driver numbers. Solves a lot of bugs, e.g. when using InitGraph
  // with a new style driver/mode and then later using SetGraphMode(GetGraphMode)
  ufpgraph::pv.IntCurrentDriver = modeinfo->DriverNumber;
  ufpgraph::res2Mode(modeinfo->MaxX + 1, modeinfo->MaxY + 1, modeinfo->MaxColor, ufpgraph::pv.IntCurrentNewDriver, dummyNewModeNr);
  ufpgraph::pv.XAspect = modeinfo->XAspect;
  ufpgraph::pv.YAspect = modeinfo->YAspect;
  ufpgraph::pv.MaxX = modeinfo->MaxX;
  ufpgraph::pv.MaxY = modeinfo->MaxY;
  ufpgraph::pv.HardwarePages = modeinfo->Hardwarepages;
  ufpgraph::pv.MaxColor = modeinfo->MaxColor;
  ufpgraph::pv.PaletteSize = modeinfo->PaletteSize;
  // is this a direct color mode?
  ufpgraph::pv.DirectColor = modeinfo->DirectColor;
  // now actually initialize the video mode...
  // check first if the routine exists
  if (!(modeinfo->InitMode != nullptr)) {
    ufpgraph::DefaultHooks();
    ufpgraph::pv._GraphResult = ufpgraph::grInvalidMode;
    return;
  }
  ufpgraph::pv._GraphResult = ufpgraph::grOk;
  modeinfo->InitMode();
  if (ufpgraph::pv._GraphResult != ufpgraph::grOk) {
    ufpgraph::DefaultHooks();
    return;
  }
  ufpgraph::pv.IsGraphMode = true;
  // It is very important that this call be made
  // AFTER the other variables have been setup.
  // Since it calls some routines which rely on
  // those variables.
  ufpgraph::v.SetActivePage(0);
  ufpgraph::v.SetVisualPage(0);
  ufpgraph::SetViewPort(0, 0, ufpgraph::pv.MaxX, ufpgraph::pv.MaxY, true);
  ufpgraph::GraphDefaults();
}

void RestoreCrtMode() {
  ufpgraph::pv.IsGraphMode = false;
  ufpgraph::v.RestoreVideoState();
}

i16 InstallUserDriver(rt::PStr<255> Name, void* AutoDetectPtr) {
  i16 InstallUserDriver_r;
  ufpgraph::pv._GraphResult = ufpgraph::grError;
  InstallUserDriver_r = ufpgraph::grError;
  return InstallUserDriver_r;
}

i16 RegisterBGIDriver(void* driver) {
  i16 RegisterBGIDriver_r;
  ufpgraph::pv._GraphResult = ufpgraph::grError;
  RegisterBGIDriver_r = ufpgraph::grError;
  return RegisterBGIDriver_r;
}

// -----------------------------------------------------------------
void Arc(i16 X, i16 Y, u16 StAngle, u16 EndAngle, u16 Radius) {
  // Only if we are using thickwidths lines do we accept
  // XORput write modes.
  // OldWriteMode := CurrentWriteMode;
  // if (LineInfo.Thickness = NormWidth) then
  // CurrentWriteMode := NormalPut;
  ufpgraph::v.InternalEllipse(X, Y, Radius, rt::idiv((i64)(i32)Radius * ufpgraph::pv.XAspect, ufpgraph::pv.YAspect), StAngle, EndAngle, (ufpgraph::TProcAnon_11)(void*)&ufpgraph::DummyPatternLine);
}

void Ellipse(i16 X, i16 Y, u16 stAngle, u16 EndAngle, u16 XRadius, u16 YRadius) {
  ufpgraph::v.InternalEllipse(X, Y, XRadius, YRadius, stAngle, EndAngle, (ufpgraph::TProcAnon_11)(void*)&ufpgraph::DummyPatternLine);
}

void FillEllipse(i16 X, i16 Y, u16 XRadius, u16 YRadius) {
  ufpgraph::v.InternalEllipse(X, Y, XRadius, YRadius, 0, 360, ufpgraph::v.PatternLine);
}

void CircleDefault(i16 X, i16 Y, u16 Radius) {
  ufpgraph::ArcCoordsType OriginalArcInfo;
  u16 OldWriteMode;
  if (Radius == 0) {
    return;
  }
  if (Radius == 1) {
    // only normal put mode is supported by a call to PutPixel
    ufpgraph::v.PutPixel(X, Y, ufpgraph::pv.CurrentColor);
    return;
  }
  // save state of arc information
  // because it is not needed for
  // a circle call.
  rt::move(&ufpgraph::pv.ArcCall, &OriginalArcInfo, (int)sizeof(ufpgraph::ArcCoordsType));
  if (ufpgraph::pv.LineInfo.thickness == ufpgraph::NormWidth) {
    OldWriteMode = ufpgraph::pv.CurrentWriteMode;
    ufpgraph::pv.CurrentWriteMode = ufpgraph::CopyPut;
  }
  // Adjust for screen aspect ratio
  ufpgraph::v.InternalEllipse(X, Y, Radius, rt::idiv((i64)(i32)Radius * ufpgraph::pv.XAspect, ufpgraph::pv.YAspect), 0, 360, (ufpgraph::TProcAnon_11)(void*)&ufpgraph::DummyPatternLine);
  if (ufpgraph::pv.LineInfo.thickness == ufpgraph::NormWidth) {
    ufpgraph::pv.CurrentWriteMode = OldWriteMode;
  }
  // restore arc information
  rt::move(&OriginalArcInfo, &ufpgraph::pv.ArcCall, (int)sizeof(ufpgraph::ArcCoordsType));
}

void SectorPL(i16 x1, i16 x2, i16 y) {
  i16 plx1;
  i16 plx2;
  if (x1 == -32767) {
    if (x2 == 32766) {
      // no ellipse points drawn on this line
      if ((y < ufpgraph::pv.ArcCall.y && y > ufpgraph::pv.ArcCall.ystart) || (y > ufpgraph::pv.ArcCall.y && y < ufpgraph::pv.ArcCall.ystart)) {
        // there is a part of the sector at this y coordinate, but no
        // ellips points are plotted on this line, so draw a patternline
        // between the lines connecting (arccall.x,arccall.y) with
        // the start and the end of the arc (JM)
        // use: y-y1=(y2-y1)/(x2-x1)*(x-x1) =>
        // x = (y-y1)/(y2-y1)*(x2-x1)+x1
        plx1 = rt::idiv((i64)(y - ufpgraph::pv.ArcCall.y) * (ufpgraph::pv.ArcCall.xstart - ufpgraph::pv.ArcCall.x), ufpgraph::pv.ArcCall.ystart - ufpgraph::pv.ArcCall.y) + ufpgraph::pv.ArcCall.x;
        plx2 = rt::idiv((i64)(y - ufpgraph::pv.ArcCall.y) * (ufpgraph::pv.ArcCall.xend - ufpgraph::pv.ArcCall.x), ufpgraph::pv.ArcCall.yend - ufpgraph::pv.ArcCall.y) + ufpgraph::pv.ArcCall.x;
        if (plx1 > plx2) {
          plx1 = plx1 ^ plx2;
          plx2 = plx1 ^ plx2;
          plx1 = plx1 ^ plx2;
        }
      } else {
        return;
      }
    } else {
      // the arc is plotted at the right side, but not at the left side,
      // fill till the line between (ArcCall.X,ArcCall.Y) and
      // (ArcCall.XStart,ArcCall.YStart)
      if (y < ufpgraph::pv.ArcCall.y) {
        plx1 = rt::idiv((i64)(y - ufpgraph::pv.ArcCall.y) * (ufpgraph::pv.ArcCall.xend - ufpgraph::pv.ArcCall.x), ufpgraph::pv.ArcCall.yend - ufpgraph::pv.ArcCall.y) + ufpgraph::pv.ArcCall.x;
      } else if (y > ufpgraph::pv.ArcCall.y) {
        plx1 = rt::idiv((i64)(y - ufpgraph::pv.ArcCall.y) * (ufpgraph::pv.ArcCall.xstart - ufpgraph::pv.ArcCall.x), ufpgraph::pv.ArcCall.ystart - ufpgraph::pv.ArcCall.y) + ufpgraph::pv.ArcCall.x;
      } else {
        plx1 = ufpgraph::pv.ArcCall.x;
      }
      plx2 = x2;
    }
  } else if (x2 == 32766) {
    // the arc is plotted at the left side, but not at the rigth side.
    // the right limit can be either the first or second line. Just take
    // the closest one, but watch out for division by zero!
    if (y < ufpgraph::pv.ArcCall.y) {
      plx2 = rt::idiv((i64)(y - ufpgraph::pv.ArcCall.y) * (ufpgraph::pv.ArcCall.xstart - ufpgraph::pv.ArcCall.x), ufpgraph::pv.ArcCall.ystart - ufpgraph::pv.ArcCall.y) + ufpgraph::pv.ArcCall.x;
    } else if (y > ufpgraph::pv.ArcCall.y) {
      plx2 = rt::idiv((i64)(y - ufpgraph::pv.ArcCall.y) * (ufpgraph::pv.ArcCall.xend - ufpgraph::pv.ArcCall.x), ufpgraph::pv.ArcCall.yend - ufpgraph::pv.ArcCall.y) + ufpgraph::pv.ArcCall.x;
    } else {
      plx2 = ufpgraph::pv.ArcCall.x;
    }
    plx1 = x1;
  } else {
    // the arc is plotted at both sides
    plx1 = x1;
    plx2 = x2;
  }
  if (plx2 > plx1) {
    ufpgraph::v.PatternLine(plx1, plx2, y);
  }
}

void Sector(i16 x, i16 y, u16 StAngle, u16 EndAngle, u16 XRadius, u16 YRadius) {
  u16 TmpAngle;
  // sector does not draw counter-clock wise
  StAngle = StAngle % 361;
  EndAngle = EndAngle % 361;
  if (EndAngle < StAngle) {
    TmpAngle = EndAngle;
    EndAngle = StAngle;
    StAngle = TmpAngle;
  }
  ufpgraph::v.InternalEllipse(x, y, XRadius, YRadius, StAngle, EndAngle, (ufpgraph::TProcAnon_11)(void*)&ufpgraph::SectorPL);
  ufpgraph::v.Line(ufpgraph::pv.ArcCall.xstart, ufpgraph::pv.ArcCall.ystart, x, y);
  ufpgraph::v.Line(x, y, ufpgraph::pv.ArcCall.xend, ufpgraph::pv.ArcCall.yend);
}

void SetFillStyle(u16 Pattern, u16 Color) {
  // on invalid input, the current fill setting will be
  // unchanged.
  if (Pattern > ufpgraph::UserFill || Color > ufpgraph::GetMaxColor()) {
    ufpgraph::pv._GraphResult = ufpgraph::grError;
    return;
  }
  ufpgraph::pv.FillSettings.color = Color;
  ufpgraph::pv.FillSettings.pattern = Pattern;
}

void SetFillPattern(ufpgraph::FillPatternType Pattern, u16 Color) {
  i16 i;
  if (Color > ufpgraph::GetMaxColor()) {
    ufpgraph::pv._GraphResult = ufpgraph::grError;
    return;
  }
  ufpgraph::pv.FillSettings.color = Color;
  ufpgraph::pv.FillSettings.pattern = ufpgraph::UserFill;
  // Save the pattern in the buffer
  for (rt::Up f24(i, 1, 8); f24.go; f24.next()) {
    ufpgraph::c.fillpatternTable[ufpgraph::UserFill][i] = Pattern[i];
  }
}

void Bar(i16 x1, i16 y1, i16 x2, i16 y2) {
  i16 y;
  u16 origcolor;
  ufpgraph::LineSettingsType origlinesettings;
  i16 origwritemode;
  origlinesettings = ufpgraph::pv.LineInfo;
  origcolor = ufpgraph::pv.CurrentColor;
  if (y1 > y2) {
    y = y1;
    y1 = y2;
    y2 = y;
  }
  if (x1 > x2) {
    y = x1;
    x1 = x2;
    x2 = y;
  }
  // Always copy mode for Bars
  origwritemode = ufpgraph::pv.CurrentWriteMode;
  ufpgraph::pv.CurrentWriteMode = ufpgraph::CopyPut;
  // All lines used are of this style
  ufpgraph::pv.LineInfo.linestyle = ufpgraph::SolidLn;
  ufpgraph::pv.LineInfo.thickness = ufpgraph::NormWidth;
  switch (ufpgraph::pv.FillSettings.pattern) {
  case ufpgraph::EmptyFill: {
    ufpgraph::pv.CurrentColor = ufpgraph::pv.CurrentBkColor;
    for (rt::Up f25(y, y1, y2); f25.go; f25.next()) {
      ufpgraph::v.HLine(x1, x2, y);
    }
    break;
  }
  case ufpgraph::SolidFill: {
    ufpgraph::pv.CurrentColor = ufpgraph::pv.FillSettings.color;
    for (rt::Up f26(y, y1, y2); f26.go; f26.next()) {
      ufpgraph::v.HLine(x1, x2, y);
    }
    break;
  }
  default: {
    {
      ufpgraph::pv.CurrentColor = ufpgraph::pv.FillSettings.color;
      for (rt::Up f27(y, y1, y2); f27.go; f27.next()) {
        ufpgraph::v.PatternLine(x1, x2, y);
      }
    }
    break;
  }
  }
  ufpgraph::pv.CurrentColor = origcolor;
  ufpgraph::pv.LineInfo = origlinesettings;
  ufpgraph::pv.CurrentWriteMode = origwritemode;
}

void Bar3D(i16 x1, i16 y1, i16 x2, i16 y2, u16 depth, Bool top) {
  i16 origwritemode;
  i16 OldX;
  i16 OldY;
  if (x1 > x2) {
    OldX = x1;
    x1 = x2;
    x2 = OldX;
  }
  if (y1 > y2) {
    OldY = y1;
    y1 = y2;
    y2 = OldY;
  }
  origwritemode = ufpgraph::pv.CurrentWriteMode;
  ufpgraph::pv.CurrentWriteMode = ufpgraph::CopyPut;
  ufpgraph::Bar(x1, y1, x2, y2);
  ufpgraph::Rectangle(x1, y1, x2, y2);
  // Current CP should not be updated in Bar3D
  // therefore save it and then restore it on
  // exit.
  OldX = ufpgraph::pv.CurrentX;
  OldY = ufpgraph::pv.CurrentY;
  if (top) {
    ufpgraph::MoveTo(x1, y1);
    ufpgraph::LineTo(x1 + depth, y1 - depth);
    ufpgraph::LineTo(x2 + depth, y1 - depth);
    ufpgraph::LineTo(x2, y1);
  }
  if (depth != 0) {
    ufpgraph::MoveTo(x2 + depth, y1 - depth);
    ufpgraph::LineTo(x2 + depth, y2 - depth);
    ufpgraph::LineTo(x2, y2);
  }
  // restore CP
  ufpgraph::pv.CurrentX = OldX;
  ufpgraph::pv.CurrentY = OldY;
  ufpgraph::pv.CurrentWriteMode = origwritemode;
}

// --------------------------------------------------------------------------
// COLOR AND PALETTE ROUTINES
// --------------------------------------------------------------------------
void SetColor(u16 Color) {
  ufpgraph::pv.CurrentColor = Color;
}

u16 GetColor() {
  u16 GetColor_r;
  GetColor_r = ufpgraph::pv.CurrentColor;
  return GetColor_r;
}

u16 GetBkColorDefault() {
  u16 GetBkColorDefault_r;
  GetBkColorDefault_r = ufpgraph::pv.CurrentBkColor;
  return GetBkColorDefault_r;
}

void SetBkColorDefault(u16 ColorNum) {
  ufpgraph::ViewPortType ViewPort;
  ufpgraph::GetViewSettings(ViewPort);
  ufpgraph::SetViewPort(0, 0, ufpgraph::pv.MaxX, ufpgraph::pv.MaxY, false);
  ufpgraph::pv.CurrentBkColor = ColorNum;
  // ClearViewPort;
  if (!ufpgraph::pv.DirectColor && ColorNum < 256) {
    ufpgraph::v.SetRGBPalette(0, ufpgraph::pc.DefaultColors[ColorNum].Red, ufpgraph::pc.DefaultColors[ColorNum].Green, ufpgraph::pc.DefaultColors[ColorNum].Blue);
  }
  ufpgraph::SetViewPort(ViewPort.x1, ViewPort.y1, ViewPort.x2, ViewPort.y2, ViewPort.Clip);
}

u16 GetMaxColor() {
  u16 GetMaxColor_r;
  GetMaxColor_r = (i64)ufpgraph::pv.MaxColor - 1;
  return GetMaxColor_r;
}

void MoveRel(i16 Dx, i16 Dy) {
  ufpgraph::pv.CurrentX = ufpgraph::pv.CurrentX + Dx;
  ufpgraph::pv.CurrentY = ufpgraph::pv.CurrentY + Dy;
}

void MoveTo(i16 X, i16 Y) {
  ufpgraph::pv.CurrentX = X;
  ufpgraph::pv.CurrentY = Y;
}

rt::PStr<255> GraphErrorMsg(i16 ErrorCode) {
  rt::PStr<255> GraphErrorMsg_r;
  GraphErrorMsg_r.len = 0;
  switch (ErrorCode) {
  case ufpgraph::grOk: case ufpgraph::grFileNotFound: case ufpgraph::grInvalidDriver: {
    return GraphErrorMsg_r;
    break;
  }
  case ufpgraph::grNoInitGraph: {
    rt::sassign(GraphErrorMsg_r, rt::lit("Graphics driver not installed"));
    break;
  }
  case ufpgraph::grNotDetected: {
    rt::sassign(GraphErrorMsg_r, rt::lit("Graphics hardware not detected"));
    break;
  }
  case ufpgraph::grNoLoadMem: case ufpgraph::grNoScanMem: case ufpgraph::grNoFloodMem: {
    rt::sassign(GraphErrorMsg_r, rt::lit("Not enough memory for graphics"));
    break;
  }
  case ufpgraph::grNoFontMem: {
    rt::sassign(GraphErrorMsg_r, rt::lit("Not enough memory to load font"));
    break;
  }
  case ufpgraph::grFontNotFound: {
    rt::sassign(GraphErrorMsg_r, rt::lit("Font file not found"));
    break;
  }
  case ufpgraph::grInvalidMode: {
    rt::sassign(GraphErrorMsg_r, rt::lit("Invalid graphics mode"));
    break;
  }
  case ufpgraph::grError: {
    rt::sassign(GraphErrorMsg_r, rt::lit("Graphics error"));
    break;
  }
  case ufpgraph::grIOerror: {
    rt::sassign(GraphErrorMsg_r, rt::lit("Graphics I/O error"));
    break;
  }
  case ufpgraph::grInvalidFont: case ufpgraph::grInvalidFontNum: {
    rt::sassign(GraphErrorMsg_r, rt::lit("Invalid font"));
    break;
  }
  case ufpgraph::grInvalidVersion: {
    rt::sassign(GraphErrorMsg_r, rt::lit("Invalid driver version"));
    break;
  }
  }
  return GraphErrorMsg_r;
}

i16 GetMaxX() {
  i16 GetMaxX_r;
  GetMaxX_r = ufpgraph::pv.MaxX;
  return GetMaxX_r;
}

i16 GetMaxY() {
  i16 GetMaxY_r;
  GetMaxY_r = ufpgraph::pv.MaxY;
  return GetMaxY_r;
}

i16 GraphResult() {
  i16 GraphResult_r;
  GraphResult_r = ufpgraph::pv._GraphResult;
  ufpgraph::pv._GraphResult = ufpgraph::grOk;
  return GraphResult_r;
}

i16 GetX() {
  i16 GetX_r;
  GetX_r = ufpgraph::pv.CurrentX;
  return GetX_r;
}

i16 GetY() {
  i16 GetY_r;
  GetY_r = ufpgraph::pv.CurrentY;
  return GetY_r;
}

rt::PStr<255> GetDriverName() {
  rt::PStr<255> GetDriverName_r;
  rt::sassign(GetDriverName_r, rt::sv(ufpgraph::pv.DriverName));
  return GetDriverName_r;
}

void GraphDefaults() {
  i16 i;
  ufpgraph::pv.LineInfo.linestyle = ufpgraph::SolidLn;
  ufpgraph::pv.LineInfo.thickness = ufpgraph::NormWidth;
  // reset line style pattern
  for (rt::Up f28(i, 0, 15); f28.go; f28.next()) {
    ufpgraph::pc.LinePatterns[i] = true;
  }
  // By default, according to the TP prog's reference
  // the default pattern is solid, and the default
  // color is the maximum color in the palette.
  ufpgraph::pv.FillSettings.color = ufpgraph::GetMaxColor();
  ufpgraph::pv.FillSettings.pattern = ufpgraph::SolidFill;
  // GraphDefaults resets the User Fill pattern to $ff
  // checked with VGA BGI driver - CEC
  for (rt::Up f29(i, 1, 8); f29.go; f29.next()) {
    ufpgraph::c.fillpatternTable[ufpgraph::UserFill][i] = 255;
  }
  ufpgraph::pv.CurrentColor = ufpgraph::white;
  ufpgraph::pv.ClipPixels = true;
  // Reset the viewport
  ufpgraph::pv.StartXViewPort = 0;
  ufpgraph::pv.StartYViewPort = 0;
  ufpgraph::pv.ViewWidth = ufpgraph::pv.MaxX;
  ufpgraph::pv.ViewHeight = ufpgraph::pv.MaxY;
  // Reset CP
  ufpgraph::pv.CurrentX = 0;
  ufpgraph::pv.CurrentY = 0;
  ufpgraph::v.SetBkColor(ufpgraph::black);
  // normal write mode
  ufpgraph::pv.CurrentWriteMode = ufpgraph::CopyPut;
  // set font style
  ufpgraph::pv.CurrentTextInfo.font = ufpgraph::DefaultFont;
  ufpgraph::pv.CurrentTextInfo.direction = ufpgraph::HorizDir;
  ufpgraph::pv.CurrentTextInfo.charsize = 1;
  ufpgraph::pv.CurrentTextInfo.horiz = ufpgraph::LeftText;
  ufpgraph::pv.CurrentTextInfo.vert = ufpgraph::TopText;
}

void GetAspectRatio(u16& Xasp, u16& Yasp) {
  Xasp = ufpgraph::pv.XAspect;
  Yasp = ufpgraph::pv.YAspect;
}

void SetAspectRatio(u16 Xasp, u16 Yasp) {
  ufpgraph::pv.XAspect = Xasp;
  ufpgraph::pv.YAspect = Yasp;
}

void SetWriteMode(i16 WriteMode) {
  switch (WriteMode) {
  case ufpgraph::XORPut: case ufpgraph::AndPut: {
    ufpgraph::pv.CurrentWriteMode = ufpgraph::XORPut;
    break;
  }
  case ufpgraph::NotPut: case ufpgraph::OrPut: case ufpgraph::CopyPut: {
    ufpgraph::pv.CurrentWriteMode = ufpgraph::CopyPut;
    break;
  }
  }
}

void SetWriteModeEx(i16 WriteMode) {
  if (WriteMode >= ufpgraph::CopyPut && WriteMode <= ufpgraph::NotPut) {
    ufpgraph::pv.CurrentWriteMode = WriteMode;
  }
}

void GetFillSettings(ufpgraph::FillSettingsType& Fillinfo) {
  Fillinfo = ufpgraph::pv.FillSettings;
}

void GetFillPattern(ufpgraph::FillPatternType& FillPattern) {
  FillPattern = ufpgraph::c.fillpatternTable[ufpgraph::UserFill];
}

void DrawPoly(u16 numpoints, void* polypoints) {
  i32 i;
  i32 j;
  i32 LastPolygonStart;
  Bool Closing;
  if (numpoints < 2) {
    // nickysn: TP7 doesn't return error here
    // _GraphResult := grError;
    return;
  }
  Closing = false;
  LastPolygonStart = 0;
  for (rt::Up f30(i, 0, numpoints - 2); f30.go; f30.next()) {
    // skip an edge after each 'closing' edge
    if (!Closing) {
      ufpgraph::v.Line((*(ufpgraph::pt_2*)polypoints)[i].x, (*(ufpgraph::pt_2*)polypoints)[i].y, (*(ufpgraph::pt_2*)polypoints)[(i64)i + 1].x, (*(ufpgraph::pt_2*)polypoints)[(i64)i + 1].y);
    }
    // check if the current edge is 'closing'. This means that it 'closes'
    // the polygon by going back to the first point of the polygon.
    // Also, 0-length edges are never considered 'closing'.
    if (((*(ufpgraph::pt_2*)polypoints)[(i64)i + 1].x != (*(ufpgraph::pt_2*)polypoints)[i].x || (*(ufpgraph::pt_2*)polypoints)[(i64)i + 1].y != (*(ufpgraph::pt_2*)polypoints)[i].y) && LastPolygonStart < i && ((*(ufpgraph::pt_2*)polypoints)[(i64)i + 1].x == (*(ufpgraph::pt_2*)polypoints)[LastPolygonStart].x && (*(ufpgraph::pt_2*)polypoints)[(i64)i + 1].y == (*(ufpgraph::pt_2*)polypoints)[LastPolygonStart].y)) {
      Closing = true;
      LastPolygonStart = (i64)i + 2;
    } else {
      Closing = false;
    }
  }
}

void PieSlice(i16 X, i16 Y, i16 stangle, i16 endAngle, u16 Radius) {
  ufpgraph::Sector(X, Y, stangle, endAngle, Radius, rt::idiv((i64)(i32)Radius * ufpgraph::pv.XAspect, ufpgraph::pv.YAspect));
}

// This file is part of the Free Pascal run time library.
// Copyright (c) 1999-2000 by Thomas Schatzl and Carl Eric Codere
// This include implements polygon filling and flood filling.
// See the file COPYING.FPC, included in this distribution,
// for details about the copyright.
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
// **********************************************************************
// simple descriptive name
i32 max(i32 a, i32 b) {
  i32 max_r;
  max_r = b;
  if (a > b) {
    max_r = a;
  }
  return max_r;
}

// here too
i32 min(i32 a, i32 b) {
  i32 min_r;
  min_r = b;
  if (a < b) {
    min_r = a;
  }
  return min_r;
}

void FillPoly(u16 numpoints, void* polypoints) {
  i32 nActive;
  i32 nNextEdge;
  ufpgraph::PointType p0;
  ufpgraph::PointType p1;
  i32 i;
  i32 j;
  i32 gap;
  i32 x0;
  i32 x1;
  i32 y;
  i32 nEdges;
  ufpgraph::tedgearray* ET;
  ufpgraph::tpedgearray* GET;
  ufpgraph::tpedgearray* AET;
  ufpgraph::tedge* t;
  ufpgraph::PointType* ptable;
  i32 LastPolygonStart;
  Bool Closing;
  Bool PrevClosing;
  // /********************************************************************
  // * Add entries to the global edge table.  The global edge table has a
  // * bucket for each scan line in the polygon. Each bucket contains all
  // * the edges whose yMin == yScanline.  Each bucket contains the yMax,
  // * the x coordinate at yMax, and the denominator of the slope (dX)
  // */
  rt::getmem(ET, (int)sizeof(ufpgraph::tedge) * numpoints);
  rt::getmem(GET, 8 * numpoints);
  rt::getmem(AET, 8 * numpoints);
  ptable = (ufpgraph::PointType*)polypoints;
  // check for getmem success
  nEdges = 0;
  LastPolygonStart = 0;
  Closing = false;
  for (rt::Up f31(i, 0, numpoints - 1); f31.go; f31.next()) {
    p0 = ptable[i];
    if ((i64)i + 1 >= numpoints) {
      p1 = ptable[0];
    } else {
      p1 = ptable[(i64)i + 1];
    }
    // save the 'closing' flag for the previous edge
    PrevClosing = Closing;
    // check if the current edge is 'closing'. This means that it 'closes'
    // the polygon by going back to the first point of the polygon.
    // Also, 0-length edges are never considered 'closing'.
    if ((p1.x != ptable[i].x || p1.y != ptable[i].y) && LastPolygonStart < i && (p1.x == ptable[LastPolygonStart].x && p1.y == ptable[LastPolygonStart].y)) {
      Closing = true;
      LastPolygonStart = (i64)i + 2;
    } else {
      Closing = false;
    }
    // skip current edge if the previous edge was 'closing'. This is TP7 compatible
    if (PrevClosing) {
      continue;
    }
    // draw the edges
    // nickysn: moved after drawing the filled area
    // Line(p0.x,p0.y,p1.x,p1.y);
    // ignore if this is a horizontal edge
    if (p0.y == p1.y) {
      continue;
    }
    // swap ptable if necessary to ensure p0 contains yMin
    if (p0.y > p1.y) {
      p0 = p1;
      p1 = ptable[i];
    }
    // create the new edge
    (*ET)[nEdges].yMin = p0.y;
    (*ET)[nEdges].yMax = p1.y;
    (*ET)[nEdges].x = p0.x;
    (*ET)[nEdges].dX = p1.x - p0.x;
    (*ET)[nEdges].dY = p1.y - p0.y;
    (*ET)[nEdges].frac = 0;
    (*GET)[nEdges] = &(*ET)[nEdges];
    ++nEdges;
  }
  // sort the GET on ymin
  gap = 1;
  while (gap < nEdges) {
    gap = 3 * (i64)gap + 1;
  }
  gap = gap / 3;
  while (gap > 0) {
    for (rt::Up f32(i, gap, (i64)nEdges - 1); f32.go; f32.next()) {
      j = (i64)i - gap;
      while (j >= 0) {
        if (((*GET)[j])->yMin <= ((*GET)[(i64)j + gap])->yMin) {
          break;
        }
        t = (*GET)[j];
        (*GET)[j] = (*GET)[(i64)j + gap];
        (*GET)[(i64)j + gap] = t;
        j -= gap;
      }
    }
    gap = gap / 3;
  }
  // initialize the active edge table, and set y to first entering edge
  nActive = 0;
  nNextEdge = 0;
  y = ((*GET)[nNextEdge])->yMin;
  // Now process the edges using the scan line algorithm.  Active edges
  // will be added to the Active Edge Table (AET), and inactive edges will
  // be deleted.  X coordinates will be updated with incremental integer
  // arithmetic using the slope (dY / dX) of the edges.
  while (nNextEdge < nEdges || nActive != 0) {
    // Move from the ET bucket y to the AET those edges whose yMin == y
    // (entering edges)
    while (nNextEdge < nEdges && ((*GET)[nNextEdge])->yMin == y) {
      (*AET)[nActive] = (*GET)[nNextEdge];
      ++nActive;
      ++nNextEdge;
    }
    // Remove from the AET those entries for which yMax == y (leaving
    // edges)
    i = 0;
    while (i < nActive) {
      if (((*AET)[i])->yMax == y) {
        --nActive;
        rt::move(&(*AET)[(i64)i + 1], &(*AET)[i], ((i64)nActive - i) * 8);
      } else {
        ++i;
      }
    }
    if (y >= 0) {
      // Now sort the AET on x.  Since the list is usually quite small,
      // the sort is implemented as a simple non-recursive shell sort
      gap = 1;
      while (gap < nActive) {
        gap = 3 * (i64)gap + 1;
      }
      gap = gap / 3;
      while (gap > 0) {
        for (rt::Up f33(i, gap, (i64)nActive - 1); f33.go; f33.next()) {
          j = (i64)i - gap;
          while (j >= 0) {
            if (((*AET)[j])->x <= ((*AET)[(i64)j + gap])->x) {
              break;
            }
            t = (*AET)[j];
            (*AET)[j] = (*AET)[(i64)j + gap];
            (*AET)[(i64)j + gap] = t;
            j -= gap;
          }
        }
        gap = gap / 3;
      }
      // Fill in desired pixels values on scan line y by using pairs of x
      // coordinates from the AET
      i = 0;
      while (i < (i64)nActive - 1) {
        x0 = ((*AET)[i])->x;
        x1 = ((*AET)[(i64)i + 1])->x;
        // Left edge adjustment for positive fraction.  0 is interior.
        if (((*AET)[i])->frac >= 0) {
          ++x0;
        }
        // Right edge adjustment for negative fraction.  0 is exterior.
        if (((*AET)[(i64)i + 1])->frac <= 0) {
          --x1;
        }
        x0 = ufpgraph::max(x0, 0);
        x1 = ufpgraph::min(x1, ufpgraph::pv.ViewWidth);
        // Draw interior spans
        if (x1 >= x0) {
          ufpgraph::v.PatternLine(x0, x1, y);
        }
        i += 2;
      }
    }
    // Update all the x coordinates.  Edges are scan converted using a
    // modified midpoint algorithm (Bresenham's algorithm reduces to the
    // midpoint algorithm for two dimensional lines)
    for (rt::Up f34(i, 0, (i64)nActive - 1); f34.go; f34.next()) {
      t = (*AET)[i];
      // update the fraction by dX
      t->frac += t->dX;
      if (t->dX < 0) {
        while (-(i64)t->frac >= t->dY) {
          t->frac += t->dY;
          --t->x;
        }
      } else {
        while (t->frac >= t->dY) {
          t->frac -= t->dY;
          ++t->x;
        }
      }
    }
    ++y;
    if (y >= ufpgraph::pv.ViewHeight) {
      break;
    }
  }
  // finally, draw the edges
  LastPolygonStart = 0;
  Closing = false;
  for (rt::Up f35(i, 0, numpoints - 1); f35.go; f35.next()) {
    p0 = ptable[i];
    if ((i64)i + 1 >= numpoints) {
      p1 = ptable[0];
    } else {
      p1 = ptable[(i64)i + 1];
    }
    // save the 'closing' flag for the previous edge
    PrevClosing = Closing;
    // check if the current edge is 'closing'. This means that it 'closes'
    // the polygon by going back to the first point of the polygon.
    // Also, 0-length edges are never considered 'closing'.
    if ((p1.x != p0.x || p1.y != p0.y) && LastPolygonStart < i && (p1.x == ptable[LastPolygonStart].x && p1.y == ptable[LastPolygonStart].y)) {
      Closing = true;
      LastPolygonStart = (i64)i + 2;
    } else {
      Closing = false;
    }
    // skip edge if the previous edge was 'closing'. This is TP7 compatible
    if (PrevClosing) {
      continue;
    }
    // draw the edges
    ufpgraph::v.Line(p0.x, p0.y, p1.x, p1.y);
  }
  rt::freemem((void*)ET);
  rt::freemem((void*)GET);
  rt::freemem((void*)AET);
}

// Three buffers for scanlines
void PushPoint(i16 x, i16 y) {
  if (ufpgraph::pv.Buffer.WordIndex < 2045) {
    ufpgraph::pv.Buffer.Words[ufpgraph::pv.Buffer.WordIndex] = x;
    ufpgraph::pv.Buffer.Words[ufpgraph::pv.Buffer.WordIndex + 1] = y;
    ufpgraph::pv.Buffer.WordIndex += 2;
  }
}

void PopPoint(i16& x, i16& y) {
  if (ufpgraph::pv.Buffer.WordIndex > 1) {
    x = ufpgraph::pv.Buffer.Words[ufpgraph::pv.Buffer.WordIndex - 2];
    y = ufpgraph::pv.Buffer.Words[ufpgraph::pv.Buffer.WordIndex - 1];
    ufpgraph::pv.Buffer.WordIndex -= 2;
  } else {
    x = -1;
    y = -1;
  }
}

// ********************************************************
// Procedure AddLinePoints()
// --------------------------------------------------------
// Adds a line segment to the list of lines which will be
// drawn to the screen. The line added is on the specified
// Y axis, from the x1 to x2 coordinates.
// ********************************************************
void AddLinePoints(i16 x1, i16 x2, i16 y) {
  ufpgraph::TFloodLine* temp;
  rt::new_(temp);
  temp->x1 = x1;
  temp->x2 = x2;
  temp->y = y;
  temp->next = (*ufpgraph::pv.DrawnList)[y / ufpgraph::YResDiv];
  (*ufpgraph::pv.DrawnList)[y / ufpgraph::YResDiv] = temp;
}

// ********************************************************
// Procedure AlreadyDrawn()
// --------------------------------------------------------
// This routine searches through the list of segments
// which will be drawn to the screen, and determines  if
// the specified point (x,y) will already be drawn.
// i.e : Checks if the x,y point lies within a known
// segment which will be drawn to the screen. This makes
// sure that we don't draw some segments two times.
// Return TRUE if the point is already in the segment list
// to draw, otherwise returns FALSE.
// ********************************************************
Bool AlreadyDrawn(i16 x, i16 y) {
  ufpgraph::TFloodLine* temp;
  Bool AlreadyDrawn_r;
  AlreadyDrawn_r = false;
  temp = (*ufpgraph::pv.DrawnList)[y / ufpgraph::YResDiv];
  while (temp != nullptr) {
    if (temp->y == y && temp->x1 <= x && temp->x2 >= x) {
      AlreadyDrawn_r = true;
      return AlreadyDrawn_r;
    }
    temp = temp->next;
  }
  return AlreadyDrawn_r;
}

// ********************************************************
// Procedure CleanUpDrawnList
// --------------------------------------------------------
// removes all elements from the DrawnList. Doesn't init
// elements of it with NILL
// ********************************************************
void CleanUpDrawnList() {
  i16 l;
  ufpgraph::TFloodLine* temp1;
  ufpgraph::TFloodLine* temp2;
  for (rt::Up f36(l, 0, ufpgraph::pv.ViewHeight / ufpgraph::YResDiv); f36.go; f36.next()) {
    temp1 = (*ufpgraph::pv.DrawnList)[l];
    while (temp1 != nullptr) {
      temp2 = temp1;
      temp1 = temp1->next;
      rt::freemem((void*)temp2);
    }
  }
}

void FloodFill(i16 x, i16 y, u16 Border) {
  ufpgraph::WordArray* stemp;
  i16 Beginx;
  u8 d;
  u8 e;
  Bool Cont;
  u16 BackupColor;
  i16 x1;
  i16 x2;
  i16 prevy;
  u64 SBufferSize;
  u64 DrawnListSize;
  if (((x < 0 || y < 0) || x > ufpgraph::pv.ViewWidth) || y > ufpgraph::pv.ViewHeight) {
    return;
  }
  DrawnListSize = 8 * (ufpgraph::pv.ViewHeight / ufpgraph::YResDiv + 1);
  // MaxX is based on zero index
  SBufferSize = (ufpgraph::pv.ViewWidth + 1) * 2;
  // A pixel color is represented by a word
  ufpgraph::pv.DrawnList = nullptr;
  ufpgraph::pv.s1 = nullptr;
  ufpgraph::pv.s2 = nullptr;
  ufpgraph::pv.s3 = nullptr;
  rt::getmem(ufpgraph::pv.DrawnList, DrawnListSize);
  rt::getmem(ufpgraph::pv.s1, SBufferSize);
  rt::getmem(ufpgraph::pv.s2, SBufferSize);
  rt::getmem(ufpgraph::pv.s3, SBufferSize);
  if (((!(ufpgraph::pv.DrawnList != nullptr) || !(ufpgraph::pv.s1 != nullptr)) || !(ufpgraph::pv.s2 != nullptr)) || !(ufpgraph::pv.s3 != nullptr)) {
    ufpgraph::pv._GraphResult = ufpgraph::grNoFloodMem;
    if (ufpgraph::pv.s1 != nullptr) {
      rt::freemem((void*)ufpgraph::pv.s1);
    }
    if (ufpgraph::pv.s2 != nullptr) {
      rt::freemem((void*)ufpgraph::pv.s2);
    }
    if (ufpgraph::pv.s3 != nullptr) {
      rt::freemem((void*)ufpgraph::pv.s3);
    }
    if (ufpgraph::pv.DrawnList != nullptr) {
      rt::freemem((void*)ufpgraph::pv.DrawnList);
    }
    return;
  }
  rt::fill(ufpgraph::pv.DrawnList, DrawnListSize, (int)0);
  // init prevy
  prevy = 32767;
  // Save current drawing color
  BackupColor = ufpgraph::pv.CurrentColor;
  ufpgraph::pv.CurrentColor = ufpgraph::pv.FillSettings.color;
  // Index of points to check
  ufpgraph::pv.Buffer.WordIndex = 0;
  ufpgraph::PushPoint(x, y);
  while (ufpgraph::pv.Buffer.WordIndex > 0) {
    ufpgraph::PopPoint(x, y);
    // Get the complete lines for the following
    if (y != prevy) {
      if (prevy - y == 1) {
        // previous line was one below the new one, so the previous s2
        // = new s1
        stemp = ufpgraph::pv.s3;
        ufpgraph::pv.s3 = ufpgraph::pv.s1;
        ufpgraph::pv.s1 = ufpgraph::pv.s2;
        ufpgraph::pv.s2 = stemp;
        ufpgraph::v.GetScanLine(0, ufpgraph::pv.ViewWidth, y - 1, (void*)ufpgraph::pv.s2);
      } else if (y - prevy == 1) {
        // previous line was one above the new one, so the previous s3
        // = new s1
        stemp = ufpgraph::pv.s2;
        ufpgraph::pv.s2 = ufpgraph::pv.s1;
        ufpgraph::pv.s1 = ufpgraph::pv.s3;
        ufpgraph::pv.s3 = stemp;
        ufpgraph::v.GetScanLine(0, ufpgraph::pv.ViewWidth, y + 1, (void*)ufpgraph::pv.s3);
      } else {
        ufpgraph::v.GetScanLine(0, ufpgraph::pv.ViewWidth, y - 1, (void*)ufpgraph::pv.s2);
        ufpgraph::v.GetScanLine(0, ufpgraph::pv.ViewWidth, y, (void*)ufpgraph::pv.s1);
        ufpgraph::v.GetScanLine(0, ufpgraph::pv.ViewWidth, y + 1, (void*)ufpgraph::pv.s3);
      }
    }
    prevy = y;
    // check the current scan line
    {
      while ((*ufpgraph::pv.s1)[x] != Border && x <= ufpgraph::pv.ViewWidth) {
        ++x;
      }
    }
    d = 0;
    e = 0;
    --x;
    Beginx = x;
    {
      do {
        // check the above line
        if (y < ufpgraph::pv.ViewHeight) {
          Cont = (*ufpgraph::pv.s3)[x] != Border && !ufpgraph::AlreadyDrawn(x, y + 1);
          if (e == 0 && Cont) {
            ufpgraph::PushPoint(x, y + 1);
            e = 1;
          } else if (e == 1 && !Cont) {
            e = 0;
          }
        }
        // check the line below
        if (y > 0) {
          Cont = (*ufpgraph::pv.s2)[x] != Border && !ufpgraph::AlreadyDrawn(x, y - 1);
          if (d == 0 && Cont) {
            ufpgraph::PushPoint(x, y - 1);
            d = 1;
          } else if (d == 1 && !Cont) {
            d = 0;
          }
        }
        --x;
      } while (!(x < 0 || (*ufpgraph::pv.s1)[x] == Border));
    }
    // swap the values
    x1 = x + 1;
    x2 = Beginx;
    if (x1 > x2) {
      x = x1;
      x1 = x2;
      x2 = x;
    }
    // Add to the list of drawn lines
    ufpgraph::AddLinePoints(x1, x2, y);
    ufpgraph::v.PatternLine(x1, x2, y);
  }
  // end while
  rt::freemem((void*)ufpgraph::pv.s1);
  rt::freemem((void*)ufpgraph::pv.s2);
  rt::freemem((void*)ufpgraph::pv.s3);
  ufpgraph::CleanUpDrawnList();
  rt::freemem((void*)ufpgraph::pv.DrawnList);
  ufpgraph::pv.CurrentColor = BackupColor;
}

// * Stroke Data Base           *
// Stroke_count: Array[0..MaxChars] of smallint;
// * Stroke Count Table *
// ***************************************************************************
// Internal support routines
// ***************************************************************************
rt::PStr<255> ConvertString(const rt::PStr<255>& OrigString) {
  i16 i;
  rt::PStr<255> ConvResult;
  rt::PStr<255> ConvertString_r;
  if (ufpgraph::c.GraphStringTransTable == nullptr) {
    rt::sassign(ConvertString_r, rt::sv(OrigString));
  } else {
    rt::setlength(ConvResult, OrigString.len);
    for (rt::Up f37(i, 1, OrigString.len); f37.go; f37.next()) {
      ConvResult[i] = (*ufpgraph::c.GraphStringTransTable)[OrigString[i]];
    }
    rt::sassign(ConvertString_r, rt::sv(ConvResult));
  }
  return ConvertString_r;
}

Bool testfont(Char* p) {
  Bool testfont_r;
  testfont_r = p[0] == 'P' && p[1] == 'K' && p[2] == 0x08 && p[3] == 0x08;
  return testfont_r;
}

i16 InstallUserFont(const rt::PStr<255>& FontFileName) {
  i16 InstallUserFont_r;
  ufpgraph::pv._GraphResult = ufpgraph::grOk;
  // first check if we do not allocate too many fonts!
  if (ufpgraph::pv.installedfonts == ufpgraph::maxfonts) {
    ufpgraph::pv._GraphResult = ufpgraph::grError;
    InstallUserFont_r = ufpgraph::DefaultFont;
    return InstallUserFont_r;
  }
  ++ufpgraph::pv.installedfonts;
  rt::sassign(ufpgraph::pv.fonts[ufpgraph::pv.installedfonts].name, rt::sv(FontFileName));
  ufpgraph::pv.fonts[ufpgraph::pv.installedfonts].instr = nullptr;
  ufpgraph::pv.fonts[ufpgraph::pv.installedfonts].instrlength = 0;
  InstallUserFont_r = ufpgraph::pv.installedfonts;
  return InstallUserFont_r;
}

i16 Decode(Char byte1, Char byte2, i16& x, i16& y) {
  i8 b1;
  i8 b2;
  i16 Decode_r;
  b1 = (i8)byte1;
  b2 = (i8)byte2;
  // Decode the CHR OPCODE
  Decode_r = (u8)(rt::shrs((i8)(b1 & 128), 6) + rt::shrs((i8)(b2 & 128), 7));
  // Now get the X,Y coordinates
  // bit 0..7 only which are considered
  // signed values.
  // disable range check mode
  b1 = b1 & 127;
  b2 = b2 & 127;
  // Now if the MSB of these values are set
  // then the value is signed, therefore we
  // sign extend it...
  if ((b1 & 64) != 0) {
    b1 = b1 | 128;
  }
  if ((b2 & 64) != 0) {
    b2 = b2 | 128;
  }
  x = (i16)b1;
  y = (i16)b2;
  return Decode_r;
}

i16 unpack(Char* buf, i16 index, ufpgraph::TStrokes& Stroke) {
  ufpgraph::TStrokes po;
  i16 num_ops;
  u16 opcode;
  u16 i;
  u16 opc;
  i16 counter;
  i16 lindex;
  i16 jx;
  i16 jy;
  i16 unpack_r;
  num_ops = 0;
  counter = index;
  lindex = 0;
  while (true) {
    // * For each byte in buffer      *
    ++num_ops;
    // * Count the operation                *
    opcode = ufpgraph::Decode(buf[counter], buf[counter + 1], jx, jy);
    counter += 2;
    if (opcode == 0) {
      break;
    }
  }
  counter = index;
  for (rt::Up f38(i, 0, num_ops - 1); f38.go; f38.next()) {
    // /* For each opcode in buffer    */
    opc = ufpgraph::Decode(buf[counter], buf[counter + 1], po[lindex].x, po[lindex].y);
    // * Decode the data field   *
    counter += 2;
    po[lindex].opcode = opc;
    // * Save the opcode            *
    ++lindex;
  }
  Stroke = po;
  unpack_r = num_ops;
  return unpack_r;
}

void GetTextPosition(i32& xpos, i32& ypos, const rt::PStr<255>& TextString) {
  if (ufpgraph::pv.CurrentTextInfo.font == ufpgraph::DefaultFont) {
    if (ufpgraph::pv.CurrentTextInfo.direction == ufpgraph::HorizDir) {
      switch (ufpgraph::pv.CurrentTextInfo.horiz) {
      case ufpgraph::CenterText: {
        xpos = ufpgraph::TextWidth(TextString) >> 1;
        break;
      }
      case ufpgraph::LeftText: {
        xpos = 0;
        break;
      }
      case ufpgraph::RightText: {
        xpos = ufpgraph::TextWidth(TextString);
        break;
      }
      }
      switch (ufpgraph::pv.CurrentTextInfo.vert) {
      case ufpgraph::CenterText: {
        ypos = -(i64)(ufpgraph::TextHeight(TextString) >> 1);
        break;
      }
      case ufpgraph::BottomText: {
        ypos = -ufpgraph::TextHeight(TextString);
        break;
      }
      case ufpgraph::TopText: {
        ypos = 0;
        break;
      }
      }
    } else {
      switch (ufpgraph::pv.CurrentTextInfo.horiz) {
      case ufpgraph::CenterText: {
        xpos = ufpgraph::TextHeight(TextString) >> 1;
        break;
      }
      case ufpgraph::LeftText: {
        xpos = ufpgraph::TextHeight(TextString);
        break;
      }
      case ufpgraph::RightText: {
        xpos = ufpgraph::TextHeight(TextString);
        break;
      }
      }
      switch (ufpgraph::pv.CurrentTextInfo.vert) {
      case ufpgraph::CenterText: {
        ypos = ufpgraph::TextWidth(TextString) >> 1;
        break;
      }
      case ufpgraph::BottomText: {
        ypos = 0;
        break;
      }
      case ufpgraph::TopText: {
        ypos = ufpgraph::TextWidth(TextString);
        break;
      }
      }
    }
  } else {
    if (ufpgraph::pv.CurrentTextInfo.direction == ufpgraph::HorizDir) {
      switch (ufpgraph::pv.CurrentTextInfo.horiz) {
      case ufpgraph::CenterText: {
        xpos = ufpgraph::TextWidth(TextString) >> 1;
        break;
      }
      case ufpgraph::LeftText: {
        xpos = 0;
        break;
      }
      case ufpgraph::RightText: {
        xpos = ufpgraph::TextWidth(TextString);
        break;
      }
      }
      switch (ufpgraph::pv.CurrentTextInfo.vert) {
      case ufpgraph::CenterText: {
        ypos = ufpgraph::TextHeight(TextString) >> 1;
        break;
      }
      case ufpgraph::BottomText: {
        ypos = 0;
        break;
      }
      case ufpgraph::TopText: {
        ypos = ufpgraph::TextHeight(TextString);
        break;
      }
      }
    } else {
      switch (ufpgraph::pv.CurrentTextInfo.horiz) {
      case ufpgraph::CenterText: {
        xpos = ufpgraph::TextHeight(TextString) >> 1;
        break;
      }
      case ufpgraph::LeftText: {
        xpos = 0;
        break;
      }
      case ufpgraph::RightText: {
        xpos = ufpgraph::TextHeight(TextString);
        break;
      }
      }
      switch (ufpgraph::pv.CurrentTextInfo.vert) {
      case ufpgraph::CenterText: {
        ypos = ufpgraph::TextWidth(TextString) >> 1;
        break;
      }
      case ufpgraph::BottomText: {
        ypos = 0;
        break;
      }
      case ufpgraph::TopText: {
        ypos = ufpgraph::TextWidth(TextString);
        break;
      }
      }
    }
  }
}

// ***************************************************************************
// Exported routines
// ***************************************************************************
i16 RegisterBGIfont(void* font) {
  Char* hp;
  u16 b;
  i32 i;
  ufpgraph::THeader Header;
  i32 counter;
  Char* FontData;
  ufpgraph::TFHeader FHeader;
  i16 RegisterBGIfont_r;
  RegisterBGIfont_r = ufpgraph::grInvalidFontNum;
  i = 0;
  // Check if the font header is valid first of all
  if (ufpgraph::testfont((Char*)font)) {
    hp = (Char*)font;
    // Move to EOF in prefix header
    while (hp[i] != 0x1A) {
      ++i;
    }
    rt::move(&hp[(i64)i + 1], &FHeader, (int)sizeof(ufpgraph::TFHeader));
    rt::move(&hp[ufpgraph::Prefix_Size], &Header, (int)sizeof(ufpgraph::THeader));
    // check if the font name is already allocated?
    i = 144;
    for (rt::Up f39(b, 1, ufpgraph::pv.installedfonts); f39.go; f39.next()) {
      if (rt::cmp(rt::sv(ufpgraph::pv.fonts[b].name), rt::sv(FHeader.font_name)) == 0) {
        rt::move(&FHeader, &ufpgraph::pv.fonts[b].pheader, (int)sizeof(ufpgraph::TFHeader));
        rt::move(&Header, &ufpgraph::pv.fonts[b].header, (int)sizeof(ufpgraph::THeader));
        rt::move(&hp[i], &ufpgraph::pv.fonts[b].offsets[ufpgraph::pv.fonts[b].header.First_char], ufpgraph::pv.fonts[b].header.Nr_chars * 2);
        i += ufpgraph::pv.fonts[b].header.Nr_chars * 2;
        rt::move(&hp[i], &ufpgraph::pv.fonts[b].widths[ufpgraph::pv.fonts[b].header.First_char], ufpgraph::pv.fonts[b].header.Nr_chars * 1);
        i += ufpgraph::pv.fonts[b].header.Nr_chars * 1;
        counter = (i64)(ufpgraph::pv.fonts[b].pheader.font_size + ufpgraph::Prefix_Size) - i;
        // allocate also space for null
        rt::getmem(FontData, (i64)counter + 1);
        rt::move(&hp[i], FontData, counter);
        // Null terminate the string
        FontData[(i64)counter + 1] = 0x00;
        if (ufpgraph::pv.fonts[b].header.Signature != '+') {
          ufpgraph::pv._GraphResult = ufpgraph::grInvalidFont;
          rt::freemem((void*)FontData);
          return RegisterBGIfont_r;
        }
        ufpgraph::pv.fonts[b].instr = FontData;
        ufpgraph::pv.fonts[b].instrlength = (i64)counter + 1;
        RegisterBGIfont_r = b;
      }
    }
  } else {
    RegisterBGIfont_r = ufpgraph::grInvalidFont;
  }
  return RegisterBGIfont_r;
}

void GetTextSettings(ufpgraph::TextSettingsType& TextInfo) {
  TextInfo = ufpgraph::pv.CurrentTextInfo;
}

u16 TextHeight(const rt::PStr<255>& TextString) {
  u16 TextHeight_r;
  if (ufpgraph::pv.CurrentTextInfo.font == ufpgraph::DefaultFont) {
    TextHeight_r = 8 * ufpgraph::pv.CurrentTextInfo.charsize;
  } else {
    TextHeight_r = rt::trunc_((double)((float)(ufpgraph::pv.fonts[ufpgraph::pv.CurrentTextInfo.font].header.org_to_cap - ufpgraph::pv.fonts[ufpgraph::pv.CurrentTextInfo.font].header.org_to_dec) * ufpgraph::pv.CurrentYRatio));
  }
  return TextHeight_r;
}

u16 TextWidth(const rt::PStr<255>& TextString) {
  i16 i;
  i16 x;
  u8 c_;
  rt::PStr<255> s;
  u16 TextWidth_r;
  x = 0;
  // if this is the default font ...
  if (ufpgraph::pv.CurrentTextInfo.font == ufpgraph::DefaultFont) {
    TextWidth_r = TextString.len * 8 * ufpgraph::pv.CurrentTextInfo.charsize;
  } else {
    rt::sassign(s, rt::sv(ufpgraph::ConvertString(TextString)));
    for (rt::Up f40(i, 1, s.len); f40.go; f40.next()) {
      c_ = (u8)s[i];
      // dec(c,fonts[Currenttextinfo.font].header.first_char);
      if (c_ - ufpgraph::pv.fonts[ufpgraph::pv.CurrentTextInfo.font].header.First_char >= ufpgraph::pv.fonts[ufpgraph::pv.CurrentTextInfo.font].header.Nr_chars) {
        continue;
      }
      x = x + (u8)ufpgraph::pv.fonts[ufpgraph::pv.CurrentTextInfo.font].widths[c_];
    }
    TextWidth_r = rt::round_((double)((float)x * ufpgraph::pv.CurrentXRatio));
  }
  return TextWidth_r;
}

void OutTextXYDefault(i16 x, i16 y, const rt::PStr<255>& TextString) {
  rt::PStr<255> ConvString;
  i32 i;
  i32 j;
  i32 k;
  i32 c_;
  i32 xpos;
  i32 ypos;
  i32 counter;
  i16 cnt1;
  i16 cnt2;
  i16 cnt3;
  i16 cnt4;
  u16 charsize;
  u16 WriteMode;
  float curX2;
  float curY2;
  float xpos2;
  float ypos2;
  float x2;
  float y2;
  ufpgraph::LineSettingsType oldvalues;
  ufpgraph::TBitMapChar fontbitmap;
  u8 fontbitmapbyte;
  Char chr;
  i32 curx2i;
  i32 cury2i;
  i32 xpos2i;
  i32 ypos2i;
  // save current write mode
  WriteMode = ufpgraph::pv.CurrentWriteMode;
  ufpgraph::pv.CurrentWriteMode = ufpgraph::NormalPut;
  ufpgraph::GetTextPosition(xpos, ypos, TextString);
  x = (i64)x - xpos;
  y = (i64)y + ypos;
  xpos = x;
  ypos = y;
  rt::sassign(ConvString, rt::sv(ufpgraph::ConvertString(TextString)));
  charsize = ufpgraph::pv.CurrentTextInfo.charsize;
  if (ufpgraph::pv.CurrentTextInfo.font == ufpgraph::DefaultFont) {
    c_ = ConvString.len;
    if (ufpgraph::pv.CurrentTextInfo.direction == ufpgraph::HorizDir) {
      // Horizontal direction
      for (rt::Up f41(i, 0, (i64)c_ - 1); f41.go; f41.next()) {
        xpos = x + (i64)i * 8 * charsize;
        // we copy the character bitmap before accessing it
        // this improves speed on non optimizing compilers
        // since it is one less address calculation.
        fontbitmap = rt::as<ufpgraph::TBitMapChar>(ufpgraph::pc.DefaultFontData[ConvString[(i64)i + 1]]);
        // no scaling
        if (charsize == 1) {
          for (rt::Up f42(j, 0, 7); f42.go; f42.next()) {
            fontbitmapbyte = fontbitmap[j];
            for (rt::Up f43(k, 0, 7); f43.go; f43.next()) {
              if ((fontbitmapbyte & 128) != 0) {
                ufpgraph::v.PutPixel((i64)xpos + k, (i64)j + y, ufpgraph::pv.CurrentColor);
              } else if (ufpgraph::c.DrawTextBackground) {
                ufpgraph::v.PutPixel((i64)xpos + k, (i64)j + y, ufpgraph::pv.CurrentBkColor);
              }
              fontbitmapbyte = (u8)(fontbitmapbyte << 1);
            }
          }
        } else {
          // perform scaling of bitmap font
          j = 0;
          cnt3 = 0;
          while (j <= 7) {
            // X-axis scaling
            for (rt::Up f44(cnt4, 0, charsize - 1); f44.go; f44.next()) {
              k = 0;
              cnt2 = 0;
              fontbitmapbyte = fontbitmap[j];
              while (k <= 7) {
                for (rt::Up f45(cnt1, 0, charsize - 1); f45.go; f45.next()) {
                  if ((fontbitmapbyte & 128) != 0) {
                    ufpgraph::v.PutPixel((i64)xpos + cnt1 + cnt2, y + cnt3 + cnt4, ufpgraph::pv.CurrentColor);
                  } else if (ufpgraph::c.DrawTextBackground) {
                    ufpgraph::v.PutPixel((i64)xpos + cnt1 + cnt2, y + cnt3 + cnt4, ufpgraph::pv.CurrentBkColor);
                  }
                }
                ++k;
                cnt2 += charsize;
                fontbitmapbyte = (u8)(fontbitmapbyte << 1);
              }
            }
            ++j;
            cnt3 += charsize;
          }
        }
      }
    } else {
      // Vertical direction
      for (rt::Up f46(i, 0, (i64)c_ - 1); f46.go; f46.next()) {
        chr = ConvString[(i64)i + 1];
        fontbitmap = rt::as<ufpgraph::TBitMapChar>(ufpgraph::pc.DefaultFontData[chr]);
        ypos = y - (i64)rt::shls(i, 3) * charsize;
        // no scaling
        if (charsize == 1) {
          for (rt::Up f47(j, 0, 7); f47.go; f47.next()) {
            fontbitmapbyte = fontbitmap[j];
            for (rt::Up f48(k, 0, 7); f48.go; f48.next()) {
              if ((fontbitmapbyte & 128) != 0) {
                ufpgraph::v.PutPixel((i64)xpos + j, (i64)ypos - k, ufpgraph::pv.CurrentColor);
              } else if (ufpgraph::c.DrawTextBackground) {
                ufpgraph::v.PutPixel((i64)xpos + j, (i64)ypos - k, ufpgraph::pv.CurrentBkColor);
              }
              fontbitmapbyte = (u8)(fontbitmapbyte << 1);
            }
          }
        } else {
          // perform scaling of bitmap font
          j = 0;
          cnt3 = 0;
          while (j <= 7) {
            // X-axis scaling
            for (rt::Up f49(cnt4, 0, charsize - 1); f49.go; f49.next()) {
              k = 0;
              cnt2 = 0;
              fontbitmapbyte = fontbitmap[j];
              while (k <= 7) {
                for (rt::Up f50(cnt1, 0, charsize - 1); f50.go; f50.next()) {
                  if ((fontbitmapbyte & 128) != 0) {
                    ufpgraph::v.PutPixel((i64)xpos + cnt3 - cnt4, (i64)ypos + cnt1 - cnt2, ufpgraph::pv.CurrentColor);
                  } else if (ufpgraph::c.DrawTextBackground) {
                    ufpgraph::v.PutPixel((i64)xpos + cnt3 - cnt4, (i64)ypos + cnt1 - cnt2, ufpgraph::pv.CurrentBkColor);
                  }
                }
                ++k;
                cnt2 += charsize;
                fontbitmapbyte = (u8)(fontbitmapbyte << 1);
              }
            }
            ++j;
            cnt3 += charsize;
          }
        }
      }
    }
  } else {
    // This is a stroked font which is already loaded into memory
    ufpgraph::GetLineSettings(oldvalues);
    // reset line style to defaults
    ufpgraph::SetLineStyle(ufpgraph::SolidLn, oldvalues.pattern, ufpgraph::NormWidth);
    if (ufpgraph::pv.CurrentTextInfo.direction == ufpgraph::VertDir) {
      xpos = (i64)xpos + ufpgraph::TextHeight(ConvString);
    }
    curX2 = (float)xpos;
    xpos2 = curX2;
    x2 = xpos2;
    curY2 = (float)ypos;
    ypos2 = curY2;
    y2 = ypos2;
    // x:=xpos; y:=ypos;
    for (rt::Up f51(i, 1, ConvString.len); f51.go; f51.next()) {
      c_ = (u8)ConvString[i];
      // Stroke_Count[c] :=
      ufpgraph::unpack(ufpgraph::pv.fonts[ufpgraph::pv.CurrentTextInfo.font].instr, ufpgraph::pv.fonts[ufpgraph::pv.CurrentTextInfo.font].offsets[c_], ufpgraph::pv.Strokes);
      counter = 0;
      while (true) {
        if (ufpgraph::pv.CurrentTextInfo.direction == ufpgraph::VertDir) {
          xpos2 = x2 - (float)ufpgraph::pv.Strokes[counter].y * ufpgraph::pv.CurrentYRatio;
          ypos2 = y2 - (float)ufpgraph::pv.Strokes[counter].x * ufpgraph::pv.CurrentXRatio;
        } else {
          xpos2 = x2 + (float)ufpgraph::pv.Strokes[counter].x * ufpgraph::pv.CurrentXRatio;
          ypos2 = y2 - (float)ufpgraph::pv.Strokes[counter].y * ufpgraph::pv.CurrentYRatio;
        }
        switch ((ufpgraph::opcodes)ufpgraph::pv.Strokes[counter].opcode) {
        case ufpgraph::_END_OF_CHAR: {
          goto brk1;
          break;
        }
        case ufpgraph::_DO_SCAN: {
          break;
        }
        case ufpgraph::_MOVE: {
          curX2 = xpos2;
          curY2 = ypos2;
          break;
        }
        case ufpgraph::_DRAW: {
          curx2i = rt::trunc_((double)curX2);
          cury2i = rt::trunc_((double)curY2);
          xpos2i = rt::trunc_((double)xpos2);
          ypos2i = rt::trunc_((double)ypos2);
          // this optimization doesn't matter that much
          // if (curx2i=xpos2i) then
          // begin
          // if (cury2i=ypos2i) then
          // putpixel(curx2i,cury2i,currentcolor)
          // else if (cury2i+1=ypos2i) or
          // (cury2i=ypos2i+1) then
          // begin
          // putpixel(curx2i,cury2i,currentcolor);
          // putpixel(curx2i,ypos2i,currentcolor);
          // end
          // else
          // Line(curx2i,cury2i,xpos2i,ypos2i);
          // end
          // else if (cury2i=ypos2i) then
          // begin
          // if (curx2i+1=xpos2i) or
          // (curx2i=xpos2i+1) then
          // begin
          // putpixel(curx2i,cury2i,currentcolor);
          // putpixel(xpos2i,cury2i,currentcolor);
          // end
          // else
          // Line(curx2i,cury2i,xpos2i,ypos2i);
          // end
          // else
          ufpgraph::v.Line(curx2i, cury2i, xpos2i, ypos2i);
          curX2 = xpos2;
          curY2 = ypos2;
          break;
        }
        default: {
          {
          }
          break;
        }
        }
        ++counter;
      }
      brk1:;
      // end while
      if (ufpgraph::pv.CurrentTextInfo.direction == ufpgraph::VertDir) {
        y2 = y2 - (float)(u8)ufpgraph::pv.fonts[ufpgraph::pv.CurrentTextInfo.font].widths[c_] * ufpgraph::pv.CurrentXRatio;
      } else {
        x2 = x2 + (float)(u8)ufpgraph::pv.fonts[ufpgraph::pv.CurrentTextInfo.font].widths[c_] * ufpgraph::pv.CurrentXRatio;
      }
    }
    ufpgraph::SetLineStyle(oldvalues.linestyle, oldvalues.pattern, oldvalues.thickness);
  }
  // restore write mode
  ufpgraph::pv.CurrentWriteMode = WriteMode;
}

void OutText(const rt::PStr<255>& TextString) {
  i16 x;
  i16 y;
  // Save CP
  x = ufpgraph::pv.CurrentX;
  y = ufpgraph::pv.CurrentY;
  ufpgraph::v.OutTextXY(ufpgraph::pv.CurrentX, ufpgraph::pv.CurrentY, TextString);
  // If the direction is Horizontal and the justification left
  // then and only then do we update the CP
  if (ufpgraph::pv.CurrentTextInfo.direction == ufpgraph::HorizDir && ufpgraph::pv.CurrentTextInfo.horiz == ufpgraph::LeftText) {
    x += ufpgraph::TextWidth(TextString);
  }
  // Update the CP
  ufpgraph::pv.CurrentX = x;
  ufpgraph::pv.CurrentY = y;
}

void SetTextJustify(u16 horiz, u16 vert) {
  if (((horiz < 0 || horiz > 2) || vert < 0) || vert > 2) {
    ufpgraph::pv._GraphResult = ufpgraph::grError;
    return;
  }
  ufpgraph::pv.CurrentTextInfo.horiz = horiz;
  ufpgraph::pv.CurrentTextInfo.vert = vert;
}

void SetTextStyle(u16 font, u16 direction, u16 charsize) {
  rt::File f;
  rt::Arr<Char,0,127> Prefix;
  i32 Length;
  i32 Current;
  Char* FontData;
  Char* hp;
  i32 i;
  if (font > ufpgraph::pv.installedfonts) {
    ufpgraph::pv._GraphResult = ufpgraph::grInvalidFontNum;
    return;
  }
  ufpgraph::pv.CurrentTextInfo.font = font;
  if (direction != ufpgraph::HorizDir && direction != ufpgraph::VertDir) {
    direction = ufpgraph::HorizDir;
  }
  ufpgraph::pv.CurrentTextInfo.direction = direction;
  // According to the Turbo Pascal programmer's reference
  // maximum charsize for bitmapped font is 10
  if (ufpgraph::pv.CurrentTextInfo.font == ufpgraph::DefaultFont && charsize > 10) {
    ufpgraph::pv.CurrentTextInfo.charsize = 10;
  } else if (charsize < 1) {
    ufpgraph::pv.CurrentTextInfo.charsize = 1;
  } else {
    ufpgraph::pv.CurrentTextInfo.charsize = charsize;
  }
  // This is only valid for stroked fonts
  if (charsize != ufpgraph::UserCharSize) {
    switch (charsize) {
    case 1: {
      ufpgraph::pv.CurrentXRatio = 0.55f;
      ufpgraph::pv.CurrentYRatio = 0.55f;
      break;
    }
    case 2: {
      ufpgraph::pv.CurrentXRatio = 0.65f;
      ufpgraph::pv.CurrentYRatio = 0.65f;
      break;
    }
    case 3: {
      ufpgraph::pv.CurrentXRatio = 0.75f;
      ufpgraph::pv.CurrentYRatio = 0.75f;
      break;
    }
    case 4: {
      ufpgraph::pv.CurrentXRatio = 1.0f;
      ufpgraph::pv.CurrentYRatio = 1.0f;
      break;
    }
    case 5: {
      ufpgraph::pv.CurrentXRatio = 1.3f;
      ufpgraph::pv.CurrentYRatio = 1.3f;
      break;
    }
    case 6: {
      ufpgraph::pv.CurrentXRatio = 1.65f;
      ufpgraph::pv.CurrentYRatio = 1.65f;
      break;
    }
    case 7: {
      ufpgraph::pv.CurrentXRatio = 2.0f;
      ufpgraph::pv.CurrentYRatio = 2.0f;
      break;
    }
    case 8: {
      ufpgraph::pv.CurrentXRatio = 2.5f;
      ufpgraph::pv.CurrentYRatio = 2.5f;
      break;
    }
    case 9: {
      ufpgraph::pv.CurrentXRatio = 3.0f;
      ufpgraph::pv.CurrentYRatio = 3.0f;
      break;
    }
    case 10: {
      ufpgraph::pv.CurrentXRatio = 4.0f;
      ufpgraph::pv.CurrentYRatio = 4.0f;
      break;
    }
    }
  }
  // if this is a stroked font then load it if not already loaded
  // into memory...
  if (font > ufpgraph::DefaultFont && !(ufpgraph::pv.fonts[font].instr != nullptr)) {
    rt::assign(f, rt::cat(rt::sv(ufpgraph::pc.BGIPath), rt::sv(ufpgraph::pv.fonts[font].name), rt::lit(".CHR")));
    rt::iochk();
    rt::reset(f, 1);
    if (rt::ioresult() != 0) {
      ufpgraph::pv._GraphResult = ufpgraph::grFontNotFound;
      ufpgraph::pv.CurrentTextInfo.font = ufpgraph::DefaultFont;
      return;
    }
    // * Read in the file prefix        *
    rt::blockread(f, &Prefix, ufpgraph::Prefix_Size);
    hp = (Char*)&Prefix;
    i = 0;
    while (hp[i] != 0x1A) {
      ++i;
    }
    rt::move(&hp[(i64)i + 1], &ufpgraph::pv.fonts[font].pheader, (int)sizeof(ufpgraph::TFHeader));
    // Read in the Header file
    rt::blockread(f, &ufpgraph::pv.fonts[font].header, (int)sizeof(ufpgraph::THeader));
    rt::blockread(f, &ufpgraph::pv.fonts[font].offsets[ufpgraph::pv.fonts[font].header.First_char], ufpgraph::pv.fonts[font].header.Nr_chars * 2);
    // *        Load the character width table into memory.                     *
    rt::blockread(f, &ufpgraph::pv.fonts[font].widths[ufpgraph::pv.fonts[font].header.First_char], ufpgraph::pv.fonts[font].header.Nr_chars * 1);
    // *        Determine the length of the stroke database.                    *
    Current = rt::filepos(f);
    // * Current file location        *
    rt::seek(f, rt::filesize(f));
    // * Go to the end of the file    *
    Length = rt::filepos(f);
    // * Get the file length          *
    rt::seek(f, Current);
    // * Restore old file location    *
    // *        Load the stroke database.                                       *
    // also allocate space for Null character
    rt::getmem(FontData, (i64)Length + 1);
    // * Create space for font data        *
    rt::blockread(f, FontData, (i64)Length - Current);
    // * Load the stroke data   *
    FontData[(i64)Length - Current + 1] = 0x00;
    if (ufpgraph::pv.fonts[font].header.Signature != '+') {
      ufpgraph::pv._GraphResult = ufpgraph::grInvalidFont;
      ufpgraph::pv.CurrentTextInfo.font = ufpgraph::DefaultFont;
      rt::freemem((void*)FontData);
      return;
    }
    ufpgraph::pv.fonts[font].instr = FontData;
    ufpgraph::pv.fonts[font].instrlength = (i64)Length + 1;
    if (!ufpgraph::testfont((Char*)&Prefix)) {
      ufpgraph::pv._GraphResult = ufpgraph::grInvalidFont;
      ufpgraph::pv.CurrentTextInfo.font = ufpgraph::DefaultFont;
      rt::freemem((void*)FontData);
    }
    rt::close(f);
  }
}

void SetUserCharSize(u16 Multx, u16 Divx, u16 Multy, u16 Divy) {
  ufpgraph::pv.CurrentXRatio = (float)rt::fdiv((double)Multx, (double)Divx);
  ufpgraph::pv.CurrentYRatio = (float)rt::fdiv((double)Multy, (double)Divy);
}

void internDetectGraph(i16& GraphDriver, i16& GraphMode, Bool calledFromInitGraph) {
  i16 LoMode;
  i16 HiMode;
  i16 CpyMode;
  i16 CpyDriver;
  HiMode = -1;
  LoMode = -1;
  if ((!calledFromInitGraph || GraphDriver < ufpgraph::lowNewDriver) || GraphDriver > ufpgraph::highNewDriver) {
    // Search lowest supported bitDepth
    GraphDriver = ufpgraph::D1bit;
    while (GraphDriver <= ufpgraph::highNewDriver && HiMode == -1) {
      ufpgraph::GetModeRange(GraphDriver, LoMode, HiMode);
      ++GraphDriver;
    }
    --GraphDriver;
    if (HiMode == -1) {
      ufpgraph::pv._GraphResult = ufpgraph::grNotDetected;
      return;
    }
    CpyMode = 0;
    do {
      ufpgraph::GetModeRange(GraphDriver, LoMode, HiMode);
      // save the highest mode possible...
      if (HiMode != -1) {
        CpyMode = HiMode;
        CpyDriver = GraphDriver;
      }
      // go to next driver if it exists...
      ++GraphDriver;
    } while (!(GraphDriver > ufpgraph::highNewDriver));
  } else {
    CpyMode = 0;
    ufpgraph::GetModeRange(GraphDriver, LoMode, HiMode);
    if (HiMode != -1) {
      CpyDriver = GraphDriver;
      CpyMode = HiMode;
    }
  }
  if (CpyMode == 0) {
    ufpgraph::pv._GraphResult = ufpgraph::grNotDetected;
    return;
  }
  ufpgraph::pv._GraphResult = ufpgraph::grOk;
  GraphDriver = CpyDriver;
  GraphMode = CpyMode;
}

void DetectGraph(i16& GraphDriver, i16& GraphMode) {
  ufpgraph::internDetectGraph(GraphDriver, GraphMode, false);
}

void InitGraph(i16& GraphDriver, i16& GraphMode, const rt::PStr<255>& PathToDriver) {
  constexpr rt::SV dirchar = rt::lit("\\");
  ufpgraph::InitVars();
  // path to the fonts (where they will be searched)...
  rt::sassign(ufpgraph::pc.BGIPath, rt::sv(PathToDriver));
  if (ufpgraph::pc.BGIPath.len > 0 && ufpgraph::pc.BGIPath[ufpgraph::pc.BGIPath.len] != '\\') {
    rt::sassign(ufpgraph::pc.BGIPath, rt::cat(rt::sv(ufpgraph::pc.BGIPath), dirchar));
  }
  if (!(ufpgraph::v.SaveVideoState != nullptr)) {
    rt::runerror(216);
  }
  rt::sassign(ufpgraph::pv.DriverName, ufpgraph::InternalDriverName);
  // DOS Graphics driver
  if (GraphDriver == ufpgraph::Detect || GraphMode == ufpgraph::detectMode) {
    ufpgraph::internDetectGraph(GraphDriver, GraphMode, true);
    if (ufpgraph::pv._GraphResult == ufpgraph::grNotDetected) {
      return;
    }
    // _GraphResult is now already set to grOK by DetectGraph
    ufpgraph::pv.IntCurrentDriver = GraphDriver;
    if (GraphDriver >= ufpgraph::lowNewDriver && GraphDriver <= ufpgraph::highNewDriver) {
      ufpgraph::pv.IntCurrentNewDriver = GraphDriver;
    } else {
      ufpgraph::pv.IntCurrentNewDriver = -1;
    }
    // Actually set the graph mode...
    if (ufpgraph::pc.firstCallOfInitGraph) {
      ufpgraph::v.SaveVideoState();
      ufpgraph::pc.firstCallOfInitGraph = false;
    }
    ufpgraph::SetGraphMode(GraphMode);
  } else {
    // Search if that graphics modec actually exists...
    if (ufpgraph::searchmode(GraphDriver, GraphMode) == nullptr) {
      ufpgraph::pv._GraphResult = ufpgraph::grInvalidMode;
      return;
    } else {
      ufpgraph::pv._GraphResult = ufpgraph::grOk;
      ufpgraph::pv.IntCurrentDriver = GraphDriver;
      if (GraphDriver >= ufpgraph::lowNewDriver && GraphDriver <= ufpgraph::highNewDriver) {
        ufpgraph::pv.IntCurrentNewDriver = GraphDriver;
      } else {
        ufpgraph::pv.IntCurrentNewDriver = -1;
      }
      if (ufpgraph::pc.firstCallOfInitGraph) {
        ufpgraph::v.SaveVideoState();
        ufpgraph::pc.firstCallOfInitGraph = false;
      }
      ufpgraph::SetGraphMode(GraphMode);
    }
  }
}

void SetDirectVideo(Bool DirectAccess) {
  ufpgraph::pv.DirectVideo = DirectAccess;
}

Bool GetDirectVideo() {
  Bool GetDirectVideo_r;
  GetDirectVideo_r = ufpgraph::pv.DirectVideo;
  return GetDirectVideo_r;
}

void GraphExitProc() {
  ufpgraph::TModeInfo* list;
  ufpgraph::TModeInfo* tmp;
  ufpgraph::TNewModeList* newList;
  ufpgraph::TNewModeList* newTmp;
  i16 c_;
  // restore old exitproc!
  rt::exitproc = ufpgraph::pv.ExitSave;
  if (ufpgraph::pv.IsGraphMode && (rt::exitcode != 0 || rt::erroraddr != nullptr)) {
    ufpgraph::Closegraph();
  }
  // release memory allocated for fonts
  for (rt::Up f52(c_, 1, ufpgraph::pv.installedfonts); f52.go; f52.next()) {
    {
      auto& w1 = ufpgraph::pv.fonts[c_];
      if (w1.instr != nullptr) {
        rt::freemem((void*)w1.instr);
      }
    }
  }
  // release memory allocated for modelist
  list = ufpgraph::pv.ModeList;
  while (list != nullptr) {
    tmp = list;
    list = list->next;
    rt::freemem((void*)tmp);
  }
  for (rt::Up f53(c_, ufpgraph::lowNewDriver, ufpgraph::highNewDriver); f53.go; f53.next()) {
    newList = ufpgraph::pv.newModeList.modeInfo[c_];
    while (newList != nullptr) {
      newTmp = newList;
      newList = newList->next;
      rt::freemem((void*)newTmp);
    }
  }
}

void InitializeGraph() {
  ufpgraph::pv.IsGraphMode = false;
  ufpgraph::pv.ModeList = nullptr;
  rt::fill(&ufpgraph::pv.newModeList.modeInfo, 88, 0x00);
  // lo and hi modenumber are -1 currently (no modes supported)
  rt::fill(&ufpgraph::pv.newModeList.loHiModeNr, 44, 0xFF);
  ufpgraph::v.SaveVideoState = nullptr;
  ufpgraph::v.RestoreVideoState = nullptr;
  // This must be called at startup... because GetGraphMode may
  // be called even when not in graph mode.
  ufpgraph::queryadapterinfo();
  // Install standard fonts
  // This is done BEFORE startup...
  ufpgraph::pv.installedfonts = 0;
  ufpgraph::InstallUserFont(rt::PStr<255>(rt::lit("TRIP")));
  ufpgraph::InstallUserFont(rt::PStr<255>(rt::lit("LITT")));
  ufpgraph::InstallUserFont(rt::PStr<255>(rt::lit("SANS")));
  ufpgraph::InstallUserFont(rt::PStr<255>(rt::lit("GOTH")));
  ufpgraph::InstallUserFont(rt::PStr<255>(rt::lit("SCRI")));
  ufpgraph::InstallUserFont(rt::PStr<255>(rt::lit("SIMP")));
  ufpgraph::InstallUserFont(rt::PStr<255>(rt::lit("TSCR")));
  ufpgraph::InstallUserFont(rt::PStr<255>(rt::lit("LCOM")));
  ufpgraph::InstallUserFont(rt::PStr<255>(rt::lit("EURO")));
  ufpgraph::InstallUserFont(rt::PStr<255>(rt::lit("BOLD")));
  // This installs an exit procedure which cleans up the mode list...
  ufpgraph::pv.ExitSave = rt::exitproc;
  rt::exitproc = (void*)&ufpgraph::GraphExitProc;
}

u32 VGA6to8(u32 x) {
  u32 VGA6to8_r;
  VGA6to8_r = rt::shlu(x, 2);
  return VGA6to8_r;
}

void* ptc_surface_lock() {
  void* ptc_surface_lock_r;
  ptc_surface_lock_r = &ufpgraph::v.Screen;
  return ptc_surface_lock_r;
}

void ptc_surface_unlock() {
}

void ptc_update() {
}

void* ptc_palette_lock() {
  void* ptc_palette_lock_r;
  ptc_palette_lock_r = &ufpgraph::v.PalRGB;
  return ptc_palette_lock_r;
}

void ptc_palette_unlock() {
}

Bool ClipCoords(i16& X, i16& Y) {
  Bool ClipCoords_r;
  X = X + ufpgraph::pv.StartXViewPort;
  Y = Y + ufpgraph::pv.StartYViewPort;
  ClipCoords_r = !ufpgraph::pv.ClipPixels;
  if (ufpgraph::pv.ClipPixels) {
    ClipCoords_r = X < ufpgraph::pv.StartXViewPort || X > ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth;
    ClipCoords_r = ClipCoords_r || (Y < ufpgraph::pv.StartYViewPort || Y > ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight);
    ClipCoords_r = !ClipCoords_r;
  }
  return ClipCoords_r;
}

void ptc_InitPalette16(Bool UseCGAEmuPalette) {
  u32* PaletteData;
  i16 I;
  u32 r;
  u32 g;
  u32 b;
  if (UseCGAEmuPalette) {
    ufpgraph::pv.VGAPalette = ufpgraph::pc.DefaultVGA16Palette_CGAEmu;
    ufpgraph::pv.EGAPalette = ufpgraph::pc.DefaultEGAPalette_200;
  } else {
    ufpgraph::pv.VGAPalette = ufpgraph::pc.DefaultVGA16Palette;
    ufpgraph::pv.EGAPalette = ufpgraph::pc.DefaultEGAPalette;
  }
  ufpgraph::pv.EGAPaletteEnabled = true;
  PaletteData = (u32*)ufpgraph::ptc_palette_lock();
  rt::fill(PaletteData, 1024, (int)0);
  for (rt::Up f54(I, 0, 15); f54.go; f54.next()) {
    r = ufpgraph::VGA6to8(ufpgraph::pv.VGAPalette[ufpgraph::pv.EGAPalette[I]][0]);
    g = ufpgraph::VGA6to8(ufpgraph::pv.VGAPalette[ufpgraph::pv.EGAPalette[I]][1]);
    b = ufpgraph::VGA6to8(ufpgraph::pv.VGAPalette[ufpgraph::pv.EGAPalette[I]][2]);
    PaletteData[I] = (i64)rt::shlu(r, 16) | (i64)rt::shlu(g, 8) | (i64)b;
  }
  ufpgraph::ptc_palette_unlock();
}

void ptc_SetEGAPalette(i16 ColorNum, i16 Color) {
  u32* PaletteData;
  u32 r;
  u32 g;
  u32 b;
  if (ufpgraph::pv.EGAPalette[ColorNum] != Color) {
    if ((ufpgraph::pv.VGAPalette[ufpgraph::pv.EGAPalette[ColorNum]][0] != ufpgraph::pv.VGAPalette[Color][0] || ufpgraph::pv.VGAPalette[ufpgraph::pv.EGAPalette[ColorNum]][1] != ufpgraph::pv.VGAPalette[Color][1]) || ufpgraph::pv.VGAPalette[ufpgraph::pv.EGAPalette[ColorNum]][2] != ufpgraph::pv.VGAPalette[Color][2]) {
      ufpgraph::pv.EGAPalette[ColorNum] = Color;
      r = ufpgraph::VGA6to8(ufpgraph::pv.VGAPalette[Color][0]);
      g = ufpgraph::VGA6to8(ufpgraph::pv.VGAPalette[Color][1]);
      b = ufpgraph::VGA6to8(ufpgraph::pv.VGAPalette[Color][2]);
      PaletteData = (u32*)ufpgraph::ptc_palette_lock();
      PaletteData[ColorNum] = (i64)rt::shlu(r, 16) | (i64)rt::shlu(g, 8) | (i64)b;
      ufpgraph::ptc_palette_unlock();
    } else {
      ufpgraph::pv.EGAPalette[ColorNum] = Color;
    }
  }
}

void ptc_SetVGAPalette(i16 ColorNum, i16 ARed, i16 AGreen, i16 ABlue) {
  u32* PaletteData;
  i16 I;
  if ((ufpgraph::pv.VGAPalette[ColorNum][0] != ARed || ufpgraph::pv.VGAPalette[ColorNum][1] != AGreen) || ufpgraph::pv.VGAPalette[ColorNum][2] != ABlue) {
    ufpgraph::pv.VGAPalette[ColorNum][0] = ARed;
    ufpgraph::pv.VGAPalette[ColorNum][1] = AGreen;
    ufpgraph::pv.VGAPalette[ColorNum][2] = ABlue;
    if (ufpgraph::pv.EGAPaletteEnabled) {
      for (rt::Up f55(I, 0, 15); f55.go; f55.next()) {
        if (ufpgraph::pv.EGAPalette[I] == ColorNum) {
          PaletteData = (u32*)ufpgraph::ptc_palette_lock();
          PaletteData[I] = (i64)rt::shlu(ufpgraph::VGA6to8(ARed), 16) | (i64)rt::shlu(ufpgraph::VGA6to8(AGreen), 8) | (i64)ufpgraph::VGA6to8(ABlue);
          ufpgraph::ptc_palette_unlock();
        }
      }
    } else {
      PaletteData = (u32*)ufpgraph::ptc_palette_lock();
      PaletteData[ColorNum] = (i64)rt::shlu(ufpgraph::VGA6to8(ARed), 16) | (i64)rt::shlu(ufpgraph::VGA6to8(AGreen), 8) | (i64)ufpgraph::VGA6to8(ABlue);
      ufpgraph::ptc_palette_unlock();
    }
  }
}

void ptc_DirectPixelProc_8bpp(i16 X, i16 Y) {
  u8* pixels;
  // Writeln('ptc_DirectPixelProc_8bpp(', X, ', ', Y, ')');
  pixels = (u8*)ufpgraph::ptc_surface_lock();
  switch (ufpgraph::pv.CurrentWriteMode) {
  case ufpgraph::XORPut: {
    pixels[X + Y * ufpgraph::pv.PTCWidth] = pixels[X + Y * ufpgraph::pv.PTCWidth] ^ ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask;
    break;
  }
  case ufpgraph::OrPut: {
    pixels[X + Y * ufpgraph::pv.PTCWidth] = pixels[X + Y * ufpgraph::pv.PTCWidth] | ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask;
    break;
  }
  case ufpgraph::AndPut: {
    pixels[X + Y * ufpgraph::pv.PTCWidth] = pixels[X + Y * ufpgraph::pv.PTCWidth] & (ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask);
    break;
  }
  case ufpgraph::NotPut: {
    pixels[X + Y * ufpgraph::pv.PTCWidth] = ufpgraph::pv.CurrentColor ^ ufpgraph::pv.ColorMask;
    break;
  }
  default: {
    pixels[X + Y * ufpgraph::pv.PTCWidth] = ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask;
    break;
  }
  }
  ufpgraph::ptc_surface_unlock();
  ufpgraph::ptc_update();
}

void ptc_PutPixelProc_8bpp(i16 X, i16 Y, u16 Color) {
  u8* pixels;
  // Writeln('ptc_PutPixelProc_8bpp(', X, ', ', Y, ', ', Color, ')');
  if (ufpgraph::ClipCoords(X, Y)) {
    pixels = (u8*)ufpgraph::ptc_surface_lock();
    // Plot the pixel on the surface.
    pixels[X + Y * ufpgraph::pv.PTCWidth] = Color & ufpgraph::pv.ColorMask;
    ufpgraph::ptc_surface_unlock();
    ufpgraph::ptc_update();
  }
}

u16 ptc_GetPixelProc_8bpp(i16 X, i16 Y) {
  u8* pixels;
  u16 ptc_GetPixelProc_8bpp_r;
  if (ufpgraph::ClipCoords(X, Y)) {
    pixels = (u8*)ufpgraph::ptc_surface_lock();
    // Get the pixel from the surface.
    ptc_GetPixelProc_8bpp_r = pixels[X + Y * ufpgraph::pv.PTCWidth] & ufpgraph::pv.ColorMask;
    ufpgraph::ptc_surface_unlock();
    ufpgraph::ptc_update();
  }
  return ptc_GetPixelProc_8bpp_r;
}

void ptc_HLineProc_8bpp(i16 x, i16 x2, i16 y) {
  u8* pixels;
  u16 i;
  i16 xtmp;
  // Writeln('ptc_HLineProc_8bpp(', x, ', ', x2, ', ', y, ')');
  // must we swap the values?
  if (x >= x2) {
    xtmp = x2;
    x2 = x;
    x = xtmp;
  }
  x += ufpgraph::pv.StartXViewPort;
  x2 += ufpgraph::pv.StartXViewPort;
  y += ufpgraph::pv.StartYViewPort;
  if (ufpgraph::pv.ClipPixels) {
    if (ufpgraph::LineClipped(x, y, x2, y, ufpgraph::pv.StartXViewPort, ufpgraph::pv.StartYViewPort, ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth, ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight)) {
      return;
    }
  }
  pixels = (u8*)ufpgraph::ptc_surface_lock();
  switch (ufpgraph::pv.CurrentWriteMode) {
  case ufpgraph::XORPut: {
    for (rt::Up f56(i, x, x2); f56.go; f56.next()) {
      pixels[i + y * ufpgraph::pv.PTCWidth] = pixels[i + y * ufpgraph::pv.PTCWidth] ^ ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask;
    }
    break;
  }
  case ufpgraph::OrPut: {
    for (rt::Up f57(i, x, x2); f57.go; f57.next()) {
      pixels[i + y * ufpgraph::pv.PTCWidth] = pixels[i + y * ufpgraph::pv.PTCWidth] | ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask;
    }
    break;
  }
  case ufpgraph::AndPut: {
    for (rt::Up f58(i, x, x2); f58.go; f58.next()) {
      pixels[i + y * ufpgraph::pv.PTCWidth] = pixels[i + y * ufpgraph::pv.PTCWidth] & (ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask);
    }
    break;
  }
  case ufpgraph::NotPut: {
    for (rt::Up f59(i, x, x2); f59.go; f59.next()) {
      pixels[i + y * ufpgraph::pv.PTCWidth] = ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask ^ ufpgraph::pv.ColorMask;
    }
    break;
  }
  default: {
    for (rt::Up f60(i, x, x2); f60.go; f60.next()) {
      pixels[i + y * ufpgraph::pv.PTCWidth] = ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask;
    }
    break;
  }
  }
  ufpgraph::ptc_surface_unlock();
  ufpgraph::ptc_update();
}

void ptc_VLineProc_8bpp(i16 x, i16 y, i16 y2) {
  u8* pixels;
  u16 i;
  i16 ytmp;
  // Writeln('ptc_VLineProc_8bpp(', x, ', ', y, ', ', y2, ')');
  // must we swap the values?
  if (y >= y2) {
    ytmp = y2;
    y2 = y;
    y = ytmp;
  }
  x += ufpgraph::pv.StartXViewPort;
  y += ufpgraph::pv.StartYViewPort;
  y2 += ufpgraph::pv.StartYViewPort;
  if (ufpgraph::pv.ClipPixels) {
    if (ufpgraph::LineClipped(x, y, x, y2, ufpgraph::pv.StartXViewPort, ufpgraph::pv.StartYViewPort, ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth, ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight)) {
      return;
    }
  }
  pixels = (u8*)ufpgraph::ptc_surface_lock();
  switch (ufpgraph::pv.CurrentWriteMode) {
  case ufpgraph::XORPut: {
    for (rt::Up f61(i, y, y2); f61.go; f61.next()) {
      pixels[x + i * ufpgraph::pv.PTCWidth] = pixels[x + i * ufpgraph::pv.PTCWidth] ^ ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask;
    }
    break;
  }
  case ufpgraph::OrPut: {
    for (rt::Up f62(i, y, y2); f62.go; f62.next()) {
      pixels[x + i * ufpgraph::pv.PTCWidth] = pixels[x + i * ufpgraph::pv.PTCWidth] | ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask;
    }
    break;
  }
  case ufpgraph::AndPut: {
    for (rt::Up f63(i, y, y2); f63.go; f63.next()) {
      pixels[x + i * ufpgraph::pv.PTCWidth] = pixels[x + i * ufpgraph::pv.PTCWidth] & (ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask);
    }
    break;
  }
  case ufpgraph::NotPut: {
    for (rt::Up f64(i, y, y2); f64.go; f64.next()) {
      pixels[x + i * ufpgraph::pv.PTCWidth] = ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask ^ ufpgraph::pv.ColorMask;
    }
    break;
  }
  default: {
    for (rt::Up f65(i, y, y2); f65.go; f65.next()) {
      pixels[x + i * ufpgraph::pv.PTCWidth] = ufpgraph::pv.CurrentColor & ufpgraph::pv.ColorMask;
    }
    break;
  }
  }
  ufpgraph::ptc_surface_unlock();
  ufpgraph::ptc_update();
}

void ptc_PatternLineProc_8bpp(i16 x1, i16 x2, i16 y) {
  u8* pixels;
  i16 NrIterations;
  i16 i;
  i16 j;
  u8 TmpFillPattern;
  // convert to global coordinates ...
  x1 = x1 + ufpgraph::pv.StartXViewPort;
  x2 = x2 + ufpgraph::pv.StartXViewPort;
  y = y + ufpgraph::pv.StartYViewPort;
  // if line was fully clipped then exit...
  if (ufpgraph::LineClipped(x1, y, x2, y, ufpgraph::pv.StartXViewPort, ufpgraph::pv.StartYViewPort, ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth, ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight)) {
    return;
  }
  // Get the current pattern
  TmpFillPattern = ufpgraph::c.fillpatternTable[ufpgraph::pv.FillSettings.pattern][(y & 7) + 1];
  pixels = (u8*)ufpgraph::ptc_surface_lock();
  // number of times to go throuh the 8x8 pattern
  NrIterations = rt::abs64(x2 - x1 + 8) / 8;
  for (rt::Up f66(i, 0, NrIterations); f66.go; f66.next()) {
    for (rt::Up f67(j, 0, 7); f67.go; f67.next()) {
      // x1 mod 8
      if ((ufpgraph::pc.RevbitArray[x1 & 7] & TmpFillPattern) != 0) {
        pixels[x1 + y * ufpgraph::pv.PTCWidth] = ufpgraph::pv.FillSettings.color & ufpgraph::pv.ColorMask;
      } else {
        pixels[x1 + y * ufpgraph::pv.PTCWidth] = ufpgraph::pv.CurrentBkColor & ufpgraph::pv.ColorMask;
      }
      ++x1;
      if (x1 > x2) {
        ufpgraph::ptc_surface_unlock();
        ufpgraph::ptc_update();
        return;
      }
    }
  }
  ufpgraph::ptc_surface_unlock();
  ufpgraph::ptc_update();
}

void ptc_setrgbpaletteproc(i16 ColorNum, i16 RedValue, i16 GreenValue, i16 BlueValue) {
  // NOTE: this makes the function compatible to the go32v2 graph implementation, but
  // *not* with TP7
  if (ufpgraph::pv.EGAPaletteEnabled) {
    ColorNum = ufpgraph::pc.DefaultEGAPalette[ColorNum & 15];
  }
  ufpgraph::ptc_SetVGAPalette(ColorNum, rt::shrs(RedValue, 2), rt::shrs(GreenValue, 2), rt::shrs(BlueValue, 2));
}

void ptc_getrgbpaletteproc(i16 ColorNum, i16& RedValue, i16& GreenValue, i16& BlueValue) {
  // NOTE: this makes the function compatible to the go32v2 graph implementation, but
  // *not* with TP7
  if (ufpgraph::pv.EGAPaletteEnabled) {
    ColorNum = ufpgraph::pc.DefaultEGAPalette[ColorNum & 15];
  }
  RedValue = ufpgraph::pv.VGAPalette[ColorNum][0] << 2;
  GreenValue = ufpgraph::pv.VGAPalette[ColorNum][1] << 2;
  BlueValue = ufpgraph::pv.VGAPalette[ColorNum][2] << 2;
}

void ptc_PutImageproc_8bpp(i16 X, i16 Y, void* Bitmap, u16 BitBlt) {
  u8* pixels;
  i32 k;
  i16 i;
  i16 j;
  i16 y1;
  i16 x1;
  i16 deltaX;
  i16 deltaX1;
  i16 deltaY;
  u32 JxW;
  u32 I_JxW;
  X += ufpgraph::pv.StartXViewPort;
  Y += ufpgraph::pv.StartYViewPort;
  // width/height are 1-based, coordinates are zero based
  x1 = (i64)(*(ufpgraph::ptw_2*)Bitmap)[0] + X - 1;
  // get width and adjust end coordinate accordingly
  y1 = (i64)(*(ufpgraph::ptw_2*)Bitmap)[1] + Y - 1;
  // get height and adjust end coordinate accordingly
  deltaY = 0;
  deltaX = 0;
  deltaX1 = 0;
  k = 6;
  // Three reserved longs at start of bitmap
  // check which part of the image is in the viewport
  if (ufpgraph::pv.ClipPixels) {
    if (Y < ufpgraph::pv.StartYViewPort) {
      deltaY = ufpgraph::pv.StartYViewPort - Y;
      k += (x1 - X + 1) * deltaY;
      Y = ufpgraph::pv.StartYViewPort;
    }
    if (y1 > ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight) {
      y1 = ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight;
    }
    if (X < ufpgraph::pv.StartXViewPort) {
      deltaX = ufpgraph::pv.StartXViewPort - X;
      X = ufpgraph::pv.StartXViewPort;
    }
    if (x1 > ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth) {
      deltaX1 = x1 - (ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth);
      x1 = ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth;
    }
  }
  pixels = (u8*)ufpgraph::ptc_surface_lock();
  switch (BitBlt) {
  case ufpgraph::XORPut: {
    for (rt::Up f68(j, Y, y1); f68.go; f68.next()) {
      JxW = j * ufpgraph::pv.PTCWidth;
      k += deltaX;
      for (rt::Up f69(i, X, x1); f69.go; f69.next()) {
        I_JxW = i + (i64)JxW;
        pixels[I_JxW] = pixels[I_JxW] ^ (*(ufpgraph::pt_3*)Bitmap)[k] & ufpgraph::pv.ColorMask;
        ++k;
      }
      k += deltaX1;
    }
    break;
  }
  case ufpgraph::OrPut: {
    for (rt::Up f70(j, Y, y1); f70.go; f70.next()) {
      JxW = j * ufpgraph::pv.PTCWidth;
      k += deltaX;
      for (rt::Up f71(i, X, x1); f71.go; f71.next()) {
        I_JxW = i + (i64)JxW;
        pixels[I_JxW] = pixels[I_JxW] | (*(ufpgraph::pt_3*)Bitmap)[k] & ufpgraph::pv.ColorMask;
        ++k;
      }
      k += deltaX1;
    }
    break;
  }
  case ufpgraph::AndPut: {
    for (rt::Up f72(j, Y, y1); f72.go; f72.next()) {
      JxW = j * ufpgraph::pv.PTCWidth;
      k += deltaX;
      for (rt::Up f73(i, X, x1); f73.go; f73.next()) {
        I_JxW = i + (i64)JxW;
        pixels[I_JxW] = pixels[I_JxW] & ((*(ufpgraph::pt_3*)Bitmap)[k] & ufpgraph::pv.ColorMask);
        ++k;
      }
      k += deltaX1;
    }
    break;
  }
  case ufpgraph::NotPut: {
    for (rt::Up f74(j, Y, y1); f74.go; f74.next()) {
      JxW = j * ufpgraph::pv.PTCWidth;
      k += deltaX;
      for (rt::Up f75(i, X, x1); f75.go; f75.next()) {
        pixels[i + (i64)JxW] = (*(ufpgraph::pt_3*)Bitmap)[k] & ufpgraph::pv.ColorMask ^ ufpgraph::pv.ColorMask;
        ++k;
      }
      k += deltaX1;
    }
    break;
  }
  default: {
    {
      for (rt::Up f76(j, Y, y1); f76.go; f76.next()) {
        JxW = j * ufpgraph::pv.PTCWidth;
        k += deltaX;
        for (rt::Up f77(i, X, x1); f77.go; f77.next()) {
          pixels[i + (i64)JxW] = (*(ufpgraph::pt_3*)Bitmap)[k] & ufpgraph::pv.ColorMask;
          ++k;
        }
        k += deltaX1;
      }
    }
    break;
  }
  }
  // case
  ufpgraph::ptc_surface_unlock();
  ufpgraph::ptc_update();
}

void PTC_GetImageProc_8bpp(i16 X1, i16 Y1, i16 X2, i16 Y2, void* Bitmap) {
  u8* pixels;
  i16 x;
  i16 y;
  i16 i;
  i16 j;
  i16 vpx1;
  i16 vpx2;
  i16 vpy1;
  i16 vpy2;
  i32 k;
  (*(ufpgraph::ptw_3*)Bitmap)[0] = X2 - X1 + 1;
  // First longint  is width
  (*(ufpgraph::ptw_3*)Bitmap)[1] = Y2 - Y1 + 1;
  // Second longint is height
  (*(ufpgraph::ptw_3*)Bitmap)[2] = 0;
  // Third longint is reserved
  k = 6;
  // Three reserved longs at start of bitmap
  vpx1 = X1 + ufpgraph::pv.StartXViewPort;
  vpx2 = X2 + ufpgraph::pv.StartXViewPort;
  vpy1 = Y1 + ufpgraph::pv.StartYViewPort;
  vpy2 = Y2 + ufpgraph::pv.StartYViewPort;
  // check which part of the image is in the viewport
  if (ufpgraph::pv.ClipPixels) {
    if (vpx1 < ufpgraph::pv.StartXViewPort) {
      vpx1 = ufpgraph::pv.StartXViewPort;
    }
    if (vpx2 > ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth) {
      vpx2 = ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth;
    }
    if (vpy1 < ufpgraph::pv.StartYViewPort) {
      vpy1 = ufpgraph::pv.StartYViewPort;
    }
    if (vpy2 > ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight) {
      vpy2 = ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight;
    }
  }
  // check if coordinates are on the screen
  if (vpx1 < 0) {
    vpx1 = 0;
  }
  if (vpx2 >= ufpgraph::pv.PTCWidth) {
    vpx2 = ufpgraph::pv.PTCWidth - 1;
  }
  if (vpy1 < 0) {
    vpy1 = 0;
  }
  if (vpy2 >= ufpgraph::pv.PTCHeight) {
    vpy2 = ufpgraph::pv.PTCHeight - 1;
  }
  i = X2 - X1 + 1;
  j = (i64)i * (vpy1 - ufpgraph::pv.StartYViewPort - Y1);
  k += j;
  pixels = (u8*)ufpgraph::ptc_surface_lock();
  for (rt::Up f78(y, vpy1, vpy2); f78.go; f78.next()) {
    for (rt::Up f79(x, vpx1, vpx2); f79.go; f79.next()) {
      (*(ufpgraph::pt_4*)Bitmap)[(i64)k + (x - ufpgraph::pv.StartXViewPort - X1)] = pixels[x + y * ufpgraph::pv.PTCWidth] & ufpgraph::pv.ColorMask;
    }
    k += i;
  }
  ufpgraph::ptc_surface_unlock();
}

void PTC_GetScanlineProc_8bpp(i16 X1, i16 X2, i16 Y, void* Data) {
  u8* pixels;
  i16 x;
  i16 vpx1;
  i16 vpx2;
  vpx1 = X1 + ufpgraph::pv.StartXViewPort;
  vpx2 = X2 + ufpgraph::pv.StartXViewPort;
  Y = Y + ufpgraph::pv.StartYViewPort;
  // constrain to the part of the scanline that is in the viewport
  if (ufpgraph::pv.ClipPixels) {
    if (vpx1 < ufpgraph::pv.StartXViewPort) {
      vpx1 = ufpgraph::pv.StartXViewPort;
    }
    if (vpx2 > ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth) {
      vpx2 = ufpgraph::pv.StartXViewPort + ufpgraph::pv.ViewWidth;
    }
  }
  // constrain to the part of the scanline that is on the screen
  if (vpx1 < 0) {
    vpx1 = 0;
  }
  if (vpx2 >= ufpgraph::pv.PTCWidth) {
    vpx2 = ufpgraph::pv.PTCWidth - 1;
  }
  if ((ufpgraph::pv.ClipPixels && Y <= ufpgraph::pv.StartYViewPort + ufpgraph::pv.ViewHeight && Y >= ufpgraph::pv.StartYViewPort && Y >= 0 && Y < ufpgraph::pv.PTCHeight) || !ufpgraph::pv.ClipPixels) {
    pixels = (u8*)ufpgraph::ptc_surface_lock();
    for (rt::Up f80(x, vpx1, vpx2); f80.go; f80.next()) {
      (*(ufpgraph::WordArray*)Data)[x - ufpgraph::pv.StartXViewPort - X1] = pixels[x + Y * ufpgraph::pv.PTCWidth] & ufpgraph::pv.ColorMask;
    }
    ufpgraph::ptc_surface_unlock();
  }
}

void ptc_Init640x480x16() {
  ufpgraph::pv.PTCWidth = scr::LW;
  ufpgraph::pv.PTCHeight = 480;
  ufpgraph::pv.CurrentActivePage = 0;
  rt::fill(&ufpgraph::v.Screen, (int)sizeof(ufpgraph::TScreen), (int)0);
  ufpgraph::ptc_InitPalette16(false);
  ufpgraph::pv.ColorMask = 15;
}

void ptc_none() {
}

void Closegraph() {
  if (!ufpgraph::pv.IsGraphMode) {
    ufpgraph::pv._GraphResult = ufpgraph::grNoInitGraph;
    return;
  }
  ufpgraph::pv.IsGraphMode = false;
}

ufpgraph::TModeInfo* queryadapterinfo() {
  ufpgraph::TModeInfo mode;
  ufpgraph::TModeInfo* queryadapterinfo_r;
  queryadapterinfo_r = ufpgraph::pv.ModeList;
  if (ufpgraph::pv.ModeList != nullptr) {
    return queryadapterinfo_r;
  }
  ufpgraph::initmode(mode);
  mode.DriverNumber = ufpgraph::VGA;
  mode.ModeNumber = ufpgraph::VGAHi;
  rt::sassign(mode.ModeName, rt::lit("640 x 480 VGA"));
  mode.MaxX = scr::LW - 1;
  mode.MaxY = 479;
  mode.Hardwarepages = 1;
  mode.MaxColor = 16;
  mode.PaletteSize = 16;
  mode.DirectColor = false;
  mode.XAspect = 10000;
  mode.YAspect = 10000;
  mode.DirectPutPixel = (ufpgraph::TProcAnon)(void*)&ufpgraph::ptc_DirectPixelProc_8bpp;
  mode.PutPixel = (ufpgraph::TProcAnon_2)(void*)&ufpgraph::ptc_PutPixelProc_8bpp;
  mode.GetPixel = (ufpgraph::TProcAnon_1)(void*)&ufpgraph::ptc_GetPixelProc_8bpp;
  mode.PutImage = (ufpgraph::TProcAnon_4)(void*)&ufpgraph::ptc_PutImageproc_8bpp;
  mode.GetImage = (ufpgraph::TProcAnon_5)(void*)&ufpgraph::PTC_GetImageProc_8bpp;
  mode.GetScanLine = (ufpgraph::TProcAnon_14)(void*)&ufpgraph::PTC_GetScanlineProc_8bpp;
  mode.HLine = (ufpgraph::TProcAnon_9)(void*)&ufpgraph::ptc_HLineProc_8bpp;
  mode.VLine = (ufpgraph::TProcAnon_10)(void*)&ufpgraph::ptc_VLineProc_8bpp;
  mode.PatternLine = (ufpgraph::TProcAnon_11)(void*)&ufpgraph::ptc_PatternLineProc_8bpp;
  mode.SetRGBPalette = (ufpgraph::TProcAnon_20)(void*)&ufpgraph::ptc_setrgbpaletteproc;
  mode.GetRGBPalette = (ufpgraph::TProcAnon_21)(void*)&ufpgraph::ptc_getrgbpaletteproc;
  mode.InitMode = (ufpgraph::TProcAnon_17)(void*)&ufpgraph::ptc_Init640x480x16;
  ufpgraph::addmode(mode);
  ufpgraph::v.SaveVideoState = (ufpgraph::TProcAnon_18)(void*)&ufpgraph::ptc_none;
  ufpgraph::v.RestoreVideoState = (ufpgraph::TProcAnon_19)(void*)&ufpgraph::ptc_none;
  queryadapterinfo_r = ufpgraph::pv.ModeList;
  return queryadapterinfo_r;
}

void init_() {
  ufpgraph::InitializeGraph();
}

void fini_() {
}
void reset_() {
  rt::reinit(v);
  rt::reinit(c);
  rt::reinit(pv);
  rt::reinit(pc);
}
}}
