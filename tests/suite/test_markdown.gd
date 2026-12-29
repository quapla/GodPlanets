extends SceneTree
## Headless test of MarkdownBBCode and GuideView.
##   godot --headless --path <project> --script res://tests/suite/test_markdown.gd

var PKG: String = OS.get_environment("VPA64_REF") + "/" if OS.get_environment("VPA64_REF") != "" else "/opt/godplanets/ref/VPA64/"

var _fail: int = 0


func _check(ok: bool, what: String) -> void:
	if ok:
		print("  ok    ", what)
	else:
		_fail += 1
		print("  FAIL  ", what)


func _initialize() -> void:
	# never hang: give up after 60 s
	create_timer(60.0).timeout.connect(func() -> void:
		print("TIMEOUT")
		quit(2))
	print("autoload L present: ", root.get_node_or_null("L") != null)
	print("== MarkdownBBCode")
	for f: String in ["LIESMICH.md", "README.md"]:
		var path: String = PKG + f
		var md: String = FileAccess.get_file_as_string(path)
		_check(md.length() > 1000, "%s read (%d chars)" % [f, md.length()])
		var t0: int = Time.get_ticks_usec()
		var r: Dictionary = MarkdownBBCode.convert(md, 17)
		var ms: float = (Time.get_ticks_usec() - t0) / 1000.0
		var bb: String = r.bbcode
		var hs: Array = r.headings
		_check(hs.size() > 30, "%s: %d headings" % [f, hs.size()])
		for bad: String in ["**", "|---", "|:--", "```", "](http"]:
			_check(bb.find(bad) < 0, "%s: no '%s' left" % [f, bad])
		# every [ in the BBCode must start a known tag
		var re := RegEx.create_from_string("\\[(/?)([a-z_]+)")
		var known: PackedStringArray = ["b", "i", "u", "code", "color", "font_size", "table", "cell", "indent",
			"url", "bgcolor", "lb", "rb"]
		var unknown: Dictionary = {}
		for m: RegExMatch in re.search_all(bb):
			if not known.has(m.get_string(2)):
				unknown[m.get_string(2)] = true
		_check(unknown.is_empty(), "%s: only known tags %s" % [f, str(unknown.keys())])
		# balanced tags
		for tag: String in ["b", "i", "code", "table", "cell", "indent", "color", "font_size", "url", "bgcolor"]:
			var open_n: int = RegEx.create_from_string("\\[" + tag + "[\\]= ]").search_all(bb).size()
			var close_n: int = bb.count("[/" + tag + "]")
			_check(open_n == close_n, "%s: [%s] %d open / %d closed" % [f, tag, open_n, close_n])
		_check(bb.find("ä") >= 0 or bb.find("é") >= 0 or f == "README.md", "%s: umlauts kept" % f)
		print("  %s: %d chars md -> %d chars bbcode, %d headings, %.1f ms" % [f, md.length(), bb.length(), hs.size(), ms])

	# small cases
	var s: Dictionary = MarkdownBBCode.convert("Taste `[P]` und [x] **fett** *kurs* [Link](https://planets.nu) Größe", 17)
	_check(String(s.bbcode).find("[lb]P[rb]") >= 0, "brackets in code escaped")
	_check(String(s.bbcode).find("[lb]x[rb]") >= 0, "brackets in text escaped")
	_check(String(s.bbcode).find("[url=https://planets.nu]") >= 0, "https link clickable")
	_check(String(s.bbcode).find("[b]fett[/b]") >= 0 and String(s.bbcode).find("[i]kurs[/i]") >= 0, "bold / italic")
	_check(String(s.bbcode).find("Größe") >= 0, "umlauts")
	var bc: String = String(MarkdownBBCode.convert("**Mit `rbX` und `pbX`:** Text **fett** `a`", 17).bbcode)
	_check(not bc.contains("**") and bc.contains("[b]Mit [/b]") and bc.contains("[b] und [/b]") and bc.contains("[b]:[/b]") and bc.contains("[b]fett[/b]"), "bold around code " + bc)
	for f: String in ["LIESMICH.md", "README.md", "TIPPS.md", "TIPS.md", "RASSEN.md", "RACES.md", "HOSTORDER_DE.md", "HOSTORDER_EN.md", "START_DE.md", "START_EN.md", "HISTORY_DE.md", "HISTORY_EN.md"]:
		var n: int = String(MarkdownBBCode.convert(FileAccess.get_file_as_string("res://suite/guide/" + f), 17).bbcode).replace("***", "").count("**")
		_check(n == 0, "%s: no marks left as text (%d)" % [f, n])
	var hl: Dictionary = MarkdownBBCode.convert("Ein Planet, zwei planeten.", 17, "planet")
	_check(String(hl.bbcode).count("[bgcolor") == 2, "search highlight")

	# 1.0.35: the menus of the tips and the codes: every link finds its heading; every code of FCODES.TXT is explained
	for f: String in ["TIPPS.md", "TIPS.md", "RASSEN.md", "RACES.md", "HOSTORDER_DE.md", "HOSTORDER_EN.md", "START_DE.md", "START_EN.md", "CODES_DE.md", "CODES_EN.md"]:
		var md := FileAccess.get_file_as_string("res://suite/guide/" + f)
		var hs: Array = MarkdownBBCode.convert(md, 17).headings.map(func(h: Dictionary) -> String: return MarkdownBBCode.slug(h.text))
		var bad := []
		for m: RegExMatch in RegEx.create_from_string("\\]\\(#([^)]+)\\)").search_all(md):
			if not hs.has(m.get_string(1)):
				bad.append(m.get_string(1))
		for m: RegExMatch in RegEx.create_from_string("\\]\\(([A-Z_]+\\.md)(?:#([^)]+))?\\)").search_all(md):		# 1.0.50: links to other pages
			var other := FileAccess.get_file_as_string("res://suite/guide/" + m.get_string(1))
			if other == "" or m.get_string(2) != "" and not MarkdownBBCode.convert(other, 17).headings.any(func(h: Dictionary) -> bool: return MarkdownBBCode.slug(h.text) == m.get_string(2)):
				bad.append(m.get_string(0))
		_check(hs.size() > 5 and bad.is_empty(), "%s: links find their headings %s" % [f, bad])
		if not f.begins_with("CODES"):
			continue
		var known := {}
		for m: RegExMatch in RegEx.create_from_string("`([^` ]{3})`(?: … `([^` ]{3})`)?").search_all(md):
			known[m.get_string(1).to_lower()] = true
			if m.get_string(2) != "":
				for d in 10:
					known[m.get_string(1).left(2).to_lower() + str(d)] = true
		var missing := []
		for l: String in FileAccess.get_file_as_string("res://vpa64/FCODES.TXT").split("\n"):
			if l.length() > 4 and l[0] != ";" and l[3] == "," and not known.has(l.left(3).to_lower()):
				missing.append(l.left(3))
		_check(missing.is_empty(), "%s: all codes of FCODES.TXT %s" % [f, missing])

	print("== GuideView")
	await process_frame
	var g: Control = load("res://suite/scripts/guide_view.gd").new()
	root.add_child(g)
	g.open(PKG + "LIESMICH.md", PKG + "README.md")
	for _k: int in 5:
		await process_frame
	_check(g._headings.size() > 30, "view has headings")
	var found: int = 0
	for p: int in g._heading_pos:
		if p >= 0:
			found += 1
	_check(found == g._heading_pos.size(), "all headings located in text (%d/%d)" % [found, g._heading_pos.size()])
	g._on_toc_id(10)
	await process_frame
	_check(g._text.get_v_scroll_bar().value > 0, "TOC jump scrolls")
	g.open("res://suite/guide/TIPPS.md", "res://suite/guide/TIPS.md")
	await process_frame
	await process_frame
	g._on_meta_clicked("RASSEN.md#empire")
	for _k: int in 4:
		await process_frame
	var at: float = g._text.get_v_scroll_bar().value
	_check(g._path.ends_with("RASSEN.md") and g._other_path.ends_with("RACES.md") and g._guide_is_german(), "a link opens the page of the races")
	g._on_meta_clicked("#federation")
	await process_frame
	_check(at > 500 and g._text.get_v_scroll_bar().value < at / 3.0, "links in the page jump (%d, %d)" % [at, g._text.get_v_scroll_bar().value])
	g.open(PKG + "LIESMICH.md", PKG + "README.md")
	await process_frame
	await process_frame
	g._find("planets.nu", true)
	await process_frame
	await process_frame
	_check(g._hits.size() > 0, "search finds %d hits" % g._hits.size())
	g.font_size = 24
	await process_frame
	_check(g.font_size == 24, "font size 24")
	g.font_size = 200
	_check(g.font_size == 44, "font size clamped")
	g._on_lang_pressed()
	await process_frame
	_check(g._path.ends_with("README.md") and g._headings.size() > 30, "switch to English")
	var got_closed: Array[bool] = [false]
	g.closed.connect(func() -> void: got_closed[0] = true)
	g._close()
	_check(got_closed[0], "closed signal")
	g.open(PKG + "GIBTESNICHT.md")
	await process_frame
	_check(g._missing and g._text.get_parsed_text().find("GIBTESNICHT") >= 0, "missing file message")
	g.queue_free()
	await process_frame

	print("== %s (%d failed)" % ["PASS" if _fail == 0 else "FAILED", _fail])
	quit(1 if _fail > 0 else 0)
