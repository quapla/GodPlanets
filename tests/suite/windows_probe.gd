extends Node
## Runs inside an exported Windows program under wine (windows_probe.sh): packed files, the real
## Randgen64, window, full screen, pointer, keys sent by xdotool.
const Fake := preload("res://tests/suite/fake_core.gd")
func _ready() -> void: _run.call_deferred()
var core
func wait(s: float) -> void: await get_tree().create_timer(s).timeout
func _run() -> void:
	OS.low_processor_usage_mode = false
	var main = load("res://suite/main.tscn").instantiate()
	get_tree().root.add_child(main)
	var suite = get_tree().root.get_node("Suite")
	var B = load("res://suite/scripts/builtin.gd")
	print("guide ", FileAccess.file_exists("res://suite/guide/README.md"), " cat ", FileAccess.file_exists("res://suite/help/VPA64.INI.cat"), " lic ", main.license_files().keys(), " base ", suite.base_dir)
	core = Fake.new()
	core.ends_at_once = true
	B.core_factory = func(): return core
	await main.do_optimise(suite.games[1])
	print("LOG ", main.log_view.get_parsed_text())
	core = Fake.new()
	core.script_lines = "console text\r\n"
	suite.vpa_options = OS.get_environment("VOPT")
	main.do_play(suite.games[0])
	await wait(1.5)
	core.graphics = true
	core.hz = 440
	await wait(2)
	var v = main.vpa_screen
	print("mode ", v.get_window().mode, " size ", v.size, " win ", v.get_window().size, " pic ", v.picture.position, v.picture.size, " factor ", core.factor, " focus ", v.get_window().has_focus(), " native ", not v.get_window().is_embedded())
	core.mouse.clear()
	core.warp = Vector2i(123, 45)
	await wait(1)
	print("warp 123,45 -> ", core.mouse)
	print("READY")
	await wait(9)
	print("keys ", core.keys)
	print("mods ", core.mods)
	print("mouse ", core.mouse.slice(-6), " wheel ", core.wheel)
	print("full ", v.is_full, " win ", v.get_window().size, " mode ", v.get_window().mode)
	v._started -= 10000
	core.running = false
	await wait(0.5)
	print("closed ", main.vpa_screen == null)
	B.core_factory = Callable()
	get_tree().quit()
