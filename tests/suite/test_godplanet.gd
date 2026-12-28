extends SceneTree
## What GodPlanet added to the window suite; needs the folder of make_fixture.py
## as VPA64SUITE_DIR (see run_tests.sh).
var fails := 0
const Fake := preload("res://tests/suite/fake_core.gd")
var main
var suite
var core

func ok(c: bool, what: String) -> void:
	print("  ok    " if c else "  FAIL  ", what)
	if not c:
		fails += 1

func _initialize() -> void:
	create_timer(90).timeout.connect(func(): print("TIMEOUT"); quit(2))
	_run.call_deferred()

func frames(n: int) -> void:
	for i in n:
		await process_frame

func text() -> String:
	return main.log_view.get_parsed_text()

func popup_button(label: String) -> bool:
	for i in 20:
		await process_frame
		for c in main.get_children():
			if c is AcceptDialog and c.visible and not c.is_queued_for_deletion():
				for b in c.find_children("*", "Button", true, false):
					if b.text == label:
						b.pressed.emit()
						return true
	return false

func _run() -> void:
	suite = root.get_node("Suite")
	main = load("res://suite/main.tscn").instantiate()
	root.add_child(main)
	await frames(3)
	var base: String = suite.base_dir
	# statistics: the text goes to a file, run_tests.sh compares it with the original
	var st: String = main.statistics_text()
	var f := FileAccess.open(base + "stat.txt", FileAccess.WRITE)
	f.store_string(st + "\n")
	f.close()
	ok(st.contains("Sector Eleven Classic (11): you Feds 1., he Cyborg 3. - you ahead"), "statistics: places")
	ok(st.contains("Sector X Standard (11): you Bird Men 5., he Empire 2. - he ahead (you dropped)"), "statistics: dropped")
	ok(st.contains("anna  (now: ALPHA as Horwasp, BETA as Bird Men)") and st.contains("together 4 game(s): you ahead 0, he ahead 1"), "statistics: one player in two games, games counted once")
	ok(st.contains("Never played together:\n    newcomer (ALPHA as Fury)"), "statistics: never")
	ok(st.contains("no data"), "statistics: old profile file")
	# messages
	var chat: Array = main._chat(suite.games[0])
	ok(chat.size() == 3 and chat[1][5] == "Grüße an alle", "messages in code page 437")
	# simulator
	ok(main.vcr_sim_args(suite.games[0])[1].ends_with("ALPHA/c2rst.txt") and main.vcr_sim_args(suite.games[2]).is_empty(), "combat simulator arguments")
	ok(main.extra_btn["vcrsim"].visible, "combat simulator button")
	# which program: built in by default, external only with BuiltIn=0
	var B = load("res://suite/scripts/builtin.gd")
	core = Fake.new()
	B.core_factory = func(): return core
	ok(suite.builtin("vpa"), "built in by default")
	suite.vpa64 = "D:\\VGAP\\vpa64.exe"
	ok(suite.builtin("vpa"), "built in, whatever path the INI names")
	var keep := [suite.perl, suite.c2nu]
	suite.perl = "perl\\perl\\bin\\perl.exe"
	suite.c2nu = "D:\\VGAP\\c2nu.pl"
	ok(suite.builtin("c2nu") and suite.builtin("c2connect"), "c2nu too, with a Perl and a path of the old suite")
	suite.perl = keep[0]
	suite.c2nu = keep[1]
	suite.vpa64 = "vpa64\\vpa64.exe"
	suite.use_builtin = false
	ok(not suite.builtin("vpa"), "BuiltIn=0 = external")
	suite.use_builtin = true
	# play: the turn of a game goes through the built-in VPA64
	core.script_lines = "starting\r\n"
	core.graphics = true
	var done := [null]
	var go := func(): done[0] = await main.do_play(suite.games[0])
	go.call()
	await frames(8)
	ok(core.log["program"] == "vpa" and core.log["args"][0] == "1" and core.log["args"][1].ends_with("games/ALPHA") and core.log["args"][2] == "/FI", "VPA64 started: " + str(core.log["args"]))
	main.notification(Node.NOTIFICATION_WM_CLOSE_REQUEST)
	ok(main.vpa_screen != null and text().contains("still running"), "suite does not close over VPA64")
	main.vpa_screen._started -= 10000
	core.running = false
	await frames(5)
	ok(done[0] == true and suite.games[0]["status"] == "geaendert", "played: status changed")
	ok(main.vpa_screen == null and text().contains("starting"), "console text in the report")
	# a library of another version (update not complete): said clearly, VPA is not started
	core = Fake.new()
	core.lib_version = "0.3.2"
	ok(B.old_core() == "0.3.2" and not await main.do_play(suite.games[0]) and core.log.is_empty() and text().contains("belongs to 0.3.2"), "old library: not started, clear message")
	ok(main.check_setup_text().contains("ERROR   VPA64"), "old library in the check")
	for d in main.get_children():
		if d is AcceptDialog:
			d.queue_free()
	# a crash: nothing is uploaded
	core = Fake.new()
	core.script_lines = "Runtime error 201\r\n"
	done[0] = null
	go.call()
	await frames(4)
	main.vpa_screen._started -= 10000
	core.running = false
	await frames(5)
	ok(done[0] == false and text().contains("crashed"), "crash noticed")
	# c2nu / c2connect in GDScript, in a thread
	B.script_source = {"c2nu": "res://tests/suite/fake_script.gd", "c2connect": "res://tests/suite/fake_script.gd"}
	ok(await main.do_upload(suite.games[1]), "upload")
	ok(text().contains("maketurn in " + base + "games/BETA") and text().contains("ready in"), "c2nu arguments, folder, output")
	ok(await main._do_login(suite.games[1], "tester", "geheim-xy") and text().contains("login tester ***") and not text().contains("geheim-xy"), "password not in the report")
	# 1.0.35: VPA64 asks for the turns two players had together; without VPA64PAIRS.INI c2nu says so, the question is gone in any case
	FileAccess.open(base.path_join("VPA64ASK.TMP"), FileAccess.WRITE).store_string("1 x2\r\n")
	await main._vpa_asks(base, PackedStringArray(["/2", base]))
	ok(text().contains("together 1 x2") and not FileAccess.file_exists(base.path_join("VPA64ASK.TMP")) and not FileAccess.file_exists(base.path_join("VPA64ASK.RUN")), "question of VPA64 answered")
	FileAccess.open(base.path_join("VPA64ASK.TMP"), FileAccess.WRITE).store_string("--api=x 2")
	await main._vpa_asks(base, PackedStringArray([base]))
	ok(not text().contains("--api=x") and not FileAccess.file_exists(base.path_join("VPA64ASK.TMP")), "only player numbers")
	ok(not await main.run(base, suite.exe_path(suite.perl), [suite.abs_path(suite.c2nu), "fail"], "") == 0, "exit code")
	B.script_source = {}
	# nothing there at all: a clear message
	B.core_factory = Callable()
	if not ClassDB.class_exists("GodPlanetCore"):
		ok(not await main.do_play(suite.games[0]) and text().contains("GodPlanetCore"), "missing program: clear message")
	B.core_factory = func(): return core
	# version: title, heading, About read the same project setting
	ok(main.app_version == ProjectSettings.get_setting("application/config/version") and main.get_window().title == "GodPlanets V" + main.app_version, "version " + main.app_version)
	# checks, licences
	ok(main.check_setup_text().contains("VPA64: built in") and main.check_setup_text().contains("MISSING PICTURES.GP"), "check of the settings")
	ok(main.license_files().has("MPL-2.0.txt") and not main.license_files().has("GPL-randgen.txt"), "licence texts")
	# startup.zip
	var lines := "\n".join(suite.unpack_startup(base + "games/ALPHA"))
	ok(FileAccess.file_exists(base + "games/ALPHA/sub/a.txt") and not FileAccess.file_exists(base + "games/evil.txt") and lines.contains("2 files, 2 skipped"), "startup.zip")
	ok(FileAccess.get_file_as_string(base + "games/ALPHA/VPA64NU.INI").contains("Turn=17"), "startup.zip leaves files alone")
	# dry run
	suite.dry_run = true
	core.log = {}
	ok(await main.do_play(suite.games[0]) and core.log.is_empty() and text().contains("vpa64.exe 1"), "dry run shows only")
	suite.dry_run = false
	# take a game off the list; run_tests.sh compares the INI with the original
	suite.srv_turn[3] = 99
	DirAccess.copy_absolute(base + "VPA64SUITE.INI", base + "before.ini")
	main._remove_dialog(suite.games[1])
	ok(await popup_button("Only off the list"), "remove dialog")
	await frames(2)
	DirAccess.copy_absolute(base + "VPA64SUITE.INI", base + "after.ini")
	ok(suite.games.size() == 3 and suite.games[1]["dir"] == "GAMMA" and suite.srv_turn.is_empty(), "renumbered, server state forgotten")
	ok(DirAccess.dir_exists_absolute(base + "games/BETA"), "files stay")
	# archive with the folder
	main._remove_dialog(suite.games[1])
	ok(await popup_button("Archive"), "archive")
	await frames(2)
	var old := DirAccess.get_files_at(base + "games/old games")
	ok(not DirAccess.dir_exists_absolute(base + "games/GAMMA") and old.size() == 1, "folder gone, ZIP there")
	var z := ZIPReader.new()
	z.open(base + "games/old games/" + old[0])
	ok(z.file_exists("PLAYER3.TRN"), "ZIP holds the files")
	z.close()
	# delete, asked twice
	main._remove_dialog(suite.games[1])
	ok(await popup_button("Delete"), "delete")
	await frames(2)
	ok(DirAccess.dir_exists_absolute(base + "games/DELTA"), "asked again first")
	for c in main.get_children():
		if c is ConfirmationDialog and c.visible:
			c.confirmed.emit()
	await frames(2)
	ok(not DirAccess.dir_exists_absolute(base + "games/DELTA") and suite.games.size() == 1, "deleted")
	B.core_factory = Callable()			# a lambda left in a static variable crashes the engine at its end
	print("fails: ", fails)
	quit(1 if fails else 0)
