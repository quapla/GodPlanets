# GodPlanet (C) 2026 by Steffen Frey.
# This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
# If a copy of the MPL was not distributed with this file, You can obtain one at
# https://mozilla.org/MPL/2.0/.
class_name GPVpaScreen
extends Control
## The window of VPA64 (portwin.pas, keyboard.pas, mouse.pas, pcspk.pas): shows
## the picture of GodPlanetCore and hands over keys, mouse and sound.  While
## the program is not in graphics mode its console (80 x 25) shows instead.
##
##   var code: int = await screen.run(core, args, cwd, exe_dir)
##
## open_window() puts the screen into a window of its own, as VPA64 had one.

signal finished(code: int)
signal console_output(text: String)      ## what the program wrote into its console

const QUICK_END := 254                    ## as Runner.QUICK_END
const QUICK_MS := 6000
const W := 640                            ## the narrowest picture (4:3)
const W_MAX := 1720
const H := 480

# pcspk.pas
const SPK_RATE := 22050
const SPK_VOLUME := 28.0 / 128.0
const SPK_IDLE_S := 2.0

var core: Object = null
var full_mode := 0                        ## 0 = off, else full screen (/FS, /FI and /FF are the same today)
var lw := W                               ## width of the picture in dots: as wide as the screen, the height is always 480
var big_window := true                    ## false = /W
var is_full := false
var show_serial := -1
var picture: TextureRect
var console: GPTextConsole

var no_wait := false                      ## do not wait for a key after a quick end (/B from a batch file)

var _host: Window = null
var _started := 0
var _active := false
var _was_graphics := false
var _wait_key := false
var _result := 0
var _buttons := 0
var _mods := 0
var _last_pos := Vector2i(W / 2, H / 2)
var _saved_rect := Rect2i()
var _saved_low := false
var _player: AudioStreamPlayer
var _phase := 0.0
var _spk_idle := 0.0


func _init() -> void:
	set_anchors_preset(Control.PRESET_FULL_RECT)
	var bg := ColorRect.new()
	bg.color = Color.BLACK
	bg.set_anchors_preset(Control.PRESET_FULL_RECT)
	bg.mouse_filter = Control.MOUSE_FILTER_IGNORE
	add_child(bg)
	picture = TextureRect.new()
	picture.expand_mode = TextureRect.EXPAND_IGNORE_SIZE
	picture.stretch_mode = TextureRect.STRETCH_SCALE
	picture.mouse_filter = Control.MOUSE_FILTER_IGNORE
	picture.visible = false
	add_child(picture)
	console = GPTextConsole.new()
	add_child(console)
	_player = AudioStreamPlayer.new()
	var gen := AudioStreamGenerator.new()
	gen.mix_rate = SPK_RATE
	gen.buffer_length = 0.05
	_player.stream = gen
	add_child(_player)
	resized.connect(_layout)


func _notification(what: int) -> void:
	if what == NOTIFICATION_WM_WINDOW_FOCUS_OUT or what == NOTIFICATION_APPLICATION_FOCUS_OUT:
		_set_mods(0)
		if _buttons != 0:
			_buttons = 0
			_push_mouse(_last_pos)
	elif what == NOTIFICATION_EXIT_TREE:
		if _active and core != null and core.is_running():
			core.stop()
		if _active:
			OS.low_processor_usage_mode = _saved_low


# ---------------------------------------------------------------- window

## the switches of VPA64 that concern the window (vpainit.pas)
func read_switches(args: Array) -> void:
	for i in range(1, args.size()):
		var p := str(args[i]).to_upper()
		if p == "" or p[0] != "/" or p.length() < 2:
			continue
		if p[1] == "W":
			big_window = false
		elif p[1] == "F" and p.length() >= 3:
			full_mode = {"S": 1, "I": 2, "F": 3}.get(p[2], full_mode)


## the width in dots that fills a screen; the height is always 480
static func logical_width(screen: Vector2i) -> int:
	if screen.x <= 0 or screen.y <= 0:
		return W
	return clampi(roundi(float(H) * screen.x / screen.y / 2.0) * 2, W, W_MAX)


