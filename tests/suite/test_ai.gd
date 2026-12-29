extends SceneTree
## the AI check with the real core: VPA64SUITE_DIR = a folder with VPA64SUITE.INI, vpa64/ and the game "ai" (run_tests.sh)
var fails := 0
var main

func ok(c: bool, what: String) -> void:
	print("  ok    " if c else "  FAIL  ", what)
	if not c:
		fails += 1

func _initialize() -> void:
	create_timer(140).timeout.connect(func(): print("TIMEOUT"); quit(2))
	_run.call_deferred()

func files(dir: String) -> Dictionary:
	var h := {}
	for f in DirAccess.get_files_at(dir):
		h[f] = FileAccess.get_md5(dir.path_join(f))
	return h

func _run() -> void:
	var ai = load("res://suite/scripts/ai_check.gd")		# not by its name: the autoloads come first
	var suite = root.get_node("Suite")
	main = load("res://suite/main.tscn").instantiate()
	root.size = Vector2i(1500, 900)
	root.add_child(main)
	for i in 3:
		await process_frame
	var g: Dictionary = {}
	for x in suite.games:
		if str(x["dir"]).get_file() == "ai":
			g = x
	if g.is_empty():
		ok(false, "game not found")
		quit(1)
		return
	var before := files(suite.game_path(g))
	var res: Array = await ai.turn_data(g, self)
	ok(res[1] == "" and res[0].contains("## OWN SHIPS") and res[0].contains("## RULES OF THIS GAME") and res[0].ends_with("## END\n"), "VPA64 writes the turn: " + str(res[1]))
	ok(files(suite.game_path(g)) == before and not DirAccess.dir_exists_absolute(suite.program_dir("vpa").path_join("KI.TMP")), "the game is untouched, the copy is gone")
	var h: Dictionary = ai.data_head(res[0])
	ok(int(h.get("player", 0)) == int(g["player"]) and int(h.get("turn", 0)) > 0, "turn and player: " + str(h))
	var o: String = ai.order_text("# K\nx", "# T\n**Themen:** m\n## A\ny", "# C\nz", res[0])
	ok(o.contains("### A") and not o.contains("Themen") and o.contains("## OWN PLANETS"), "text for the AI")
	ok(FileAccess.get_file_as_string(ai.know_path()).contains("[VPA64KI]"), "the instructions are there")
	var t := int(h["turn"])
	var p := int(h["player"])
	var good := "# Zuganalyse\n\n```\n[VPA64KI]\nFormat=1\nZug=%d\nSpieler=%d\n\n[1]\nObjekt=Planet 1\nMarker=x\n```\n" % [t, p]
	ok(ai.answer_error(good, p, t) == "" and ai.answer_error(good, p, t + 1) != "" and ai.answer_error("# only text", p, t) != "", "answers are checked")
	ok(ai.clean("```markdown\r\n" + good + "```") == good and ai.clean(good) == good, "an answer in one code block")
	# the choice of a file: folder and turn
	var dir: String = suite.base_dir + "answers"
	DirAccess.make_dir_recursive_absolute(dir)
	for n in ["Analyse_%d_Fed.md" % t, "Analyse_%d_Fed.md" % (t - 1), "notes.txt"]:
		var w := FileAccess.open(dir.path_join(n), FileAccess.WRITE)
		w.store_string(good)
		w.close()
	ok(ai.has_turn(dir, t) and not ai.has_turn(dir, t + 5) and not ai.has_turn(dir + "x", t), "the turn as filter only where it fits")
	# only what fits the host and the races
	var md := "# T\n## Allgemein\na\n- b **(nur planets.nu)**\nc **(nur Campaign)**:\n\n- d\n\n### E\ne\n## Lizards\nl\n## Horwasp\nh\n## Nur PHost\np\n## Nur planets.nu\nn\n"
	ok(ai.fitting(md, "THost", [1, 2]) == "# T\n## Allgemein\na\n### E\ne\n## Lizards\nl", "tips for THost: " + ai.fitting(md, "THost", [1, 2]).replace("\n", "/"))
	ok(ai.fitting(md, "planets.nu (Campaign)", [12]).contains("c **") and ai.fitting(md, "planets.nu", [12]).ends_with("## Horwasp\nh\n## Nur planets.nu\nn\n"), "tips for planets.nu")
	var rt: String = ai.race_tips(FileAccess.get_file_as_string("res://suite/guide/RASSEN.md"))
	var rf: String = ai.fitting(rt, "THost", [1, 2])
	ok(rt.contains("## Horwasp") and not rt.contains("[1]") and not rt.contains("Quelle") and not rt.contains("Nach oben"), "tips about the races for the AI")
	ok(ai.host_tips(FileAccess.get_file_as_string("res://suite/guide/HOSTORDER_DE.md")).contains("| Super Refit |"), "the host order for the AI")
	ok(rf.contains("## Lizards") and rf.contains("| **Lizards** |") and not rf.contains("| **Birds** |") and not rf.contains("## Birds"), "only the races of the game")
	ok(ai.host_of(res[0]) in ["THost", "PHost", "planets.nu"] and ai.races(res[0]).size() > 0, "host and races: " + ai.host_of(res[0]) + " " + str(ai.races(res[0])))
	# VPA64 tries the answer
	var bad := good.replace("Objekt=Planet 1\nMarker=x", "Objekt=Schiff %d\nWarp=77" % own_ship(res[0]))
	var chk: Array = await ai.turn_data(g, self, bad, t)
	ok(chk[1] == "" and ai.check_list(chk[0]).size() == 1 and ai.fix_text(ai.check_list(chk[0]), t, p).contains("warp"), "a wrong order is found: " + str(ai.check_list(chk[0])))
	# the whole way: click, a new file comes, a mistake, the better answer
	suite.ini.put("Global", "AiStart", "0")
	suite.ini.put("Global", "AiAnswerDir", dir)
	suite.dry_run = true
	main.sel = suite.games.find(g)
	main._show_game()
	await main._ai_dialog(g)
	var know: String = FileAccess.get_file_as_string(ai.know_path())
	ok(not ai.maybe_answer(know) and not ai.maybe_answer(know.replace("\n", "\r\n")) and ai.maybe_answer(good.replace("\n", "\r\n")) and not ai.maybe_answer(ai.fix_text(["S1: x"], t, p)) and ai.plain("a\r\nb\r\n") == ai.plain("a\nb"), "our own text is not taken for the answer")
	var shots := OS.get_cmdline_user_args()
	await create_timer(2.5).timeout
	if shots.size() > 0:
		root.get_texture().get_image().save_png(shots[0])
	press("Text kopieren")
	var target: String = suite.game_path(g).path_join("KI_%d_%d.md" % [p, t])
	await create_timer(1.5).timeout
	put(dir.path_join("new.md"), bad)
	await create_timer(5).timeout
	ok(not FileAccess.file_exists(target) and has_button("Korrektur kopieren"), "stops at a wrong order")
	if shots.size() > 1:
		root.get_texture().get_image().save_png(shots[1])
	press("Korrektur kopieren")
	await create_timer(1.5).timeout
	var fine := good.replace("Objekt=Planet 1\n", "Objekt=Schiff %d\n" % own_ship(res[0]))
	put(dir.path_join("new2.md"), fine)
	await create_timer(5).timeout
	ok(FileAccess.file_exists(target) and FileAccess.get_file_as_string(target) == fine, "the good answer is taken by itself")
	ok(not FileAccess.file_exists(dir.path_join("new.md")) and not FileAccess.file_exists(dir.path_join("new2.md")) and FileAccess.file_exists(dir.path_join("Analyse_%d_Fed.md" % t)), "the files that were read are gone, others stay")
	ok(ai.drop_files([target], target, fine) == 0 and FileAccess.file_exists(target), "the answer in the game stays")
	put(dir.path_join("new2.md"), fine)
	# by hand: the choice of a file
	main._close_overlay()
	await main._ai_dialog(g)
	press("Antwort aus Datei …")
	for i in 4:
		await process_frame
	var fd: FileDialog = main.find_children("*", "FileDialog", true, false).back()
	ok(fd.current_dir.trim_suffix("/") == dir and fd.find_children("*", "OptionButton", true, false).any(func(b): return b.item_count == 3 and b.selected == 1 and b.get_item_text(1).contains("*%d*.md" % t)), "the choice of a file: folder and turn")
	suite.ini.put("Global", "AiStart", "1")
	for c in main.find_children("*", "CheckBox", true, false):
		if c.text.begins_with("VPA64 starten"):
			c.button_pressed = true
	var logged: int = main.log_view.get_parsed_text().length()
	fd.file_selected.emit(dir.path_join("new2.md"))
	await create_timer(5).timeout
	var log: String = main.log_view.get_parsed_text().substr(logged)
	ok(log.to_lower().contains("vpa") and log.contains("games/ai") and not main.busy, "VPA64 is started after it: " + log.strip_edges().replace("\n", " / ").left(300))
	print("fails: ", fails)
	quit(1 if fails > 0 else 0)

func own_ship(data: String) -> int:
	return int(data.get_slice("## OWN SHIPS", 1).get_slice("\nS", 1).get_slice("|", 0))

func put(path: String, text: String) -> void:
	var w := FileAccess.open(path, FileAccess.WRITE)
	w.store_string(text)
	w.close()

func has_button(label: String) -> bool:
	for b in main.find_children("*", "Button", true, false):
		if b.text == label and b.is_visible_in_tree() and not b.is_queued_for_deletion():
			return true
	return false

func press(label: String) -> void:
	for b in main.find_children("*", "Button", true, false):
		if b.text == label and b.is_visible_in_tree():
			b.pressed.emit()
			return
	ok(false, "no button " + label)
