// Part of GodPlanets. First version translated from vpa64/src/vpa/scrsaver.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "ScrSaver.h"
#include "AuxF.h"
#include "Building.h"
#include "ccFileUtil.h"
#include "Config.h"
#include "ConfigIO.h"
#include "Details.h"
#include "Dos.h"
#include "ExtFeat.h"
#include "GPHost.h"
#include "Hullfunc.h"
#include "HullHelp.h"
#include "Ini.h"
#include "Keyboard.h"
#include "Manager.h"
#include "Messages.h"
#include "Mouse.h"
#include "MsgRead.h"
#include "MsgWin.h"
#include "NuGame.h"
#include "PcSpk.h"
#include "PHDiplo.h"
#include "PHostM.h"
#include "Plansim.h"
#include "PortWin.h"
#include "ptcgraph.h"
#include "PVCRALG.h"
#include "Report.h"
#include "RST_TRN.h"
#include "Scores.h"
#include "Screen.h"
#include "Simul.h"
#include "StrF.h"
#include "SVGA.h"
#include "SysUtils.h"
#include "TCombat.h"
#include "TPCompat.h"
#include "UtilExt.h"
#include "UtilFmt.h"
#include "VCS.h"
#include "VHLP.h"
#include "VPA.h"
#include "VPA2.h"
#include "VPA3.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uScrSaver {
#pragma pack(push,1)
struct PC {
  rt::Set<0,32> ShipPic = rt::Set<0,32>(rt::mkset({{5,7}, {9,20}, {29,33}, {45,47}, {49,49}, {50,50}, {54,69}, {72,74}, {76,80}, {84,90}, {97,114}, {117,125}, {128,137}, {140,144}, {146,149}}));
};
#pragma pack(pop)
static PC pc;