## the largest window with the shape of the picture
static func window_size(avail: Vector2i, big: bool, width: int) -> Vector2i:
	if not big:
		return Vector2i(width, H)
	var s := picture_rect(Vector2(avail), width).size
	return Vector2i(s) if s.y >= H else Vector2i(width, H)


## where the picture lies in an area: as large as possible, without a border where only a rounding is missing
static func picture_rect(area: Vector2, width: int) -> Rect2:
	var s := Vector2(floorf(area.y * width / H), area.y)
	if s.x > area.x:
		s = Vector2(area.x, floorf(area.x * H / width))
	if s.x > area.x * 0.99 and s.y > area.y * 0.99:
		s = area
	return Rect2(((area - s) / 2.0).floor(), s)


func _screen_size() -> Vector2i:
	if not is_inside_tree():
		return Vector2i(W, H)
	return DisplayServer.screen_get_size(get_window().current_screen)


## a window of its own for this screen; parent = node of the suite's window
func open_window(parent: Node, title: String = "VPA64") -> Window:
	if Suite.mobile():
		return _open_mobile(parent)
	_host = Window.new()
	_host.title = title
	_host.visible = false
	_host.force_native = DisplayServer.has_feature(DisplayServer.FEATURE_SUBWINDOWS)
	_host.min_size = Vector2i(320, 240)
	var scr := parent.get_window().current_screen
	var wa := DisplayServer.screen_get_usable_rect(scr)
	var frame := DisplayServer.window_get_size_with_decorations() - DisplayServer.window_get_size()
	if frame.x < 0 or frame.y < 0 or parent.get_window().mode != Window.MODE_WINDOWED:
		frame = Vector2i(0, 32)
	lw = logical_width(DisplayServer.screen_get_size(scr))
	var sz := window_size(wa.size - frame, big_window, lw)
	_host.size = sz
	_host.position = wa.position + (wa.size - sz) / 2 + Vector2i(0, frame.y / 2)
	_host.close_requested.connect(_close_pressed)
	_host.add_child(self)
	parent.add_child(_host)
	_host.show()
	_host.grab_focus()
	return _host


## phone: no second window - the screen lies over the suite, dot for dot, beside the camera hole
var _layer: CanvasLayer = null
var _root_scale := 1.0
var _leave: Label = null			## phone: "X" = Alt-X, the way out of VPA without a keyboard

func _open_mobile(parent: Node) -> Window:
	var root := parent.get_tree().root
	_root_scale = root.content_scale_factor
	root.content_scale_factor = 1.0
	_layer = CanvasLayer.new()
	_layer.layer = 50
	root.add_child(_layer)
	var black := ColorRect.new()
	black.color = Color.BLACK
	black.set_anchors_preset(Control.PRESET_FULL_RECT)
	_layer.add_child(black)
	_layer.add_child(self)
	_leave = Label.new()
	_leave.text = "X"
	_leave.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	_leave.vertical_alignment = VERTICAL_ALIGNMENT_CENTER
	var box := StyleBoxFlat.new()
	box.bg_color = Color(0.45, 0.1, 0.1, 0.85)
	box.set_corner_radius_all(8)
	_leave.add_theme_stylebox_override("normal", box)
	_layer.add_child(_leave)
	root.size_changed.connect(_mobile_area)
	_mobile_area()
	lw = logical_width(Vector2i(size))
	return root


func _mobile_area() -> void:
	set_anchors_preset(Control.PRESET_TOP_LEFT)
	var all := Vector2(get_tree().root.size)
	var r := Rect2(DisplayServer.get_display_safe_area()) if OS.get_name() == "Android" else Rect2()
	if r.size.x < all.x / 2.0 or r.size.y < all.y / 2.0:
		r = Rect2(Vector2.ZERO, all)
	position = r.position
	size = r.size
	# beside the camera hole when there is room, else in the upper left corner of the map
	var b := roundf(all.y / 13.0)
	var left := r.position.x >= b
	var right := not left and all.x - r.end.x >= b
	_leave.size = Vector2(b, b)
	_leave.position = Vector2((r.position.x - b) / 2.0 if left else (r.end.x + all.x - b) / 2.0 if right else r.position.x + b * 0.2, r.position.y + b * (1.0 if left or right else 0.2))
	_leave.add_theme_font_size_override("font_size", int(b * 0.6))
	_leave.modulate.a = 1.0 if left or right else 0.6


