// Part of GodPlanets. First version translated from vpa64/src/unit/strf.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#pragma once
#include "rt.h"
namespace GodPlanet {
namespace uStrF {
using str20 = rt::PStr<20>;
using str40 = rt::PStr<40>;
using str79 = rt::PStr<79>;
using str30 = rt::PStr<30>;
using str60 = rt::PStr<60>;
using filename = rt::PStr<24>;
using fileext = rt::PStr<3>;
void LTrim(rt::PStr<255>& s);
void RTrim(rt::PStr<255>& s);
void Trim(rt::PStr<255>& s);
rt::PStr<255> ITrim(rt::PStr<255> s);
u8 RLen(rt::PStr<255> s);
void LPad(rt::PStr<255>& s, u8 l);
void RPad(rt::PStr<255>& s, u8 l);
void Upper(rt::PStr<255>& s);
void Lower(rt::PStr<255>& s);
void Capitalize(rt::PStr<255>& s);
void ProcessTabs(rt::PStr<255>& s);
i32 Value(rt::PStr<20> s);
rt::PStr<20> NStr(i32 a);
rt::PStr<20> NStr0(i32 a);
rt::PStr<20> NStr0Pad(i32 a, u8 b);
rt::PStr<20> NStr00(i32 a, rt::PStr<20> s0);
rt::PStr<20> NSStr(i32 a);
rt::PStr<20> NStrMax(i32 a, u8 n, Char c_);
rt::PStr<20> NStrDiff(i32 a, u8 n);
rt::PStr<20> Proper(u8 n, rt::PStr<20> s);
rt::PStr<20> LeftWord(rt::PStr<255> s);
Char Parse(rt::PStr<255>& s, rt::PStr<255>& s1, rt::PStr<20> delim);
void StrSubst(rt::PStr<255>& s, rt::PStr<20> a, rt::PStr<20> b);
Bool StrCmp(rt::PStr<40> s1, rt::PStr<40> s2, u8 l);
u8 PosInStr(rt::PStr<255>& s1, rt::PStr<255>& s2);
u16 ItemPos(rt::PStr<255>& s1, void* s);
void ItemStr(void* s, u16 n, rt::PStr<255>& s1);
#pragma pack(push,1)
struct C_ {
  rt::Arr<Char,0,255> UChr = rt::tochars<rt::Arr<Char,0,255>>(rt::lit("\000\001\002\003\004\005\006\007\010\011\012\013\014\015\016\017\020\021\022\023\024\025\026\027\030\031\032\033\034\035\036\037 !\"#$%&'()*+,-./0123456789:;<=>\?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`ABCDEFGHIJKLMNOPQRSTUVWXYZ{|}~\177\200\201\202\203\204\205\206\207\210\211\212\213\214\215\216\217\220\221\222\223\224\225\226\227\230\231\232\233\234\235\236\237\200\201\202\203\204\205\206\207\210\211\212\213\214\215\216\217\260\261\262\263\264\265\266\267\270\271\272\273\274\275\276\277\300\301\302\303\304\305\306\307\310\311\312\313\314\315\316\317\320\321\322\323\324\325\326\327\330\331\332\333\334\335\336\337\220\221\222\223\224\225\226\227\230\231\232\233\234\235\236\237\360\361\362\363\364\365\366\367\370\371\372\373\374\375\376\377"));
  rt::Arr<Char,0,255> LChr = rt::tochars<rt::Arr<Char,0,255>>(rt::lit("\000\001\002\003\004\005\006\007\010\011\012\013\014\015\016\017\020\021\022\023\024\025\026\027\030\031\032\033\034\035\036\037 !\"#$%&'()*+,-./0123456789:;<=>\?@abcdefghijklmnopqrstuvwxyz[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~\177\240\241\242\243\244\245\246\247\250\251\252\253\254\255\256\257\340\341\342\343\344\345\346\347\350\351\352\353\354\355\356\357\240\241\242\243\244\245\246\247\250\251\252\253\254\255\256\257\260\261\262\263\264\265\266\267\270\271\272\273\274\275\276\277\300\301\302\303\304\305\306\307\310\311\312\313\314\315\316\317\320\321\322\323\324\325\326\327\330\331\332\333\334\335\336\337\340\341\342\343\344\345\346\347\350\351\352\353\354\355\356\357\360\361\362\363\364\365\366\367\370\371\372\373\374\375\376\377"));
};
#pragma pack(pop)
extern C_ c;
void init_(); void fini_(); void reset_();
}}
