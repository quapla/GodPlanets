# GodPlanet (C) 2026 by Steffen Frey.
# This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
# If a copy of the MPL was not distributed with this file, You can obtain one at
# https://mozilla.org/MPL/2.0/.
#
# Key tables after ptccrt.pas (Free Pascal run time library, Copyright (c)
# 2010-2017 by Nikolay Nikolov, with the changes of VPA64) in "enhanced
# keyboard" mode (KeyMode = kmGO32), as unit Keyboard of VPA64 uses it.
class_name GPBiosKeys
extends RefCounted
## InputEventKey -> BIOS key code: plain key = character (code page 437),
## extended key = scan code << 8.  0 = the key gives nothing.
##
## Two steps, as in the original:
##   ptc_code()  Godot key -> PTCKEY_... (window procedure of PTC)
##   translate() PTCKEY + Alt/Ctrl/Shift + character -> BIOS code (ptccrt)

# PTCKEY_... codes (keyeventd.inc); letters and digits = their ASCII code
const P_BACKSPACE := 0x08
const P_TAB := 0x09
const P_ENTER := 0x0A
const P_CLEAR := 0x0C
const P_ESCAPE := 0x1B
const P_SPACE := 0x20
const P_PAGEUP := 0x21
const P_PAGEDOWN := 0x22
const P_END := 0x23
const P_HOME := 0x24
const P_LEFT := 0x25
const P_UP := 0x26
const P_RIGHT := 0x27
const P_DOWN := 0x28
const P_COMMA := 0x2C
const P_PERIOD := 0x2E
const P_SLASH := 0x2F
const P_SEMICOLON := 0x3B
const P_EQUALS := 0x3D
const P_OPENBRACKET := 0x5B
const P_BACKSLASH := 0x5C
const P_CLOSEBRACKET := 0x5D
const P_NUMPAD0 := 0x60
const P_NUMPAD5 := 0x65
const P_NUMPAD9 := 0x69
const P_MULTIPLY := 0x6A
const P_ADD := 0x6B
const P_SUBTRACT := 0x6D
const P_DECIMAL := 0x6E
const P_DIVIDE := 0x6F
const P_F1 := 0x70
const P_DELETE := 0x7F
const P_INSERT := 0x9B
const P_MINUS := 0xBD
const P_BACKQUOTE := 0xC0
const P_QUOTE := 0xDE
const P_LESS := 0xE2

## what unit Keyboard keeps for itself (window / full screen)
const ALT_ENTER := 28 << 8
const F11 := 133 << 8

# scan codes (the byte after #0)
const ALT_SCAN := {
	P_ESCAPE: 1, P_MINUS: 130, P_EQUALS: 131,
	0x31: 120, 0x32: 121, 0x33: 122, 0x34: 123, 0x35: 124, 0x36: 125, 0x37: 126, 0x38: 127, 0x39: 128, 0x30: 129,
	0x51: 16, 0x57: 17, 0x45: 18, 0x52: 19, 0x54: 20, 0x59: 21, 0x55: 22, 0x49: 23, 0x4F: 24, 0x50: 25,
	0x41: 30, 0x53: 31, 0x44: 32, 0x46: 33, 0x47: 34, 0x48: 35, 0x4A: 36, 0x4B: 37, 0x4C: 38,
	0x5A: 44, 0x58: 45, 0x43: 46, 0x56: 47, 0x42: 48, 0x4E: 49, 0x4D: 50,
	P_BACKQUOTE: 41, P_BACKSPACE: 14, P_TAB: 165, P_OPENBRACKET: 26, P_CLOSEBRACKET: 27, P_BACKSLASH: 43,
	P_SEMICOLON: 39, P_QUOTE: 40, P_ENTER: 28, P_COMMA: 51, P_PERIOD: 52, P_SLASH: 53,
	P_INSERT: 162, P_DELETE: 163, P_HOME: 151, P_END: 159, P_PAGEUP: 153, P_PAGEDOWN: 161,
	P_UP: 152, P_LEFT: 155, P_RIGHT: 157, P_DOWN: 160,
	P_DIVIDE: 164, P_MULTIPLY: 55, P_SUBTRACT: 74, P_ADD: 78,
}
const CTRL_SCAN := {
	0x32: 3,
	P_LEFT: 115, P_RIGHT: 116, P_HOME: 119, P_END: 117, P_PAGEUP: 132, P_PAGEDOWN: 118, P_TAB: 148,
	P_INSERT: 146, P_DELETE: 147, P_UP: 141, P_DOWN: 145,
	P_DIVIDE: 149, P_MULTIPLY: 150, P_SUBTRACT: 142, P_ADD: 144, P_CLEAR: 143, P_NUMPAD5: 143,
}
const CTRL_CHAR := {
	P_ESCAPE: 27, 0x36: 30, P_MINUS: 31, P_BACKSPACE: 127, P_OPENBRACKET: 27, P_BACKSLASH: 28,
	P_CLOSEBRACKET: 29, P_ENTER: 10,
}
# cursor block, the same with and without Shift
const NAV_SCAN := {
	P_INSERT: 82, P_DELETE: 83, P_LEFT: 75, P_UP: 72, P_RIGHT: 77, P_DOWN: 80,
	P_HOME: 71, P_END: 79, P_PAGEUP: 73, P_PAGEDOWN: 81,
}
# F1..F12: scan codes of F1 and F11 for plain, Shift, Ctrl, Alt
const F_PLAIN := [59, 133]
const F_SHIFT := [84, 135]
const F_CTRL := [94, 137]
const F_ALT := [104, 139]

