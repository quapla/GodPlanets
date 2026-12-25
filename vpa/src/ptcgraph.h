// Part of GodPlanets. First version translated from compatibility/pascal/ptcgraph.pas (VPA64 4.1.85); this file is the source now.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uptcgraph {
struct ViewPortType;
struct FillSettingsType;
struct LineSettingsType;
struct TextSettingsType;
struct PointType;
constexpr int Black = 0;
constexpr int Blue = 1;
constexpr int Green = 2;
constexpr int Cyan = 3;
constexpr int Red = 4;
constexpr int Magenta = 5;
constexpr int Brown = 6;
constexpr int LightGray = 7;
constexpr int DarkGray = 8;
constexpr int LightBlue = 9;
constexpr int LightGreen = 10;
constexpr int LightCyan = 11;
constexpr int LightRed = 12;
constexpr int LightMagenta = 13;
constexpr int Yellow = 14;
constexpr int White = 15;
constexpr int SolidLn = 0;
constexpr int DottedLn = 1;
constexpr int CenterLn = 2;
constexpr int DashedLn = 3;
constexpr int UserBitLn = 4;
constexpr int NormWidth = 1;
constexpr int ThickWidth = 3;
constexpr int DefaultFont = 0;
constexpr int TriplexFont = 1;
constexpr int SmallFont = 2;
constexpr int SansSerifFont = 3;
constexpr int GothicFont = 4;
constexpr int HorizDir = 0;
constexpr int VertDir = 1;
constexpr int LeftText = 0;
constexpr int CenterText = 1;
constexpr int RightText = 2;
constexpr int BottomText = 0;
constexpr int TopText = 2;
constexpr int EmptyFill = 0;
constexpr int SolidFill = 1;
constexpr int LineFill = 2;
constexpr int LtSlashFill = 3;
constexpr int SlashFill = 4;
constexpr int BkSlashFill = 5;
constexpr int LtBkSlashFill = 6;
constexpr int HatchFill = 7;
constexpr int XHatchFill = 8;
constexpr int InterleaveFill = 9;
constexpr int WideDotFill = 10;
constexpr int CloseDotFill = 11;
constexpr int UserFill = 12;
constexpr int NormalPut = 0;
constexpr int CopyPut = 0;
constexpr int XORPut = 1;
constexpr int OrPut = 2;
constexpr int AndPut = 3;
constexpr int NotPut = 4;
constexpr Bool ClipOn = true;
constexpr Bool ClipOff = false;
constexpr Bool TopOn = true;
constexpr Bool TopOff = false;
constexpr int VGA = 9;
constexpr int VGAHi = 2;
constexpr int VGALo = 0;
constexpr int VGAMed = 1;
constexpr int Detect = 0;
constexpr int grOK = 0;
constexpr int D4bit = 11;
constexpr int m640x480 = 30006;
#pragma pack(push,1)
struct ViewPortType {
  i16 x1, y1, x2, y2;
  Bool Clip;
};
#pragma pack(pop)
static_assert(sizeof(ViewPortType)==9);
#pragma pack(push,1)
struct FillSettingsType {
  u16 Pattern;
  u16 Color;
};
#pragma pack(pop)
static_assert(sizeof(FillSettingsType)==4);
#pragma pack(push,1)
struct LineSettingsType {
  u16 LineStyle;
  u16 Pattern;
  u16 Thickness;
};
#pragma pack(pop)
static_assert(sizeof(LineSettingsType)==6);
#pragma pack(push,1)
struct TextSettingsType {
  u16 Font;
  u16 Direction;
  u16 CharSize;
  u16 Horiz;
  u16 Vert;
};
#pragma pack(pop)
static_assert(sizeof(TextSettingsType)==10);
using FillPatternType = rt::Arr<u8,1,8>;
#pragma pack(push,1)
struct PointType {
  i16 x, y;
};
#pragma pack(pop)
static_assert(sizeof(PointType)==4);
void InitGraph(i16& d, i16& m, const rt::PStr<255>& path);
void CloseGraph();
i16 GraphResult();
rt::PStr<255> GraphErrorMsg(i16 e);
i16 RegisterBGIFont(void* font);
i16 RegisterBGIDriver(void* drv);
void GraphDefaults();
void ClearDevice();
void ClearViewPort();
void SetViewPort(i16 x1, i16 y1, i16 x2, i16 y2, Bool clip);
void GetViewSettings(uptcgraph::ViewPortType& vp);
void GetFillSettings(uptcgraph::FillSettingsType& fs);
void GetLineSettings(uptcgraph::LineSettingsType& ls);
void GetTextSettings(uptcgraph::TextSettingsType& ts);
void SetColor(u16 c_);
u16 GetColor();
void SetBkColor(u16 c_);
i16 GetMaxX();
i16 GetMaxY();
i16 GetX();
i16 GetY();
void MoveTo(i16 x, i16 y);
void MoveRel(i16 x, i16 y);
void LineTo(i16 x, i16 y);
void LineRel(i16 x, i16 y);
void Line(i16 x1, i16 y1, i16 x2, i16 y2);
void Rectangle(i16 x1, i16 y1, i16 x2, i16 y2);
void Bar(i16 x1, i16 y1, i16 x2, i16 y2);
void Circle(i16 x, i16 y, u16 r);
void Arc(i16 x, i16 y, u16 a1, u16 a2, u16 r);
void Ellipse(i16 x, i16 y, u16 a1, u16 a2, u16 rx, u16 ry);
void FillEllipse(i16 x, i16 y, u16 rx, u16 ry);
void FloodFill(i16 x, i16 y, u16 border);
void PutPixel(i16 x, i16 y, u16 c_);
u16 GetPixel(i16 x, i16 y);
void SetLineStyle(u16 st, u16 pat, u16 th);
void SetFillStyle(u16 p, u16 c_);
void SetFillPattern(const uptcgraph::FillPatternType& p, u16 c_);
void SetWriteMode(i16 m);
void SetTextStyle(u16 font, u16 dir, u16 size);
void SetTextJustify(u16 h, u16 v_);
void OutText(const rt::PStr<255>& s);
void OutTextXY(i16 x, i16 y, const rt::PStr<255>& s);
u16 TextWidth(const rt::PStr<255>& s);
u16 TextHeight(const rt::PStr<255>& s);
i32 ImageSize(i16 x1, i16 y1, i16 x2, i16 y2);
void GetImage(i16 x1, i16 y1, i16 x2, i16 y2, void* buf);
void PutImage(i16 x, i16 y, void* buf, u16 mode);
void SetRGBPalette(i16 n, i16 r, i16 g, i16 b);
void GetRGBPalette(i16 n, i16& r, i16& g, i16& b);
void SetPalette(u16 n, i8 c_);
void SmoothBegin();
void SmoothEnd();
void init_(); void fini_(); void reset_();
}}
