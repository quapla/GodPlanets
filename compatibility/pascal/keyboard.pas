{ GodPlanet: adapted copy; the operating system / PTC calls go to unit GPHost. }
{ VPA64 - 64-bit rewrite 2026: changes and additions (C) 2026 by Steffen Frey.
  This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
  If a copy of the MPL was not distributed with this file, You can obtain one at
  https://mozilla.org/MPL/2.0/. }
{$MODE OBJFPC}
Unit Keyboard;   (* Keyboard functions - Windows port *)
{ Replaces the BIOS int 16h code of the DOS version.
  Key codes stay the same as the DOS unit delivered them:
    plain key    -> ASCII code            (high byte 0)
    extended key -> BIOS scan code shl 8  (low byte 0)
  The translation from window key events to BIOS codes is done by
  Free Pascal's ptccrt unit in "enhanced keyboard" mode. }

Interface

const   KbdShft = 3;
        KbdCtrl = 4;
        KbdAlt  = 8;

function FastKeyPressed : boolean;
function KeyPressed : boolean;
function ReadKey : word;
function PreviewKey : word;     { use only if KeyPressed }
function KbdFlags : byte;
procedure StuffKey (k:word);    { put a key into the buffer (BIOS int 16h/05h) }

Implementation

uses TPCompat, Mouse, SysUtils, GPHost;   {4.1.73: TPCompat for EarlyLog}

const BufSize = 64;
var   LastRefresh : QWord = 0;
      Buf        : array [0..BufSize-1] of word;
      Head, Tail : longint;

procedure StuffKey (k:word);
  var n : longint;
  begin
    n:=(Tail+1) mod BufSize;
    if n=Head then Exit;        { buffer full: drop, like the BIOS does }
    Buf[Tail]:=k;
    Tail:=n;
  end;

procedure Pump;
  { Alt+Enter and F11 (window / full screen) are handled by the Godot window }
  var c : longint;
  begin
    c:=HostKey;
    while c>=0 do
    begin
      StuffKey(word(c));
      c:=HostKey;
    end;
    PollMouse;
  end;

function FastKeyPressed : boolean;
  begin
    Pump;
    FastKeyPressed:=Head<>Tail;
  end;

function KeyPressed : boolean;
  begin
    Pump;
    KeyPressed:=Head<>Tail;
    if Head=Tail then Sleep(1);   { the DOS version called the idle interrupt here }
  end;

function ReadKey : word;
  var n : longint;
  begin
    Pump;
    n:=0;
    if Head=Tail then n:=SuspendScreenLock;   { 4.0a14: waiting for a key needs the window thread }
    while Head=Tail do
    begin
      Sleep(2);
      Pump;
    end;
    ResumeScreenLock(n);
    ReadKey:=Buf[Head];
    Head:=(Head+1) mod BufSize;
  end;

function PreviewKey : word;
  begin
    Pump;
    if Head<>Tail then PreviewKey:=Buf[Head] else PreviewKey:=0;
  end;

function KbdFlags : byte;
  var f : byte;
  begin
    Pump;
    f:=0;
    f:=HostMods;
    KbdFlags:=f;
  end;

Begin
  
  Head:=0; Tail:=0;
End.