const CP437_HI := "ÇüéâäàåçêëèïîìÄÅÉæÆôöòûùÿÖÜ¢£¥₧ƒáíóúñÑªº¿⌐¬½¼¡«»░▒▓│┤╡╢╖╕╣║╗╝╜╛┐└┴┬├─┼╞╟╚╔╩╦╠═╬╧╨╤╥╙╘╒╓╫╪┘┌█▄▌▐▀αßΓπΣσµτΦΘΩδ∞φε∩≡±≥≤⌠⌡÷≈°∙·√ⁿ²■\u00a0"
# more characters WideCharToMultiByte(437) accepts (best fit, only results above 127)
const CP437_FIT := {
	0x191: 0x9f, 0x1a9: 0xe4, 0x278: 0xed, 0x2c9: 0xc4, 0x2da: 0xf8, 0x391: 0xe0, 0x394: 0xeb, 0x395: 0xee,
	0x3a0: 0xe3, 0x3a4: 0xe7, 0x3b2: 0xe1, 0x3bc: 0xe6, 0x2021: 0xd8, 0x2024: 0xfa, 0x2070: 0xf8, 0x20a4: 0x9c,
	0x2126: 0xea, 0x212b: 0x8f, 0x2205: 0xed, 0x2211: 0xe4, 0x2213: 0xf1, 0x2218: 0xf8, 0x226a: 0xae,
	0x226b: 0xaf, 0x22c5: 0xfa, 0x2713: 0xfb, 0x300a: 0xae, 0x300b: 0xaf, 0x30fb: 0xfa,
}


## a typed character as VPA gets it from DOS (KeyBufAddUnicode); 0 = none
static func to_cp437(u: int) -> int:
	if u >= 32 and u <= 127:
		return u
	if u < 128:
		return 0
	var p := CP437_HI.find(String.chr(u))
	if p >= 0:
		return 128 + p
	return CP437_FIT.get(u, 0)


static func from_cp437(b: PackedByteArray) -> String:
	var parts := PackedStringArray()
	for c in b:
		parts.append(String.chr(c) if c < 128 else CP437_HI[c - 128])
	return "".join(parts)


static func _fkey(code: int, scans: Array) -> int:
	var n := code - P_F1                 # 0 = F1
	return (scans[0] + n) << 8 if n < 10 else (scans[1] + n - 10) << 8


## GetKeyEvents of ptccrt: one key press -> BIOS code, 0 = nothing
static func translate(code: int, unicode: int, alt: bool, ctrl: bool, shift: bool, numpad: bool = false) -> int:
	var is_f := code >= P_F1 and code < P_F1 + 12
	# VPA64: AltGr + key gives a character
	if alt and ctrl and unicode >= 32:
		return to_cp437(unicode)
	if alt:
		if is_f:
			return _fkey(code, F_ALT)
		if code == P_ENTER and numpad:
			return 166 << 8
		if code == 0x45 and shift:           # VPA64 4.1.84: Alt-Shift-E
			return 240 << 8
		return ALT_SCAN.get(code, 0) << 8
	if ctrl:
		if is_f:
			return _fkey(code, F_CTRL)
		if code >= 0x41 and code <= 0x5A:
			return code - 0x40
		if CTRL_CHAR.has(code):
			return CTRL_CHAR[code]
		return CTRL_SCAN.get(code, 0) << 8
	# without Alt and Ctrl
	if is_f:
		return _fkey(code, F_SHIFT if shift else F_PLAIN)
	if NAV_SCAN.has(code):
		return NAV_SCAN[code] << 8
	match code:
		P_ESCAPE:
			return 27
		P_BACKSPACE:
			return 8
		P_ENTER:
			return 13
		P_TAB:
			return 15 << 8 if shift else 9
	if not shift:
		if code == P_CLEAR:
			return 76 << 8
		# VPA64 4.0.26: the keys of the numeric keypad, should they arrive without a character
		if unicode == 0:
			if code >= P_NUMPAD0 and code <= P_NUMPAD9:
				return 48 + code - P_NUMPAD0
			match code:
				P_DECIMAL: return 46
				P_DIVIDE: return 47
				P_MULTIPLY: return 42
				P_SUBTRACT: return 45
				P_ADD: return 43
	return to_cp437(unicode)