// procedure GrayScale;
// var	gpal	: array [0..15] of byte;
// i,k	: int;
// begin
// for i:=0 to 15 do
// begin
// k:=pal[i,1]+pal[i,2]+pal[i,3];
// if k<48  then k:=Black else
// if k<96  then k:=DarkGray else
// if k<144 then k:=LightGray else
// k:=White;
// gpal[i]:=k;
// end;
// asm
// push	ds
// cld
// lds	si,dword ptr img+4
// lodsw		{ image header contains xsize-1, ysize-1 }
// shr	ax,3
// inc	ax
// mov	di,ax	{ di = x size in bytes }
// lodsw
// inc	ax
// mov	dx,ax	{ dh = y size }
// @@1:	mov	bx,di
// push	si
// mov	bh,1	{ bh = bit mask }
// @@2:	mov	cl,8
// @@3:	xor	ah,ah
// mov	ch,4
// push	si
// @@4:    mov	al,[si]	{ get color into ah }
// and	al,bh
// shl	ah,1
// or	al,al
// jz	@@41
// inc	ah
// @@41:   add	si,di
// dec	ch
// jnz	@@4
// pop	si
// push	bx
// lea	bx,gpal	{ convert color in ah }
// xchg	al,ah
// xor	ah,ah
// add	bx,ax
// mov	ah,ss:[bx]
// pop	bx
// mov	ch,4
// ror	ah,3
// push	si
// @@5:	mov	al,[si]	{ set new color from ah }
// not	bh
// and	al,bh
// not	bh
// test	ah,1
// jz	@@51
// or	al,bh
// @@51:   mov	[si],al
// rol	ah,1
// add	si,di
// dec	ch
// jnz	@@5
// pop	si
// rol	bh,1
// dec	cl
// jnz	@@3
// inc	si
// dec	bl
// jnz	@@2
// pop	si
// add	si,di
// add	si,di
// add	si,di
// add	si,di
// dec	dx
// jnz	@@1
// pop	ds
// end;
// end;
void ScreenSaver() {
  u8 pic;
  i16 x;
  i16 y;
  i16 dx;
  i16 dy;
  i16 sx;
  i16 sy;
  Bool vert;
  uVPAData::LRtype lr;
  rt::Arr<rt::Arr<u8,1,3>,0,15> pal0;
  rt::Arr<rt::Arr<u8,1,3>,0,15> pal1;
  rt::Arr<rt::Arr<u8,1,3>,0,15> pal2;
  uScreen::MouseOff();
  uptcgraph::ClearDevice();
  uVPAData::UnLockReservedMemory(uVPAData::ReservedMemory);
  uTCombat::TCombatInit(uAuxF::No);
  rt::move(&uTCombat::v.pal, &pal0, 48);
  // store initial palette
  // CheckMem(ImgSize);
  // GetMem(eimg,ImgSize);
  lr = uVPAData::Right;
  // GrayScale;
  // Move(img[Right]^,eimg^,ImgSize);
  do {
    do {
      pic = rt::random32(150) + 1;
    } while (!uScrSaver::pc.ShipPic.has(pic));
    vert = uTCombat::c.RotPic.has(pic) && (rt::random32(100) & 1) == 0;
    if (!vert) {
      lr = (uVPAData::LRtype)(rt::random32(100) & 1);
    }
    rt::move(&pal0, &uTCombat::v.pal, 48);
    // restore initial palette
    uTCombat::LoadPic(uVPAData::Left, pic, uAuxF::No, uAuxF::No, uAuxF::No, uAuxF::No);
    // just to get ship palette
    rt::move(&uTCombat::v.pal, &pal1, 48);
    // store uncut ship palette
    rt::fill((uTCombat::v.img[lr]), uTCombat::ImgSize, (int)0);
    uTCombat::LoadPic(lr, pic, !vert && uTCombat::c.RotPic.has(pic), (lr == uVPAData::Right) != uTCombat::c.FliPic.has(pic), uAuxF::No, uAuxF::Yes);
    uTCombat::LoadPic((uVPAData::LRtype)((u8)lr ^ 1), uTCombat::ExplPic, uAuxF::No, uAuxF::No, uAuxF::Yes, uAuxF::Yes);
    rt::move(&uTCombat::v.pal, &pal2, 48);
    // store ship+expl palette
    rt::move(&pal1, &uTCombat::v.pal, 48);
    // set uncut ship palette
    uTCombat::SetPal();
    // GrayScale;
    // asm
    // { create a combination of 2 images }
    // push	ds
    // les	di,dword ptr img
    // lds	si,dword ptr img+4
    // lodsw		{ image header contains xsize-1, ysize-1 }
    // mov	sx,ax
    // mov	dl,al
    // shr	dl,3
    // inc	dl	{ dl = x size in bytes }
    // stosw		{ x size = unchanged }
    // lodsw
    // mov	sy,ax
    // mov	dh,al
    // inc	dh	{ dh = y size in lines }
    // cmp	vert,Yes
    // jne	@@65
    // inc	ax	{ new y size = +1 }
    // @@65:	stosw
    // mov	al,dh
    // mul	dl
    // shl	ax,2
    // mov	bx,ax	{ bx = image size in bytes }
    // mov	cx,ax
    // push	si
    // push	di
    // rep	movsb	{ copy image 1 to image 2 }
    // cmp	vert,Yes
    // jne	@@66
    // xor	ax,ax
    // mov	cl,dl
    // shl	cl,4
    // rep	stosb	{ add 1 blank line (4 bit planes) }
    // @@66:	pop	di
    // pop	si
    // cmp	vert,Yes
    // jne	@@60
    // { vertical shift }
    // mov	al,dl
    // shl	ax,2
    // add	di,ax	{ shift by 1 line (4 bit planes) }
    // mov	cx,bx
    // @@61:	lodsb
    // xor	es:[di],al
    // inc	di
    // loop	@@61
    // jmp	@@69
    // @@60:	{ horizontal shift; note: there is a blank column at the right edge }
    // mov	cx,bx
    // xor	bh,bh
    // @@62:	lodsb
    // xor	ah,ah
    // ror	ax,1
    // or	al,bh
    // mov	bh,ah
    // xor	es:[di],al
    // inc	di
    // loop	@@62
    // @@69:   pop	ds
    // end;
    sx = (*rt::nn(uTCombat::v.img[lr]))[1] + 1;
    if (vert) {
      ++(*rt::nn(uTCombat::v.img[lr]))[2];
    }
    sy = (*rt::nn(uTCombat::v.img[lr]))[2] + 1;
    if (vert) {
      x = rt::random64(639 - sx);
      y = 479 - sy;
      dx = 0;
      dy = -1;
    } else {
      y = rt::random64(479 - sy - 30) + 30;
      dy = 0;
      if (lr == uVPAData::Right) {
        x = 639 - sx;
        dx = -1;
      } else {
        x = 1;
        dx = 1;
      }
    }
    // PortPutPic(x,y,img[Right]^,NormalPut);
    // Delay(500);
    do {
      // if dx<=0 then begin
      // end;
      uAuxF::Delay(18);
      // PORT: DOS idle call removed
      x += dx;
      y += dy;
      uScreen::WaitRetrace();
      if (!uVPAData::c.useSVGA) {
        uScreen::PortPutPic(x, y, (void*)(uTCombat::v.img[lr]), uptcgraph::NormalPut);
      } else {
        uTCombat::convertImage((void*)(uTCombat::v.img[lr]), rt::open(uTCombat::v.img256));
        uScreen::PortPutPic(x, y, (void*)&uTCombat::v.img256, uptcgraph::NormalPut);
      }
    } while (!((((x <= 0 || x >= 640 - sx) || y <= 0) || uKeyboard::KeyPressed()) || uScreen::c.mEvent != 0));
    // delete ship picture
    if (!uVPAData::c.useSVGA) {
      uScreen::PortPutPic(x, y, (void*)(uTCombat::v.img[lr]), uptcgraph::XORPut);
    } else {
      uTCombat::convertImage((void*)(uTCombat::v.img[lr]), rt::open(uTCombat::v.img256));
      uScreen::PortPutPic(x, y, (void*)&uTCombat::v.img256, uptcgraph::XORPut);
    }
    dx = uAuxF::Min(uAuxF::Max(x + sx / 2 - 52, 0), 536);
    dy = uAuxF::Max(y + sy / 2 - 46, 0);
    lr = (uVPAData::LRtype)((u8)lr ^ 1);
    rt::move(&pal2, &uTCombat::v.pal, 48);
    // set ship+expl palette
    uTCombat::SetPal();
    if (!uVPAData::c.useSVGA) {
      uScreen::PortPutPic(dx, dy, (void*)(uTCombat::v.img[lr]), uptcgraph::XORPut);
      // draw expl
      uAuxF::Delay(500);
      uScreen::PortPutPic(dx, dy, (void*)(uTCombat::v.img[lr]), uptcgraph::XORPut);
    } else {
      uTCombat::convertImage((void*)(uTCombat::v.img[lr]), rt::open(uTCombat::v.img256));
      uScreen::PortPutPic(dx, dy, (void*)&uTCombat::v.img256, uptcgraph::XORPut);
      // draw expl
      uAuxF::Delay(500);
      uTCombat::convertImage((void*)(uTCombat::v.img[lr]), rt::open(uTCombat::v.img256));
      uScreen::PortPutPic(dx, dy, (void*)&uTCombat::v.img256, uptcgraph::XORPut);
    }
  } while (!(uKeyboard::KeyPressed() || uScreen::c.mEvent != 0));
  if (uKeyboard::KeyPressed()) {
    uKeyboard::ReadKey();
  }
  uScreen::c.mEvent = 0;
  // FreeMem(eimg,ImgSize);
  uTCombat::TCombatFinish();
  uVPAData::LockReservedMemory();
  if (uScreen::c.BadVideoOrMouse) {
    uScreen::PortRestoreCrtMode();
  }
  if (uVPAData::c.useSVGA) {
    uScreen::PortSetGraphMode(3);
  } else if (uVPAData::c.customBGI) {
    uScreen::PortSetGraphMode(uVPAData::v.bgiMode);
  } else {
    uScreen::PortSetGraphMode(uptcgraph::VGAHi);
  }
  uScreen::DrawRightScreen();
  uScreen::MouseOn();
  uScreen::ResetMouse();
  if (uVPAData::c.lock != 0) {
    uVPAData::c.force = uVPAData::c.lock;
    uScreen::c.ForceKey = 13;
  }
  uScreen::c.ch = 2;
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(pc);
}
}}