func close_window() -> void:
	if _layer != null:
		var root := get_tree().root
		root.size_changed.disconnect(_mobile_area)
		root.content_scale_factor = _root_scale
		DisplayServer.virtual_keyboard_hide()
		_layer.queue_free()
		_layer = null
		_leave = null
		return
	if _host != null:
		_host.queue_free()
		_host = null


## the [X] of the window is Ctrl-C, as in ptccrt
func _close_pressed() -> void:
	if _wait_key:
		_wait_key = false
	elif _active and core != null and core.is_running():
		core.push_key(3)


func toggle_full_screen() -> void:
	set_full(not is_full)


func set_full(on: bool) -> void:
	if on == is_full or _layer != null:
		return
	is_full = on
	if on and full_mode == 0:
		full_mode = 1
	var w := _host if _host != null else get_window()
	if w != null and DisplayServer.get_name() != "headless":
		if on:
			_saved_rect = Rect2i(w.position, w.size)
			w.mode = Window.MODE_FULLSCREEN
		else:
			w.mode = Window.MODE_WINDOWED
			w.size = _saved_rect.size
			w.position = _saved_rect.position
	_layout()
	# the window reports the pointer at a new place: put it back where VPA has it
	if is_inside_tree():
		get_tree().create_timer(0.2).timeout.connect(func():
			if _active and _was_graphics:
				_warp(_last_pos))


func _layout() -> void:
	var r := picture_rect(size, lw)
	picture.position = r.position
	picture.size = r.size
	console.position = r.position
	console.size = r.size
	_set_filter()
	console.queue_redraw()


func _set_filter() -> void:
	var tw := float(picture.texture.get_width()) if picture.texture != null else float(lw)
	var th := float(picture.texture.get_height()) if picture.texture != null else float(H)
	var fx := picture.size.x / tw
	var fy := picture.size.y / th
	var whole := is_equal_approx(fx, roundf(fx)) and is_equal_approx(fy, roundf(fy)) and fx >= 1.0
	picture.texture_filter = CanvasItem.TEXTURE_FILTER_NEAREST if whole else CanvasItem.TEXTURE_FILTER_LINEAR


## the drawing resolution (1..4) that suits the place the picture will have
func best_scale() -> int:
	var area := size
	if full_mode != 0 and is_inside_tree() and _layer == null:
		area = Vector2(_screen_size())
	var r := picture_rect(area, lw)
	return clampi(ceili(r.size.y / H - 0.01), 1, 4)


# ---------------------------------------------------------------- running

func run(p_core: Object, args: Array, cwd: String, exe_dir: String, program: String = "vpa") -> int:
	core = p_core
	core.set_width(lw)
	core.set_scale(best_scale())
	if not core.start(program, PackedStringArray(args), cwd, exe_dir):
		return -1
	_started = Time.get_ticks_msec()
	_active = true
	_was_graphics = false
	_saved_low = OS.low_processor_usage_mode
	OS.low_processor_usage_mode = false
	_layout()
	var code: int = await finished
	return code


func _process(delta: float) -> void:
	if not _active or core == null:
		return
	if _wait_key:
		return
	var running: bool = core.is_running()
	_pump_output()
	var g: bool = running and core.in_graphics()
	if g != _was_graphics:
		_was_graphics = g
		if g and full_mode != 0:
			set_full(true)
		elif not g:
			set_full(false)
		picture.visible = g
		console.visible = not g
	if g:
		_show_frame()
		var w: Vector2i = core.take_mouse_warp()
		if w != Vector2i(-1, -1):
			_warp(w)
	_sound(core.sound_hz() if running else 0, delta)
	if not running:
		_ended()