# keys of the numeric keypad with Num Lock off
const _KP_NAV := {
	KEY_KP_0: P_INSERT, KEY_KP_1: P_END, KEY_KP_2: P_DOWN, KEY_KP_3: P_PAGEDOWN, KEY_KP_4: P_LEFT,
	KEY_KP_5: P_CLEAR, KEY_KP_6: P_RIGHT, KEY_KP_7: P_HOME, KEY_KP_8: P_UP, KEY_KP_9: P_PAGEUP,
	KEY_KP_PERIOD: P_DELETE,
}
const _KEYS := {
	KEY_BACKSPACE: P_BACKSPACE, KEY_TAB: P_TAB, KEY_BACKTAB: P_TAB, KEY_ENTER: P_ENTER, KEY_KP_ENTER: P_ENTER,
	KEY_CLEAR: P_CLEAR, KEY_ESCAPE: P_ESCAPE, KEY_SPACE: P_SPACE, KEY_PAGEUP: P_PAGEUP, KEY_PAGEDOWN: P_PAGEDOWN,
	KEY_END: P_END, KEY_HOME: P_HOME, KEY_LEFT: P_LEFT, KEY_UP: P_UP, KEY_RIGHT: P_RIGHT, KEY_DOWN: P_DOWN,
	KEY_INSERT: P_INSERT, KEY_DELETE: P_DELETE,
	KEY_KP_MULTIPLY: P_MULTIPLY, KEY_KP_DIVIDE: P_DIVIDE, KEY_KP_SUBTRACT: P_SUBTRACT, KEY_KP_ADD: P_ADD,
	KEY_KP_PERIOD: P_DECIMAL,
	KEY_COMMA: P_COMMA, KEY_PERIOD: P_PERIOD, KEY_MINUS: P_MINUS,
	KEY_SLASH: P_SLASH, KEY_SEMICOLON: P_SEMICOLON, KEY_EQUAL: P_EQUALS, KEY_BRACKETLEFT: P_OPENBRACKET,
	KEY_BACKSLASH: P_BACKSLASH, KEY_BRACKETRIGHT: P_CLOSEBRACKET, KEY_QUOTELEFT: P_BACKQUOTE, KEY_APOSTROPHE: P_QUOTE,
	# German keyboard (X11 names the key by its character, Windows by its
	# VK_OEM number - the PTC codes are those of the VK_OEM numbers)
	0xDC: P_SEMICOLON, 0xFC: P_SEMICOLON,        # ü = VK_OEM_1
	0xD6: P_BACKQUOTE, 0xF6: P_BACKQUOTE,        # ö = VK_OEM_3
	0xC4: P_QUOTE, 0xE4: P_QUOTE,                # ä = VK_OEM_7
	0xDF: P_OPENBRACKET,                         # ß = VK_OEM_4
	0xB4: P_CLOSEBRACKET,                        # ´ = VK_OEM_6
	KEY_PLUS: P_EQUALS,                          # + = VK_OEM_PLUS
	KEY_NUMBERSIGN: P_SLASH,                     # # = VK_OEM_2
	KEY_ASCIICIRCUM: P_BACKSLASH,                # ^ = VK_OEM_5
	KEY_LESS: P_LESS, KEY_GREATER: P_LESS,       # < = VK_OEM_102
}


## the PTC key code of a Godot key (0 = not known: only its character counts)
static func ptc_code(keycode: int, unicode: int = 0, is_windows: bool = false) -> int:
	if keycode >= KEY_F1 and keycode <= KEY_F12:
		return P_F1 + keycode - KEY_F1
	if (keycode >= KEY_0 and keycode <= KEY_9) or (keycode >= KEY_A and keycode <= KEY_Z):
		return keycode
	# Windows reports the cursor keys of the keypad as such when Num Lock is
	# off; X11 reports the keypad key without a character
	if not is_windows and unicode == 0 and _KP_NAV.has(keycode):
		return _KP_NAV[keycode]
	if keycode >= KEY_KP_0 and keycode <= KEY_KP_9:
		return P_NUMPAD0 + keycode - KEY_KP_0
	return _KEYS.get(keycode, 0)


static func from_event(ev: InputEventKey) -> int:
	if not ev.pressed:
		return 0
	var u := ev.unicode
	return translate(ptc_code(ev.keycode, u, OS.get_name() == "Windows"), u, ev.alt_pressed, ev.ctrl_pressed,
			ev.shift_pressed, ev.keycode == KEY_KP_ENTER)
