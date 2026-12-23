extends SceneTree
## ui/bios_keys.gd against ptccrt.pas: ptccrt_expected.json is read out of the
## case tables of the original (KeyMode kmGO32) by extract_ptccrt.py.
var fails := 0
var checks := 0

func eq(a: Variant, b: Variant, what: String) -> void:
	checks += 1
	if a != b:
		fails += 1
		print("  FAIL  %s: %s, expected %s" % [what, a, b])

func key(code: int, uni: int = 0, mods: String = "", loc: int = 0) -> int:
	var e := InputEventKey.new()
	e.keycode = code as Key
	e.unicode = uni
	e.pressed = true
	e.alt_pressed = mods.contains("A")
	e.ctrl_pressed = mods.contains("C")
	e.shift_pressed = mods.contains("S")
	return GPBiosKeys.from_event(e)

func _initialize() -> void:
	var exp: Dictionary = JSON.parse_string(FileAccess.get_file_as_string("res://tests/suite/ptccrt_expected.json"))
	for mode in ["alt", "ctrl", "shift", "plain"]:
		var t: Dictionary = exp[mode]
		# every PTC code there is, also those without an entry
		for code in range(0, 0x119):
			var want := 0
			if t.has(str(code)):
				want = maxi(int(t[str(code)]), 0)
			elif mode == "plain":
				want = -1                    # characters: below
			var got := GPBiosKeys.translate(code, -1, mode == "alt", mode == "ctrl", mode == "shift")
			eq(got, maxi(want, 0), "%s PTC %02X" % [mode, code])
	eq(GPBiosKeys.translate(10, -1, true, false, false, true), 166 << 8, "Alt keypad Enter")
	eq(GPBiosKeys.translate(0x45, -1, true, false, true), 0xF000, "Alt-Shift-E")
	# Godot events
	eq(key(KEY_A, 97), 97, "a")
	eq(key(KEY_A, 65, "S"), 65, "A")
	eq(key(KEY_A, 0, "C"), 1, "Ctrl-A")
	eq(key(KEY_A, 97, "A"), 30 << 8, "Alt-A")
	eq(key(KEY_F1), 59 << 8, "F1")
	eq(key(KEY_F11), GPBiosKeys.F11, "F11")
	eq(key(KEY_F11, 0, "S"), 135 << 8, "Shift-F11 stays a key")
	eq(key(KEY_ENTER, 0, "A"), GPBiosKeys.ALT_ENTER, "Alt-Enter")
	eq(key(KEY_KP_ENTER, 0, "A"), 166 << 8, "Alt keypad Enter")
	eq(key(KEY_KP_ENTER), 13, "keypad Enter")
	eq(key(KEY_BACKTAB, 0, "S"), 15 << 8, "Shift-Tab")
	eq(key(KEY_Q, 64, "AC"), 64, "AltGr-Q = @")
	eq(key(KEY_KP_7, 55), 55, "keypad 7, Num Lock on")
	eq(key(KEY_KP_ADD, 43), 43, "keypad +")
	eq(key(KEY_KP_MULTIPLY), 42, "keypad * without a character")
	eq(key(KEY_KP_5), (76 << 8) if OS.get_name() != "Windows" else 53, "keypad 5, Num Lock off")
	eq(key(KEY_KP_7), (71 << 8) if OS.get_name() != "Windows" else 55, "keypad 7, Num Lock off")
	eq(key(KEY_SHIFT, 0, "S"), 0, "Shift alone")
	eq(key(KEY_NONE, 0x20AC), 0, "Euro sign has no place in code page 437")
	var um := {0xE4: 132, 0xF6: 148, 0xFC: 129, 0xC4: 142, 0xD6: 153, 0xDC: 154, 0xDF: 225}
	for u in um:
		eq(key(u if u == 0xDF else String.chr(u).to_upper().unicode_at(0), u), um[u], String.chr(u))
	eq(key(0xDC, 0xFC, "A"), 39 << 8, "Alt-ü = VK_OEM_1")
	eq(key(0xD6, 0xF6, "A"), 41 << 8, "Alt-ö = VK_OEM_3")
	eq(key(0xC4, 0xE4, "A"), 40 << 8, "Alt-ä = VK_OEM_7")
	var e := InputEventKey.new()
	e.keycode = KEY_A
	e.unicode = 97
	eq(GPBiosKeys.from_event(e), 0, "release gives nothing")
	e.pressed = true
	e.echo = true
	eq(GPBiosKeys.from_event(e), 97, "auto repeat")
	for i in range(128, 256):
		eq(GPBiosKeys.to_cp437(GPBiosKeys.from_cp437(PackedByteArray([i])).unicode_at(0)), i, "cp437 %d" % i)
	print("checks: ", checks, "  fails: ", fails)
	quit(1 if fails else 0)