func _pump_output() -> void:
	var b: PackedByteArray = core.take_output()
	if b.size() > 0:
		console.write_bytes(b)
		console_output.emit(GPBiosKeys.from_cp437(b))


func _show_frame() -> void:
	var s: int = core.frame_serial()
	if s == show_serial:
		return
	var sz: Vector2i = core.frame_size()
	var data: PackedByteArray = core.frame_rgba()
	if sz.x <= 0 or data.size() != sz.x * sz.y * 4:
		return
	show_serial = s
	var img := Image.create_from_data(sz.x, sz.y, false, Image.FORMAT_RGBA8, data)
	var t := picture.texture as ImageTexture
	if t != null and Vector2i(t.get_size()) == sz:
		t.update(img)
	else:
		picture.texture = ImageTexture.create_from_image(img)
		_set_filter()


## as the batch file of Runner: a program that ends within a few seconds leaves
## its message on the screen until a key is pressed (code QUICK_END)
func _ended() -> void:
	_pump_output()
	_result = core.exit_code()
	_player.stop()
	if Time.get_ticks_msec() - _started < QUICK_MS and not no_wait:
		console.write_text("\r\nvpa64: %d\r\n%s\r\n" % [_result, L.t("Drücken Sie eine beliebige Taste . . .", "Press any key to continue . . .")])
		_result = QUICK_END
		_wait_key = true
		while _wait_key and is_inside_tree():
			await get_tree().process_frame
	_active = false
	OS.low_processor_usage_mode = _saved_low
	finished.emit(_result)


# ---------------------------------------------------------------- input

func _input(ev: InputEvent) -> void:
	if not _active or core == null:
		return
	if _layer != null and _touch(ev):
		get_viewport().set_input_as_handled()
		return
	if ev is InputEventWithModifiers:
		_track_mods(ev)
	if ev is InputEventKey:
		get_viewport().set_input_as_handled()
		if _wait_key:
			if ev.pressed and not ev.echo:
				_wait_key = false
			return
		_push_vk(ev)
		var k := GPBiosKeys.from_event(ev)
		if k == GPBiosKeys.ALT_ENTER or k == GPBiosKeys.F11:
			if not ev.echo and _was_graphics:
				toggle_full_screen()
		elif k != 0:
			core.push_key(k)
	elif ev is InputEventMouseButton:
		get_viewport().set_input_as_handled()
		if _wait_key:
			_wait_key = _leave == null or not ev.pressed		# phone: a tap is a key
			return
		if _leave != null and ev.pressed and ev.button_index == MOUSE_BUTTON_LEFT and _leave.get_global_rect().has_point(ev.position):
			core.push_key(45 << 8)
			return
		var bit := 0
		match ev.button_index:
			MOUSE_BUTTON_LEFT: bit = 1
			MOUSE_BUTTON_RIGHT: bit = 2
			MOUSE_BUTTON_MIDDLE: bit = 4
			MOUSE_BUTTON_WHEEL_UP:
				if ev.pressed:
					core.push_wheel(1)
			MOUSE_BUTTON_WHEEL_DOWN:
				if ev.pressed:
					core.push_wheel(-1)
		if bit != 0:
			_buttons = (_buttons | bit) if ev.pressed else (_buttons & ~bit)
			_push_mouse(to_logical(ev.position - position if _layer != null else ev.position))
	elif ev is InputEventMouseMotion:
		_push_mouse(to_logical(ev.position - position if _layer != null else ev.position))


## touch: long press = right button (project setting), two fingers = wheel, three fingers = keyboard on the screen
var _pan := 0.0

