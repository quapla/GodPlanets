extends SceneTree
## GodPlanets 1.0.14: colours of the games (Suite.light) and the envelope of the messages (main.gd _mail_state)
##   VPA64SUITE_DIR=<fixture>/ godot --headless --path <project> --script res://tests/suite/test_lights.gd [-- <picture>]
var fails := 0


func _initialize() -> void:
	_run.call_deferred()


func ok(cond: bool, what: String) -> void:
	print("  ok    " if cond else "  FAIL  ", what)
	if not cond:
		fails += 1


func _file(g: Dictionary, name: String, text: String) -> void:
	DirAccess.make_dir_recursive_absolute(root.get_node("Suite").game_path(g))
	var f := FileAccess.open(root.get_node("Suite").game_path(g).path_join(name), FileAccess.WRITE)
	f.store_string(text)
	f.close()


func _host_in(g: Dictionary, minutes: int) -> void:
	var now: float = Time.get_unix_time_from_system() + Time.get_time_zone_from_system()["bias"] * 60
	g["next_host_at"] = Time.get_datetime_string_from_unix_time(int(now) + minutes * 60, true).substr(0, 16)
	g["host_days"] = ""


func _run() -> void:
	var main = load("res://suite/main.tscn").instantiate()
	root.add_child(main)
	for i in 5:
		await process_frame
	var suite = root.get_node("Suite")
	suite.auto_check_min = 0
	var g: Dictionary = suite.games[0]
	_host_in(g, 600)
	for x in [["geholt", ""], ["geaendert", "open"], ["geaendert-fertig", "open"], ["gespielt", "open"], ["fertig", "sent"], ["neuer-zug", "new"]]:
		g["status"] = x[0]
		ok(suite.light(g) == x[1], "10 h left, %s: '%s'" % x)
	g["host"] = "PCC"
	for x in [["gespielt", "sent"], ["gesendet", "sent"]]:
		g["status"] = x[0]
		ok(suite.light(g) == x[1], "PlanetsCentral, %s: '%s'" % x)
	g["host"] = "NU"
	_host_in(g, 90)
	for x in [["geholt", "urgent"], ["geaendert", "urgent"], ["gespielt", "urgent"], ["fertig", "sent"]]:
		g["status"] = x[0]
		ok(suite.light(g) == x[1], "90 min left, %s: '%s'" % x)
	_host_in(g, -30)
	g["status"] = "geaendert"
	ok(suite.light(g) == "open", "host time over: not urgent")
	g["status"] = "fertig"
	suite.srv_turn[g["n"]] = suite.local_turn(g) + 1
	ok(suite.light(g) == "new", "a new turn on the server")
	suite.srv_turn.clear()
	# messages
	suite.srv_msg.clear()
	_file(g, "VPA64CHAT.SNT", "")
	_file(g, "VPA64CHAT.SEEN", "100")
	_file(g, "VPA64CHAT.TXT", "")
	ok(main._mail_state(g) == "", "no message")
	_file(g, "VPA64CHAT.TXT", "m7\t3\t\tI\t9\tDiplomatic Council: An ambassador\r\n90\t3\t2026-12-01 10:00\tP\t5\tto all\r\n")
	ok(main._mail_state(g) == "", "only host notes and public ones, read")
	var t := "95\t3\t2026-12-01 10:00\tI\t5\thello\r\n"
	_file(g, "VPA64CHAT.TXT", t)
	ok(main._mail_state(g) == "read", "read, no answer")
	_file(g, "VPA64CHAT.TXT", t + "96\t3\t2026-12-01 11:00\tO\t6\tto somebody else\r\n")
	ok(main._mail_state(g) == "read", "an answer to another player does not count")
	_file(g, "VPA64CHAT.SNT", "D2026-12-01 12:00\t3\t5\tmy answer\r\n")
	ok(main._mail_state(g) == "answered", "answered (sent from VPA)")
	_file(g, "VPA64CHAT.TXT", t + "97\t3\t2026-12-01 11:00\tO\t0\tmy answer\r\n")
	ok(main._mail_state(g) == "answered", "the board copy without receiver")
	_file(g, "VPA64CHAT.TXT", "90\t3\t2026-12-01 09:00\tO\t0\tmy answer\r\n" + t)
	ok(main._mail_state(g) == "read", "answer of the same turn was before his message")
	_file(g, "VPA64CHAT.TXT", "94\t3\t2026-12-01 09:30\tI\t6\tcan you help\r\n" + t + "97\t3\t2026-12-01 11:00\tO\t0\tmy answer\r\n")
	ok(main._mail_by_player(g) == {6: false, 5: true} and main._mail_state(g) == "read", "one of two waits")
	_file(g, "VPA64CHAT.OUT", "4\t6\tyes\r\n")
	ok(main._mail_state(g) == "answered", "the answer waits for the upload")
	DirAccess.remove_absolute(suite.game_path(g).path_join("VPA64CHAT.OUT"))
	_file(g, "VPA64CHAT.TXT", t + "101\t4\t2026-12-02 11:00\tI\t5\tagain\r\n")
	ok(main._mail_state(g) == "unread", "a new one")
	suite.srv_msg[g["n"]] = 102
	ok(main._mail_state(g) == "unread", "a new one on the server")
	# 1.0.25: a finished game is grey in the list
	for x in [["2", false], ["3", true]]:
		_file(g, "VPA64NU.INI", "Status = %s\r\n" % x[0])
		main._fill_list()
		await process_frame
		var b = main.list_box.get_child(main.list_box.get_child_count() - suite.games.size())
		ok((b.get_theme_color("font_color") == main.C_DIM) == x[1], "status %s: %s" % [x[0], b.get_theme_color("font_color")])
	DirAccess.remove_absolute(suite.game_path(g).path_join("VPA64NU.INI"))
	if OS.get_cmdline_user_args().size() > 0:
		var st := ["neuer-zug", "geaendert", "geaendert", "fertig", "geholt"]
		for i in mini(st.size(), suite.games.size()):
			var h: Dictionary = suite.games[i]
			h["status"] = st[i]
			_host_in(h, 60 if i == 2 else 900)
			suite.srv_msg.erase(h["n"])
			_file(h, "VPA64CHAT.SEEN", "100")
			_file(h, "VPA64CHAT.SNT", "D2026-12-01 12:00\t3\t5\tmy answer\r\n" if i == 2 else "")
			_file(h, "VPA64CHAT.TXT", ["101\t4\t2026-12-02 11:00\tI\t5\tnew\r\n", t, t, "", ""][i])
		main._fill_list()
		main._show_game()
		OS.low_processor_usage_mode = false
		for i in 15:
			await process_frame
		root.get_texture().get_image().save_png(OS.get_cmdline_user_args()[0])
	print("fails: ", fails)
	quit(1 if fails > 0 else 0)
