extends RefCounted
## Stands in for the native class GodPlanetCore (same interface) in the tests.
var log := {}
var keys: Array = []
var mods: Array = []
var mouse: Array = []
var wheel: Array = []
var out := PackedByteArray()
var running := false
var code := 0
var graphics := false
var serial := 1
var warp := Vector2i(-1, -1)
var hz := 0
var factor := 1
var stopped := false
var script_lines := ""            ## printed at start
var ends_at_once := false

var lib_version := str(ProjectSettings.get_setting("application/config/core_version"))
func version() -> String: return lib_version

func start(program: String, args: PackedStringArray, cwd: String, exe_dir: String) -> bool:
	log = {"program": program, "args": args, "cwd": cwd, "exe_dir": exe_dir}
	out = script_lines.to_ascii_buffer()
	running = true
	return true
func is_running() -> bool:
	if ends_at_once and running:
		running = false
		return true
	return running
func exit_code() -> int: return code
func stop() -> void:
	stopped = true
	running = false
func take_output() -> PackedByteArray:
	var o := out
	out = PackedByteArray()
	return o
func in_graphics() -> bool: return graphics
func frame_serial() -> int: return serial
func frame_size() -> Vector2i: return Vector2i(640, 480) * factor
func frame_rgba() -> PackedByteArray:
	var img := Image.create(640 * factor, 480 * factor, false, Image.FORMAT_RGBA8)
	img.fill(Color(0, 0, 0.5))
	img.fill_rect(Rect2i(0, 0, 320 * factor, 240 * factor), Color.RED)
	return img.get_data()
func set_width(_w: int) -> void:
	pass
func set_scale(s: int) -> void: factor = s
func push_key(k: int) -> void: keys.append(k)
func set_mods(m: int) -> void: mods.append(m)
func push_mouse(x: int, y: int, b: int) -> void: mouse.append([x, y, b])
func push_wheel(d: int) -> void: wheel.append(d)
func take_mouse_warp() -> Vector2i:
	var w := warp
	warp = Vector2i(-1, -1)
	return w
func sound_hz() -> int: return hz