func _touch(ev: InputEvent) -> bool:
	if ev is InputEventMagnifyGesture or ev is InputEventPanGesture:
		_pan += (ev.factor - 1.0) * 8.0 if ev is InputEventMagnifyGesture else -ev.delta.y / 4.0
		while absf(_pan) >= 1.0:
			core.push_wheel(1 if _pan > 0 else -1)
			_pan -= signf(_pan)
		return true
	if ev is InputEventScreenTouch and ev.index == 2 and ev.pressed:
		if DisplayServer.virtual_keyboard_get_height() > 0:
			DisplayServer.virtual_keyboard_hide()
		else:
			DisplayServer.virtual_keyboard_show("")
		return true
	return ev is InputEventScreenTouch or ev is InputEventScreenDrag


## the keys vpa2.pas asks Windows for directly (Ctrl-J and Ctrl-H look like Ctrl-Enter and Backspace)
func _push_vk(ev: InputEventKey) -> void:
	if not core.has_method("push_vk"):
		return
	var c: int = ev.keycode
	var vk := 13 if c == KEY_ENTER or c == KEY_KP_ENTER else 8 if c == KEY_BACKSPACE else c if c >= KEY_A and c <= KEY_Z else 0
	if vk != 0:
		core.push_vk(vk, ev.pressed)


## KbdFlags: 1 = right Shift, 2 = left Shift, 4 = Ctrl, 8 = Alt
func _track_mods(ev: InputEventWithModifiers) -> void:
	var m := 0
	var own := 0
	if ev is InputEventKey:
		own = {KEY_SHIFT: 1, KEY_CTRL: 4, KEY_ALT: 8}.get(ev.keycode, 0)
	if own == 1:
		var side := 1 if ev.location == KEY_LOCATION_RIGHT else 2
		m = (_mods & 3) | side if ev.pressed else (_mods & 3) & ~side
	elif ev.shift_pressed:
		m = _mods & 3 if _mods & 3 else 2
	if (ev.pressed if own == 4 else ev.ctrl_pressed):
		m |= 4
	if (ev.pressed if own == 8 else ev.alt_pressed):
		m |= 8
	_set_mods(m)


func _set_mods(m: int) -> void:
	if m != _mods:
		_mods = m
		if core != null and _active:
			core.set_mods(m)


## place in the window -> dot of the picture
func to_logical(p: Vector2) -> Vector2i:
	var r := Rect2(picture.position, picture.size)
	if r.size.x < 1 or r.size.y < 1:
		return _last_pos
	var q := (p - r.position) / r.size * Vector2(lw, H)
	return Vector2i(clampi(floori(q.x), 0, lw - 1), clampi(floori(q.y), 0, H - 1))


## the middle of a logical dot in the window
func from_logical(p: Vector2i) -> Vector2:
	return picture.position + (Vector2(p) + Vector2(0.5, 0.5)) * picture.size / Vector2(lw, H)


func _push_mouse(p: Vector2i) -> void:
	_last_pos = p
	if core != null and _active and _was_graphics:
		core.push_mouse(p.x, p.y, _buttons)


func _warp(p: Vector2i) -> void:
	_last_pos = p
	var w := get_window()
	if w != null and w.has_focus() and _layer == null:
		Input.warp_mouse(from_logical(p))


# ---------------------------------------------------------------- PC speaker

func _sound(hz: int, delta: float) -> void:
	if hz > 0:
		_spk_idle = 0.0
		if not _player.playing:
			_player.play()
			_phase = 0.0
	elif _player.playing:
		_spk_idle += delta
		if _spk_idle > SPK_IDLE_S:
			_player.stop()
	if not _player.playing:
		return
	var pb := _player.get_stream_playback() as AudioStreamGeneratorPlayback
	if pb != null:
		pb.push_buffer(square_wave(hz, pb.get_frames_available()))


## the square wave of SpkThread; the phase runs on from piece to piece
func square_wave(hz: int, n: int) -> PackedVector2Array:
	var out := PackedVector2Array()
	out.resize(n)
	if hz < 20 or hz > 10000:
		return out
	var step := float(hz) / SPK_RATE
	for i in n:
		var v := SPK_VOLUME if _phase < 0.5 else -SPK_VOLUME
		out[i] = Vector2(v, v)
		_phase += step
		if _phase >= 1.0:
			_phase -= 1.0
	return out
