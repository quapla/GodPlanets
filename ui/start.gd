# GodPlanet (C) 2026 by Steffen Frey.
# This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
# If a copy of the MPL was not distributed with this file, You can obtain one at
# https://mozilla.org/MPL/2.0/.
extends Node
## Start of GodPlanet: the suite, or VPA64 directly as from a DOS prompt:
##   GodPlanets.exe -- vpa 1 games\mygame /FI      (folder relative to the folder vpa64 as in the original)
##   optional before the player: --dir=FOLDER (working folder) --shots=FOLDER (picture every 2 s, for tests)

func _ready() -> void:
	if OS.has_feature("web"):		# browser version (web/)
		get_tree().change_scene_to_file.call_deferred("res://web/web_main.tscn")
		return
	if Suite.mobile():
		get_tree().change_scene_to_file.call_deferred("res://suite/main.tscn")
		return
	# updates bring VPA64.INI only as a template, so that the settings of the player stay
	var ini := OS.get_executable_path().get_base_dir().path_join("vpa64/VPA64.INI")
	if not FileAccess.file_exists(ini) and FileAccess.file_exists(ini + ".vorlage"):
		DirAccess.copy_absolute(ini + ".vorlage", ini)
	var a := Array(OS.get_cmdline_user_args())
	if a.is_empty() or str(a[0]).to_lower() != "vpa":
		get_tree().change_scene_to_file.call_deferred("res://suite/main.tscn")
		return
	a.pop_front()
	var dir := OS.get_executable_path().get_base_dir().path_join("vpa64")
	if OS.has_feature("editor") or not DirAccess.dir_exists_absolute(dir):
		dir = ProjectSettings.globalize_path("res://vpa64") if OS.has_feature("editor") else dir
	var shots := ""
	while a.size() > 0 and str(a[0]).begins_with("--"):
		var o := str(a.pop_front())
		if o.begins_with("--dir="):
			dir = o.substr(6)
		elif o.begins_with("--shots="):
			shots = o.substr(8)
	if not ClassDB.class_exists("GodPlanetCore"):
		OS.alert("libgodplanet fehlt / is missing", "GodPlanets")
		get_tree().quit(1)
		return
	if load("res://suite/scripts/builtin.gd").old_core() != "":
		OS.alert(load("res://suite/scripts/builtin.gd").old_core_text(), "GodPlanets")
		get_tree().quit(1)
		return
	var core: Object = ClassDB.instantiate("GodPlanetCore")
	var scr: Control = load("res://ui/vpa_screen.gd").new()
	scr.read_switches(a)
	scr.no_wait = a.any(func(x): return str(x).to_upper().begins_with("/B"))
	get_window().title = "VPA64"
	if DisplayServer.get_name() != "headless":
		var wa := DisplayServer.screen_get_usable_rect(get_window().current_screen)
		scr.lw = scr.logical_width(DisplayServer.screen_get_size(get_window().current_screen))
		get_window().size = scr.window_size(wa.size - Vector2i(0, 32), scr.big_window, scr.lw)
		get_window().position = wa.position + (wa.size - get_window().size) / 2
	add_child(scr)
	if shots != "":
		_shoot(shots)
	await get_tree().process_frame
	var code: int = await scr.run(core, a, dir, dir)
	get_tree().quit(maxi(code, 0) & 255)


func _shoot(to: String) -> void:
	var n := 0
	while is_inside_tree():
		await get_tree().create_timer(2.0).timeout
		await RenderingServer.frame_post_draw
		get_viewport().get_texture().get_image().save_png(to.path_join("shot%02d.png" % n))
		n += 1
