extends SceneTree
## GodPlanet: the real core inside Godot. godot --path . -s tests/godot_vpa.gd -- WORKDIR OUTDIR
func _init() -> void:
	_go.call_deferred()
func _key(code: int, alt := false) -> void:
	for p in [true, false]:
		var e := InputEventKey.new(); e.keycode = code; e.physical_keycode = code; e.pressed = p; e.alt_pressed = alt
		if p and code < 128 and not alt: e.unicode = code + (32 if code >= 65 and code <= 90 else 0)
		Input.parse_input_event(e)
	await create_timer(0.7).timeout
func _click(scr: Control, x: int, y: int) -> void:
	for p in [true, false]:
		var e := InputEventMouseButton.new(); e.button_index = 1; e.pressed = p; e.position = scr.from_logical(Vector2i(x, y)); e.button_mask = 1 if p else 0
		Input.parse_input_event(e); await create_timer(0.25).timeout
	await create_timer(0.7).timeout
func _shot(f: String) -> void:
	await RenderingServer.frame_post_draw
	root.get_texture().get_image().save_png(f)
func _go() -> void:
	var a := OS.get_cmdline_user_args(); var w: String = a[0]; var o: String = a[1]
	root.size = Vector2i(1440, 1080)
	var core: Object = ClassDB.instantiate("GodPlanetCore")
	var scr: Control = load("res://ui/vpa_screen.gd").new(); root.add_child(scr)
	await process_frame
	var res := [-99]
	var f := func(): res[0] = await scr.run(core, ["1", "spiel", "/B"], w, w)
	f.call()
	while core.is_running(): await process_frame
	await create_timer(0.5).timeout; await _key(KEY_SPACE)
	var g := func(): res[0] = await scr.run(core, ["1", "spiel"], w, w)
	g.call()
	var t := 0
	while not core.in_graphics() and t < 400: await create_timer(0.05).timeout; t += 1
	await create_timer(2.0).timeout
	await _shot(o + "/g1_start.png")
	await _click(scr, 399, 247); await _shot(o + "/g2_planet.png")
	await _key(KEY_B); await _shot(o + "/g3_base.png")
	await _key(KEY_ESCAPE); await _key(KEY_F10); await _shot(o + "/g4_score.png"); await _key(KEY_ESCAPE)
	await _key(KEY_X, true)
	t = 0
	while core.is_running() and t < 200: await create_timer(0.05).timeout; t += 1
	print("RESULT running=", core.is_running(), " exit=", core.exit_code(), " serial=", core.frame_serial())
	quit(0 if not core.is_running() else 1)
