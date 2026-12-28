# GodPlanet (C) 2026 by Steffen Frey.
# This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
# If a copy of the MPL was not distributed with this file, You can obtain one at
# https://mozilla.org/MPL/2.0/.
class_name GPWebCore
extends RefCounted
## GodPlanetCore for the browser: the same functions, VPA64 runs as WebAssembly beside Godot (web/bridge.js).

const SAVE_MS := 3000
var js: JavaScriptObject = JavaScriptBridge.get_interface("GP")
var game_dir := ""			## the folder of the game (user://...); it is "game" for VPA64
var own_dir := ""			## what VPA64 has changed in its own folder (VPA64.INI ...)
var width := 640
var zoom := 1
var last := PackedByteArray()
var size := Vector2i(640, 480)
var serial := 0
var next_save := 0


func version() -> String:
	return str(ProjectSettings.get_setting("application/config/core_version", ""))


func set_width(w: int) -> void:
	width = w


func set_scale(s: int) -> void:
	zoom = clampi(s, 1, 4)


static func b64(b: PackedByteArray) -> String:
	return "" if b.is_empty() else Marshalls.raw_to_base64(b)


func start(_program: String, args: PackedStringArray, _cwd: String, _exe_dir: String) -> bool:
	for f in DirAccess.get_files_at(own_dir):
		js.put(f, b64(FileAccess.get_file_as_bytes(own_dir.path_join(f))))
	for f in DirAccess.get_files_at(game_dir):
		if not f.to_lower().begins_with("c2nu."):			# the access to the account is no matter of VPA
			js.put("game/" + f, b64(FileAccess.get_file_as_bytes(game_dir.path_join(f))))
	return bool(js.start("\n".join(args), width, zoom))


func is_running() -> bool:
	var r := bool(js.running())
	if not r or Time.get_ticks_msec() > next_save:
		next_save = Time.get_ticks_msec() + SAVE_MS
		keep_files()
	return r


## writes back what VPA has written
func keep_files() -> void:
	var c: Variant = JSON.parse_string(str(js.changed()))
	if not c is Dictionary:
		return
	for n: String in c:
		var to := game_dir.path_join(n.trim_prefix("game/")) if n.begins_with("game/") else own_dir.path_join(n)
		if c[n] == null:
			DirAccess.remove_absolute(to)
			continue
		var f := FileAccess.open(to, FileAccess.WRITE)
		if f != null:
			f.store_buffer(Marshalls.base64_to_raw(c[n]))


func exit_code() -> int:
	return int(js.code())


func error() -> String:
	return str(js.error())


func take_output() -> PackedByteArray:
	return Marshalls.base64_to_raw(str(js.output()))


func in_graphics() -> bool:
	return bool(js.graphics())


func frame_serial() -> int:
	var f: Variant = js.frame()
	if f != null:
		last = JavaScriptBridge.js_buffer_to_packed_byte_array(f)
		size = Vector2i(int(js.width()), int(js.height()))
		serial += 1
	return serial


func frame_size() -> Vector2i:
	return size


func frame_rgba() -> PackedByteArray:
	return last


func push_key(k: int) -> void:
	js.key(k)


func push_vk(k: int, down: bool) -> void:
	js.vkey(k, down)


func set_mods(m: int) -> void:
	js.mods(m)


func push_mouse(x: int, y: int, b: int) -> void:
	js.mouse(x, y, b)


func push_wheel(d: int) -> void:
	js.wheel(d)


func take_mouse_warp() -> Vector2i:
	js.warp()					# a web page cannot move the pointer
	return Vector2i(-1, -1)


func sound_hz() -> int:
	return int(js.tone())


func stop() -> void:
	js.stop()
