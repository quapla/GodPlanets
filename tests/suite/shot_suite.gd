extends SceneTree
## Screenshots of the suite with the folder of make_fixture.py:
##   VPA64SUITE_DIR=<folder>/ xvfb-run -s "-screen 0 1920x1080x24" godot --path . --rendering-driver opengl3 --script res://tests/suite/shot_suite.gd -- <output folder>
const Fake := preload("res://tests/suite/fake_core.gd")
var out := "/tmp"

func _initialize() -> void:
	_run.call_deferred()

func shot(name: String) -> void:
	OS.low_processor_usage_mode = false
	for i in 20:
		await process_frame
	OS.execute("import", ["-window", "root", out.path_join(name + ".png")])
	print("saved ", name)

func close_dialogs(main: Node) -> void:
	for c in main.get_children():
		if c is Window:
			c.hide()
			c.queue_free()

func _run() -> void:
	if OS.get_cmdline_user_args().size() > 0:
		out = OS.get_cmdline_user_args()[0]
	var main = load("res://suite/main.tscn").instantiate()
	root.size = Vector2i(1500, 900)
	root.position = Vector2i(100, 60)
	root.add_child(main)
	var suite = root.get_node("Suite")
	await shot("suite_main")
	main._text_dialog("Statistics", main.statistics_text())
	await shot("suite_statistics")
	close_dialogs(main)
	main._check_setup()
	await shot("suite_check")
	close_dialogs(main)
	main._about_dialog()
	await shot("suite_about")
	close_dialogs(main)
	main._remove_dialog(suite.games[1])
	await shot("suite_remove")
	close_dialogs(main)
	main._open_settings(suite.ini_path(), "VPA64SUITE.INI.cat", "")
	await shot("suite_settings")
	main._close_overlay()
	main._open_guide()
	await shot("suite_guide")
	main._close_overlay()
	var B = load("res://suite/scripts/builtin.gd")
	var core = Fake.new()
	core.script_lines = "VPA64 console\r\nUnpack (y/n)? "
	B.core_factory = func(): return core
	suite.vpa_options = "/W"
	main.do_play(suite.games[0])
	await shot("vpa_console")
	core.graphics = true
	await shot("vpa_window")
	core.warp = Vector2i(320, 240)
	for i in 5:
		await process_frame
	print("mouse after warp: ", core.mouse)
	main.vpa_screen._started -= 10000
	core.running = false
	for i in 5:
		await process_frame
	B.core_factory = Callable()
	quit()
