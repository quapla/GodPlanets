# GodPlanet (C) 2026 by Steffen Frey.
# This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
# If a copy of the MPL was not distributed with this file, You can obtain one at
# https://mozilla.org/MPL/2.0/.
class_name GPTextConsole
extends Control
## The console window of a program: 80 x 25 characters, code page 437.
## write_bytes() takes the output as the program wrote it (CR, LF, tab,
## backspace, form feed = clear); old lines scroll out at the top.

const COLS := 80
const ROWS := 25
const FG := Color("#c0c0c0")
## the picture characters of the codes below 32, as DOS shows them
const LOW := " ☺☻♥♦♣♠•◘○◙♂♀♪♫☼►◄↕‼¶§▬↨↑↓→←∟↔▲▼"

var rows: Array[PackedByteArray] = []
var cx := 0
var cy := 0
var _font: SystemFont


func _init() -> void:
	mouse_filter = Control.MOUSE_FILTER_IGNORE
	_font = SystemFont.new()
	_font.font_names = PackedStringArray(["Consolas", "Lucida Console", "DejaVu Sans Mono", "Liberation Mono", "monospace"])
	clear()


func clear() -> void:
	rows.clear()
	for i in ROWS:
		rows.append(_empty())
	cx = 0
	cy = 0
	queue_redraw()


func _empty() -> PackedByteArray:
	var r := PackedByteArray()
	r.resize(COLS)
	r.fill(32)
	return r


func _newline() -> void:
	cy += 1
	if cy >= ROWS:
		rows.remove_at(0)
		rows.append(_empty())
		cy = ROWS - 1


func write_bytes(b: PackedByteArray) -> void:
	for c in b:
		match c:
			13:
				cx = 0
			10:
				cx = 0
				_newline()
			8:
				cx = maxi(cx - 1, 0)
			9:
				cx = mini((cx / 8 + 1) * 8, COLS - 1)
			12:
				clear()
			7, 0:
				pass
			_:
				if cx >= COLS:
					cx = 0
					_newline()
				rows[cy][cx] = c
				cx += 1
	queue_redraw()


func write_text(s: String) -> void:
	var b := PackedByteArray()
	for i in s.length():
		var c := s.unicode_at(i)
		var k := c if c < 128 else GPBiosKeys.to_cp437(c)
		b.append(k if k > 0 else 63)
	write_bytes(b)


func get_line(i: int) -> String:
	return GPBiosKeys.from_cp437(rows[i]).strip_edges(false, true)


func _draw() -> void:
	draw_rect(Rect2(Vector2.ZERO, size), Color.BLACK)
	var cw := size.x / COLS
	var ch := size.y / ROWS
	var fs := maxi(6, int(ch * 0.82))
	while fs > 6 and _font.get_string_size("M", HORIZONTAL_ALIGNMENT_LEFT, -1, fs).x > cw:
		fs -= 1
	var base := (ch + _font.get_ascent(fs) - _font.get_descent(fs)) / 2.0
	for y in ROWS:
		for x in COLS:
			var c := rows[y][x]
			if c != 32:
				draw_char(_font, Vector2(x * cw, y * ch + base), LOW[c] if c < 32 else (String.chr(c) if c < 128 else GPBiosKeys.CP437_HI[c - 128]), fs, FG)
	draw_rect(Rect2(minf(cx, COLS - 1) * cw, (cy + 0.88) * ch, cw, ch * 0.1), FG)
