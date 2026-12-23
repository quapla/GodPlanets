extends SceneTree
## the suite with the real core: the built-in VPA with the planet manager's folder.  VPA64SUITE_DIR = suite folder with one game
func _init() -> void:
	_go.call_deferred()
func _go() -> void:
	var m: Node = load("res://suite/main.tscn").instantiate(); root.add_child(m)
	await create_timer(1.0).timeout
	var S: Node = root.get_node("Suite"); var g: Dictionary = S.games[0]; var p: String = S.game_path(g)
	var h := func(f): return FileAccess.get_sha256(p.path_join(f)).left(12)
	print("before PDATA ", h.call("PDATA1.DAT"), " vpa=", S.builtin("vpa"))
	var r := ["?"]
	var f := func(): r[0] = await m.do_play(g)
	f.call()
	await create_timer(6.0).timeout
	var img := root.get_texture().get_image(); if img: img.save_png(OS.get_environment("OUT") + "/suite_play.png")
	for w in root.find_children("*", "Window", true, false):
		if w is Window and w.visible: w.get_texture().get_image().save_png(OS.get_environment("OUT") + "/suite_vpa.png"); print("window ", w.title, w.size)
	for q in [true, false]:
		var e := InputEventKey.new(); e.keycode = KEY_X; e.physical_keycode = KEY_X; e.alt_pressed = true; e.pressed = q
		for w in root.find_children("*", "Window", true, false): if w.visible: w.push_input(e)
	await create_timer(4.0).timeout
	print("RESULT play ", r[0]); quit()
