extends SceneTree
## Suite 0.57/0.58: server check (time limit, games without an answer, not at the same time as a step),
## help list with name and target
##   VPA64SUITE_DIR=<fixture>/ godot --headless --path <project> --script res://tests/suite/test_server58.gd
var fails := 0


func _initialize() -> void:
	_run.call_deferred()


func ok(cond: bool, what: String) -> void:
	print("  ok    " if cond else "  FAIL  ", what)
	if not cond:
		fails += 1


func _touch(p: String, t := "") -> void:
	DirAccess.make_dir_recursive_absolute(p.get_base_dir())
	var f := FileAccess.open(p, FileAccess.WRITE)
	f.store_string(t)
	f.close()


func _run() -> void:
	var B = load("res://suite/scripts/builtin.gd")
	var Fake = load("res://tests/suite/fake_nu.gd")
	B.script_source = {"c2nu": "res://tests/suite/fake_nu.gd"}
	var main = load("res://suite/main.tscn").instantiate()
	root.add_child(main)
	for i in 5:
		await process_frame
	var suite = root.get_node("Suite")
	var a: Dictionary = suite.games[0]
	var b: Dictionary = suite.games[1]
	_touch(suite.game_path(a).path_join("c2nu.ini"), "gameid=100\n")
	_touch(suite.game_path(b).path_join("c2nu.ini"), "gameid=200\n")
	# time limit: the check of BETA hangs and is ended, ALPHA is answered
	main.check_limit_s = 1
	var t0 := Time.get_ticks_msec()
	await main._check_all()
	ok(Time.get_ticks_msec() - t0 < 4000, "check ends after the limit")
	ok(suite.srv_turn.get(a["n"], 0) == 33 and suite.srv_err.get(a["n"], "") == "", "game with an answer: turn 33")
	ok(suite.srv_err.get(b["n"], "").contains("1 s"), "game without an answer: " + suite.srv_err.get(b["n"], ""))
	ok(main.check_label.text.contains(b["title"]) and not main.check_label.text.contains(a["title"]), "named below the list")
	ok(suite.srv_msg.get(a["n"], 0) == 7, "message number read")
	# a step waits for the question under way, the check stops after it
	Fake.log.clear()
	main._check_all()
	await create_timer(0.05).timeout
	ok(main.checking, "check under way")
	var rc: int = await main.run(suite.game_path(a), suite.exe_path(suite.perl), [suite.abs_path(suite.c2nu), "maketurn"], "x")
	ok(rc == 0 and Fake.log.size() == 2 and Fake.log[1][1] == "maketurn" and Fake.log[1][0] - Fake.log[0][0] >= 195, "step runs after the question: %s" % str(Fake.log))
	ok(not main.checking and main.last_check_unix == -1.0 or main.checking, "check is asked again later")
	while main.checking:
		await process_frame
	# help list
	var list: Array = suite.helps()
	ok(list.size() >= 6 and list[0]["path"] == "https://planets.nu/#/howtoplay", "defaults shown: %d" % list.size())
	ok(not suite._has_section("Helps"), "reading writes nothing")
	ok(suite.save_helps([{"title": "My | rules", "path": "help\\rules.htm"}]) and suite.helps().size() == 1 and suite.helps()[0]["title"] == "My / rules", "own list saved")
	ok(suite.save_helps([{"title": "a", "path": "x\\a.txt"}, {"title": "b", "path": "b.MD", "ext": true}, {"title": "c", "path": "https://a.b/c.md"}, {"title": "d", "path": "d.pdf"}])
			and suite.helps().map(func(h): return suite.help_kind(h)) == ["", "ext", "web", "ext"] and suite.helps()[1]["path"] == "b.MD", "opens in the suite, in a program, in the browser")
	var gv: Script = load("res://suite/scripts/guide_view.gd")
	ok(gv._decode("größe".to_utf8_buffer()) == "größe" and gv._decode(PackedByteArray([0x67, 0x72, 0xF6, 0xDF, 0x65])) == "größe" and gv._decode(PackedByteArray([0x67, 0x72, 0x94, 0x81, 0x65])) == "gröüe", "text files: UTF-8, Windows, DOS")
	ok(suite.help_store_target(suite.base_dir + "help/x.htm") == "help\\x.htm" and suite.help_store_target("\"https://a.b/c\"") == "https://a.b/c", "targets")
	# 0.59: a turn marked done on planets.nu counts as done here, never the other way round
	var g: Dictionary = {}
	for x in suite.games:
		if x["host"] == "NU":
			g = x
			break
	var t: int = suite.local_turn(g)
	var p := int(g["player"])
	var was: String = g["status"]
	suite.set_status(g, "geaendert")
	ok(not suite.sync_ready(g, "info.turn=%d\ninfo.ready.%d=0" % [t, p]) and g["status"] == "geaendert", "not done on the server: status stays")
	ok(not suite.sync_ready(g, "info.turn=%d\ninfo.ready.%d=1" % [t + 1, p]) and g["status"] == "geaendert", "another turn: status stays")
	ok(t > 0 and suite.sync_ready(g, "info.turn=%d\ninfo.ready.%d=1" % [t, p]) and g["status"] == "geaendert-fertig", "done on the server, changed here")
	suite.set_status(g, "geholt")
	ok(suite.sync_ready(g, "info.turn=%d\ninfo.ready.%d=1" % [t, p]) and g["status"] == "fertig", "done on the server")
	ok(not suite.sync_ready(g, "info.turn=%d\ninfo.ready.%d=0" % [t, p]) and g["status"] == "fertig", "never back")
	ok(not suite.sync_ready(g, "info.turn=%d\ninfo.ready.%d=0" % [t + 1, p]) and g["status"] == "neuer-zug", "a newer turn: no longer done")
	suite.set_status(g, "geaendert-fertig")
	ok(not suite.sync_ready(g, "info.turn=%d\ninfo.ready.%d=0" % [t + 1, p]) and g["status"] == "geaendert", "a newer turn, changed here: stays changed")
	suite.set_status(g, was)
	print("fails: ", fails)
	quit(1 if fails > 0 else 0)
