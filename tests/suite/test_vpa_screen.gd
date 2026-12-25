extends SceneTree
## ui/vpa_screen.gd with a stand-in for the native class.
var fails := 0
const Fake := preload("res://tests/suite/fake_core.gd")

func ok(c: bool, what: String) -> void:
	print("  ok    " if c else "  FAIL  ", what)
	if not c:
		fails += 1

func _initialize() -> void:
	_run.call_deferred()

func frames(n: int) -> void:
	for i in n:
		await process_frame

func _run() -> void:
	var S = load("res://ui/vpa_screen.gd")
	for w in [[1920, 1080, 854], [1366, 768, 854], [1920, 1200, 768], [1024, 768, 640], [1280, 1024, 640], [3440, 1440, 1146], [5120, 1440, 1706]]:
		ok(S.logical_width(Vector2i(w[0], w[1])) == w[2], "width of the picture on %dx%d" % [w[0], w[1]])
	ok(S.window_size(Vector2i(1920, 1050), true, 854) == Vector2i(1868, 1050), "window on 1920x1080")
	ok(S.window_size(Vector2i(800, 420), true, 640) == Vector2i(640, 480), "never below 480 lines")
	ok(S.window_size(Vector2i(1920, 1050), false, 854) == Vector2i(854, 480), "/W")
	ok(S.picture_rect(Vector2(1920, 1080), 854) == Rect2(0, 0, 1920, 1080), "full screen without a border")
	ok(S.picture_rect(Vector2(1024, 768), 640) == Rect2(0, 0, 1024, 768), "4:3 without a border")
	ok(S.picture_rect(Vector2(1280, 1024), 640) == Rect2(0, 32, 1280, 960), "5:4 with a small border")
	var scr = load("res://ui/vpa_screen.tscn").instantiate()
	scr.read_switches(["1", "game", "/w", "/fi"])
	ok(not scr.big_window and scr.full_mode == 2, "switches")
	scr.full_mode = 0
	root.size = Vector2i(1280, 960)
	root.add_child(scr)
	var core = Fake.new()
	core.script_lines = "VPA64 4.1\r\nline 2\r\n"
	var res := [null]
	var heard := [""]
	scr.console_output.connect(func(t): heard[0] += t)
	var go := func(): res[0] = await scr.run(core, ["1", "g"], "/tmp", "/tmp")
	go.call()
	await frames(3)
	ok(core.factor == 2, "drawing resolution 2 for 1280x960")
	ok(scr.console.visible and scr.console.get_line(0) == "VPA64 4.1" and heard[0].contains("line 2"), "console text")
	core.graphics = true
	await frames(3)
	ok(scr.picture.visible and not scr.console.visible, "picture shown")
	ok(scr.to_logical(Vector2(640, 480)) == Vector2i(320, 240), "mouse position")
	ok(scr.to_logical(scr.from_logical(Vector2i(17, 333))) == Vector2i(17, 333), "warp and back")
	var k := InputEventKey.new()
	k.keycode = KEY_SHIFT
	k.location = KEY_LOCATION_RIGHT
	k.shift_pressed = true
	k.pressed = true
	root.push_input(k)
	k = InputEventKey.new()
	k.keycode = KEY_F3
	k.shift_pressed = true
	k.pressed = true
	root.push_input(k)
	k = k.duplicate()
	k.echo = true
	root.push_input(k)
	ok(core.mods == [1] and core.keys == [86 << 8, 86 << 8], "right Shift, Shift-F3 with repeat")
	k = InputEventKey.new()
	k.keycode = KEY_ENTER
	k.alt_pressed = true
	k.pressed = true
	root.push_input(k)
	ok(scr.is_full and core.keys.size() == 2, "Alt-Enter = full screen, no key")
	k = InputEventKey.new()
	k.keycode = KEY_F11
	k.pressed = true
	root.push_input(k)
	ok(not scr.is_full and core.keys.size() == 2, "F11 = window, no key")
	var m := InputEventMouseButton.new()
	m.position = Vector2(100, 50)
	m.button_index = MOUSE_BUTTON_LEFT
	m.pressed = true
	root.push_input(m)
	m = m.duplicate()
	m.pressed = false
	root.push_input(m)
	ok(core.mouse.slice(-2) == [[50, 25, 1], [50, 25, 0]], "left click")
	m = m.duplicate()
	m.button_index = MOUSE_BUTTON_WHEEL_UP
	m.pressed = true
	root.push_input(m)
	ok(core.wheel == [1], "wheel")
	core.warp = Vector2i(10, 20)
	await frames(2)
	ok(scr._last_pos == Vector2i(10, 20), "pointer set by the program")
	var sq: PackedVector2Array = scr.square_wave(1000, 22050)
	var ups := 0
	for i in range(1, sq.size()):
		if sq[i].x > 0 and sq[i - 1].x < 0:
			ups += 1
	ok(absi(ups - 1000) <= 1 and is_equal_approx(sq[0].x, 28.0 / 128.0), "1000 Hz square wave")
	ok(scr.square_wave(15, 4)[0] == Vector2.ZERO, "below 20 Hz silent")
	core.hz = 440
	await frames(2)
	ok(scr._player.playing, "sound runs")
	scr._close_pressed()
	ok(core.keys.back() == 3, "[X] = Ctrl-C")
	scr._started = Time.get_ticks_msec() - 10000
	core.code = 0
	core.running = false
	await frames(3)
	ok(res[0] == 0, "normal end: code 0")
	# a quick end leaves the text until a key comes
	core = Fake.new()
	core.script_lines = "ERROR: file missing"
	core.code = 1
	res[0] = null
	go = func(): res[0] = await scr.run(core, ["1", "g"], "/tmp", "/tmp")
	go.call()
	await frames(2)
	core.running = false
	await frames(5)
	ok(res[0] == null and scr.console.visible, "quick end waits")
	k = InputEventKey.new()
	k.keycode = KEY_SPACE
	k.unicode = 32
	k.pressed = true
	root.push_input(k)
	await frames(3)
	ok(res[0] == 254, "quick end: code 254")
	print("fails: ", fails)
	quit(1 if fails else 0)
