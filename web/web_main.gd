# GodPlanet (C) 2026 by Steffen Frey.
# This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
# If a copy of the MPL was not distributed with this file, You can obtain one at
# https://mozilla.org/MPL/2.0/.
extends Control
## GodPlanets in the browser (trial): log in at planets.nu -> own games -> play with VPA64 -> send the turn.

const ROOT := "user://games"
const OWN := "user://vpa64"
const GOLD := Color("e0c060")
const RACES := ["?", "Fed", "Lizard", "Bird", "Klingon", "Orion", "Tholian", "Borg", "Cylon", "Empire", "Robot", "Rebel", "Colony"]

var page: Control
var user: LineEdit
var pass_: LineEdit
var list: ItemList
var note: Label
var log_: RichTextLabel
var games: Array = []
var buttons: Array[Button] = []
var busy := false
var b_send: Button
var b_fetch: Button
var b_catch: Button


func _ready() -> void:
	set_anchors_preset(PRESET_FULL_RECT)
	L.set_lang("DE" if OS.get_locale_language() == "de" else "EN")
	RenderingServer.set_default_clear_color(Color("101418"))
	DirAccess.make_dir_recursive_absolute(ROOT)
	DirAccess.make_dir_recursive_absolute(OWN)
	JavaScriptBridge.get_interface("GP").preload()
	show_login()


func new_page(title: String) -> VBoxContainer:
	if page != null:
		page.queue_free()
	buttons = []
	var m := MarginContainer.new()
	m.set_anchors_preset(PRESET_FULL_RECT)
	for s in ["left", "right", "top", "bottom"]:
		m.add_theme_constant_override("margin_" + s, 24)
	add_child(m)
	page = m
	var c := CenterContainer.new() if title == "" else null
	var v := VBoxContainer.new()
	v.add_theme_constant_override("separation", 10)
	if c != null:
		m.add_child(c)
		c.add_child(v)
		v.custom_minimum_size.x = 380
	else:
		m.add_child(v)
	var t := Label.new()
	t.text = "GodPlanets" if title == "" else title
	t.add_theme_font_size_override("font_size", 30)
	t.add_theme_color_override("font_color", GOLD)
	v.add_child(t)
	return v


func label(to: Node, text: String) -> Label:
	var l := Label.new()
	l.text = text
	l.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	to.add_child(l)
	return l


func button(to: Node, text: String, what: Callable) -> Button:
	var b := Button.new()
	b.text = text
	b.pressed.connect(what)
	to.add_child(b)
	buttons.append(b)
	return b


# ---------------------------------------------------------------- log in

func show_login() -> void:
	var v := new_page("")
	label(v, L.t("Testfassung (Proof of Concept) V%s", "Test version (proof of concept) V%s") % ProjectSettings.get_setting("application/config/version", "")).modulate = Color(1, 1, 1, 0.6)
	label(v, L.t("Anmelden mit deinem Konto bei planets.nu", "Log in with your planets.nu account"))
	user = LineEdit.new()
	user.placeholder_text = L.t("Name", "User name")
	v.add_child(user)
	pass_ = LineEdit.new()
	pass_.placeholder_text = L.t("Passwort", "Password")
	pass_.secret = true
	pass_.text_submitted.connect(func(_t): login())
	v.add_child(pass_)
	button(v, L.t("Anmelden", "Log in"), login)
	button(v, L.t("Nur THost/PHost, ohne Anmeldung", "THost/PHost only, no login"), show_games)
	note = label(v, L.t("Name und Passwort gehen direkt an planets.nu und werden nicht gespeichert. Die Anmeldung endet, wenn du die Seite schließt.",
		"Name and password go straight to planets.nu and are not stored. Closing the page logs you out."))
	log_ = null
	user.grab_focus.call_deferred()


func login() -> void:
	if user.text == "" or pass_.text == "":
		return
	var c := await c2nu(["login", user.text, pass_.text], ROOT, L.t("Melde an …", "Logging in …"))
	pass_.text = ""
	if c == null:
		return
	if str(GPWebC2Nu.access.get("apikey", "")) == "":
		note.text = L.t("planets.nu hat die Anmeldung abgelehnt.", "planets.nu refused the login.")
		pass_.edit.call_deferred()
		return
	show_games()


## runs one command of c2nu; the page stands still until the answer is there
func c2nu(args: Array, dir: String, text: String) -> GPWebC2Nu:
	if busy:
		return null
	busy = true
	for b in buttons:
		b.disabled = true
	if note != null:
		note.text = text
	for i in 3:
		await get_tree().process_frame
	var c := GPWebC2Nu.new()
	var lines := PackedStringArray()
	c.output.connect(func(l: String): lines.append(l.strip_edges(false, true)))
	c.set_meta("code", c.run(PackedStringArray(args), ProjectSettings.globalize_path(dir)))
	c.set_meta("lines", lines)
	for l in lines:
		add_log(l)
	for b in buttons:
		b.disabled = false
	busy = false
	if int(c.get_meta("code")) != 0:
		note.text = L.t("Fehler: ", "Error: ") + (lines[-1] if lines.size() > 0 else "?")
	return c


func add_log(s: String) -> void:
	if log_ != null and s.strip_edges() != "":
		log_.add_text(s + "\n")


# ---------------------------------------------------------------- games

func show_games() -> void:
	var v := new_page(L.t("Meine Spiele", "My games"))
	list = ItemList.new()
	list.size_flags_vertical = SIZE_EXPAND_FILL
	list.size_flags_stretch_ratio = 2.0
	list.item_activated.connect(func(_i): play())
	list.item_selected.connect(func(_i): names())
	v.add_child(list)
	var h := HBoxContainer.new()
	h.add_theme_constant_override("separation", 10)
	v.add_child(h)
	button(h, L.t("Spielen", "Play"), play)
	b_send = button(h, "", ask_send)
	b_fetch = button(h, "", ask_fetch)
	b_catch = button(h, L.t("Fehlende Züge (#)", "Missing turns (#)"), ask_catchup)
	button(h, "Export", save_zip)
	button(h, "Import", import_files)
	h = HBoxContainer.new()
	h.add_theme_constant_override("separation", 10)
	v.add_child(h)
	button(h, L.t("Neues THost/PHost-Spiel", "New THost/PHost game"), ask_new)
	button(h, L.t("Liste erneuern", "Refresh"), refresh)
	button(h, L.t("Vollbild", "Full screen"), func(): JavaScriptBridge.get_interface("GP").full())
	button(h, L.t("Abmelden", "Log out") if online() else L.t("Anmelden", "Log in"), logout)
	names()
	note = label(v, "")
	log_ = RichTextLabel.new()
	log_.size_flags_vertical = SIZE_EXPAND_FILL
	log_.scroll_following = true
	log_.add_theme_color_override("default_color", Color("90a0a8"))
	v.add_child(log_)
	await refresh()


func logout() -> void:
	GPWebC2Nu.access.clear()
	show_login()


func refresh() -> void:
	games = []
	if not online():
		games = local_games()
		fill()
		note.text = L.t("Neues Spiel anlegen, dann mit „Import“ das Spiel als ZIP oder die Dateien einlesen.", "Create a new game, then read the game as ZIP or its files with “Import”.")
		return
	var c := await c2nu(["list"], ROOT, L.t("Hole die Spieleliste …", "Fetching the list of games …"))
	if c == null or not c.answer is Dictionary or not c.answer.get("games") is Array:
		return
	games = c.answer["games"].filter(func(x): return x is Dictionary and x.get("game") is Dictionary and x.get("player") is Dictionary) + local_games()
	fill()
	note.text = L.t("%d Spiele. Spiel wählen, dann Spielen.", "%d games. Choose one, then Play.") % games.size()


func fill() -> void:
	var s := list.get_selected_items()
	list.clear()
	for x: Dictionary in games:
		var g: Dictionary = x["game"]
		if x.has("local"):
			list.add_item("%s   –   THost/PHost   –   %s %d%s" % [c1(g["name"]), L.t("Spieler", "player"), race_of(x), L.t("   –   TRN vorhanden", "   –   TRN there") if trn_of(x) != "" else ""])
			continue
		var here := have(x)
		list.add_item("%s   –   %s %d   –   %s   –   %s%s" % [c1(g.get("name")), L.t("Zug", "turn"), int(g.get("turn", 0)), RACES[clampi(int(x["player"].get("raceid", 0)), 0, 12)],
			c1(g.get("timetohost", g.get("timetohostshort", ""))), "" if here < 0 else L.t("   –   hier: Zug %d", "   –   here: turn %d") % here])
	if s.size() > 0 and s[0] < list.item_count:
		list.select(s[0])


func c1(v: Variant) -> String:
	return "" if v == null else str(v).strip_edges()


func chosen() -> Dictionary:
	var s := list.get_selected_items()
	if s.is_empty():
		note.text = L.t("Bitte zuerst ein Spiel wählen.", "Please choose a game first.")
		return {}
	return games[s[0]]


func files_in(d: String) -> PackedStringArray:
	return DirAccess.get_files_at(d) if DirAccess.dir_exists_absolute(d) else PackedStringArray()


func dir_of(x: Dictionary) -> String:
	return ROOT.path_join(str(x["game"]["id"]) if x.has("local") else str(int(x["game"].get("id", 0))))


## the turn that lies here (-1 = none)
func have(x: Dictionary) -> int:
	var f := dir_of(x).path_join("web_turn.txt")
	return int(FileAccess.get_file_as_string(f)) if FileAccess.file_exists(f) else -1


## the number VPA64 wants: the race, as in the names of the files of the turn
func race_of(x: Dictionary) -> int:
	if x.has("local"):
		return int(x["player"]["raceid"])
	for f in files_in(dir_of(x)):
		var n := f.to_lower()
		if n.begins_with("pdata") and n.ends_with(".dat") and n.trim_prefix("pdata").trim_suffix(".dat").is_valid_int():
			return int(n.trim_prefix("pdata"))
	return int(x["player"].get("raceid", 0))


func fetch(x: Dictionary) -> bool:
	var d := dir_of(x)
	DirAccess.make_dir_recursive_absolute(d)
	var c := await c2nu(["--dropmines=0", "unpack", str(int(x["game"]["id"]))], d, L.t("Hole den Zug …", "Fetching the turn …"))
	if c == null or int(c.get_meta("code")) != 0:
		return false
	set_have(x, int(x["game"].get("turn", 0)))
	fill()
	return true


func set_have(x: Dictionary, t: int) -> void:
	DirAccess.remove_absolute(dir_of(x).path_join("web_db.txt"))
	var f := FileAccess.open(dir_of(x).path_join("web_turn.txt"), FileAccess.WRITE)
	f.store_string(str(t))
	f.close()


func play() -> void:
	var x := chosen()
	if x.is_empty() or busy:
		return
	if not x.has("local") and have(x) != int(x["game"].get("turn", 0)) and not await fetch(x):
		return
	note.text = L.t("Starte VPA64 …", "Starting VPA64 …")
	var core := core_for(x)
	var scr := GPVpaScreen.new()
	scr.lw = GPVpaScreen.logical_width(Vector2i(size))
	page.visible = false
	add_child(scr)
	var code: int = await scr.run(core, [str(race_of(x)), "game"], "/vpa64", "/vpa64")
	scr.queue_free()
	page.visible = true
	fill()
	if core.error() == "" and x.has("local"):
		note.text = L.t("VPA64 beendet. Mit „TRN speichern“ bekommst du die Datei für den Spielserver.", "VPA64 has ended. “Save TRN” gives you the file for the game server.")
		return
	note.text = L.t("VPA64 beendet. Mit „Zug senden“ gehen deine Befehle an planets.nu.", "VPA64 has ended. “Send the turn” brings your orders to planets.nu.") if core.error() == "" else "VPA64: " + core.error()
	add_log("vpa64: %d" % code)


func ask(text: String, yes: String, then: Callable, more: Control = null) -> void:
	var d := ConfirmationDialog.new()
	d.title = "GodPlanets"
	if more == null:
		d.dialog_text = text
		d.dialog_autowrap = true
	else:
		var v := VBoxContainer.new()
		label(v, text).custom_minimum_size.x = 440
		v.add_child(more)
		d.add_child(v)
	d.min_size = Vector2i(460, 0)
	d.ok_button_text = yes
	d.cancel_button_text = L.t("Abbrechen", "Cancel")
	d.confirmed.connect(then)
	d.visibility_changed.connect(func(): if not d.visible: d.queue_free())
	add_child(d)
	d.popup_centered()


func ask_send() -> void:
	var x := chosen()
	if x.is_empty() or busy:
		return
	if x.has("local"):
		var t := trn_of(x)
		if t == "":
			note.text = L.t("Noch keine TRN da. Bitte zuerst spielen.", "There is no TRN yet. Please play first.")
			return
		download(t.get_file().to_lower(), t)
		note.text = L.t("TRN gespeichert. Bitte beim Spielserver hochladen.", "TRN saved. Please upload it to the game server.")
		return
	if have(x) != int(x["game"].get("turn", 0)):
		note.text = L.t("Hier liegt kein Zug, der zum Spiel passt. Bitte zuerst spielen.", "There is no turn here that belongs to the game. Please play first.")
		return
	ask(L.t("Befehle für „%s“, Zug %d, an planets.nu senden?", "Send the orders for “%s”, turn %d, to planets.nu?") % [c1(x["game"].get("name")), have(x)], L.t("Senden", "Send"), send.bind(x))


func send(x: Dictionary) -> void:
	var c := await c2nu(["maketurn"], dir_of(x), L.t("Sende den Zug …", "Sending the turn …"))
	if c != null and int(c.get_meta("code")) == 0:
		note.text = L.t("Es gab nichts Neues zu senden.", "There was nothing new to send.") if "Nothing changed" in "\n".join(c.get_meta("lines")) else L.t("Zug gesendet.", "Turn sent.")


func ask_fetch() -> void:
	var x := chosen()
	if x.is_empty() or busy:
		return
	if x.has("local"):
		import_files()
		return
	if have(x) < 0:
		fetch(x)
		return
	ask(L.t("Den Zug neu holen? Was du seit dem letzten Senden geändert hast, geht verloren.", "Fetch the turn again? What you changed since you last sent it is lost."), L.t("Neu holen", "Fetch"), func(): fetch(x))


func online() -> bool:
	return str(GPWebC2Nu.access.get("apikey", "")) != ""


func core_for(x: Dictionary) -> GPWebCore:
	var core := GPWebCore.new()
	core.game_dir = dir_of(x)
	core.own_dir = OWN
	return core


## the buttons say what they do for the chosen game
func names() -> void:
	var s := list.get_selected_items()
	var local: bool = not online() if s.is_empty() else games[s[0]].has("local")
	b_send.text = L.t("TRN speichern", "Save TRN") if local else L.t("Zug senden", "Send the turn")
	b_fetch.text = L.t("RST einlesen", "Read RST") if local else L.t("Zug neu holen", "Fetch again")
	b_catch.visible = not local


# ---------------------------------------------------------------- THost, PHost: the turn comes as RST and goes as TRN

func local_games() -> Array:
	var r: Array = []
	for d in DirAccess.get_directories_at(ROOT):
		var j: Variant = JSON.parse_string(FileAccess.get_file_as_string(ROOT.path_join(d).path_join("web_game.json"))) if FileAccess.file_exists(ROOT.path_join(d).path_join("web_game.json")) else null
		if j is Dictionary:
			r.append({"local": true, "game": {"id": d, "name": str(j.get("name", d))}, "player": {"raceid": int(j.get("player", 1))}})
	return r


func trn_of(x: Dictionary) -> String:
	for f in files_in(dir_of(x)):
		if f.to_lower() == "player%d.trn" % race_of(x):
			return dir_of(x).path_join(f)
	return ""


func ask_new() -> void:
	if busy:
		return
	var v := VBoxContainer.new()
	var n := LineEdit.new()
	n.placeholder_text = L.t("Name des Spiels", "Name of the game")
	v.add_child(n)
	var p := SpinBox.new()
	p.min_value = 1
	p.max_value = 11
	p.prefix = L.t("Spieler", "Player")
	v.add_child(p)
	ask(L.t("THost- oder PHost-Spiel anlegen", "Create a THost or PHost game"), L.t("Anlegen", "Create"), func():
		var i := 1
		while DirAccess.dir_exists_absolute(ROOT.path_join("h%d" % i)):
			i += 1
		var d := ROOT.path_join("h%d" % i)
		DirAccess.make_dir_recursive_absolute(d)
		var f := FileAccess.open(d.path_join("web_game.json"), FileAccess.WRITE)
		f.store_string(JSON.stringify({"name": n.text.strip_edges() if n.text.strip_edges() != "" else "Spiel %d" % i, "player": int(p.value)}))
		f.close()
		games = games.filter(func(x): return not x.has("local")) + local_games()
		fill()
		for k in games.size():
			if str(games[k]["game"]["id"]) == "h%d" % i:
				list.select(k)
		names()
		note.text = L.t("Jetzt mit „Import“ das Spiel einlesen: ZIP des Spielordners oder die einzelnen Dateien, auch die RST.", "Now read the game with “Import”: a ZIP of the game folder or the single files, the RST too."), v)


# ---------------------------------------------------------------- missing turns

func ask_catchup() -> void:
	var x := chosen()
	if x.is_empty() or busy:
		return
	var cur := int(x["game"].get("turn", 0))
	var a := SpinBox.new()
	a.min_value = 1
	a.max_value = maxi(cur, 1)
	a.value = clampi(from_turn(x), 1, maxi(cur, 1))
	a.prefix = L.t("ab Zug", "from turn")
	ask(L.t("Jeden Zug bis %d holen und in VPA64 einlesen, der älteste zuerst? Was du seit dem letzten Senden geändert hast, geht verloren.", "Fetch every turn up to %d and read it into VPA64, the oldest first? What you changed since you last sent it is lost.") % cur,
		L.t("Nachholen", "Catch up"), func(): catchup(x, int(a.value), cur), a)


## the first turn that is probably missing
func from_turn(x: Dictionary) -> int:
	var f := dir_of(x).path_join("web_db.txt")			# the turn of the data base that was imported
	var t := int(FileAccess.get_file_as_string(f)) if FileAccess.file_exists(f) else int(nu_ini(dir_of(x)).get("turn", "0"))
	return t + 1 if t > 0 and t < int(x["game"].get("turn", 0)) else maxi(t, 1)


func catchup(x: Dictionary, a: int, cur: int) -> void:
	var d := dir_of(x)
	DirAccess.make_dir_recursive_absolute(d)
	for t in range(a, cur + 1):
		DirAccess.remove_absolute(d.path_join("web_turn.txt"))		# until the current turn is here again
		var args := ["--dropmines=0", "unpack", str(int(x["game"]["id"]))]
		if t != cur:
			args.append(str(t))
		var c := await c2nu(args, d, L.t("Hole Zug %d von %d …", "Fetching turn %d of %d …") % [t, cur])
		if c == null or int(c.get_meta("code")) != 0:
			note.text = L.t("Zug %d kam nicht. Bis dahin ist alles eingelesen; „Spielen“ holt den aktuellen Zug.", "Turn %d did not come. Everything before it is read; “Play” fetches the current turn.") % t
			fill()
			return
		var core := core_for(x)
		core.start("", PackedStringArray([str(race_of(x)), "game", "/B"]), "", "")
		busy = true
		while core.is_running():
			await get_tree().process_frame
		busy = false
		if core.exit_code() != 0:
			add_log(core.take_output().get_string_from_ascii())
			note.text = L.t("VPA64 hat Zug %d nicht eingelesen (%d).", "VPA64 did not read turn %d (%d).") % [t, core.exit_code()]
			fill()
			return
		add_log(L.t("Zug %d eingelesen", "Turn %d read") % t)
	set_have(x, cur)
	fill()
	note.text = L.t("Fertig: Züge %d bis %d sind in VPA64.", "Done: turns %d to %d are in VPA64.") % [a, cur]


# ---------------------------------------------------------------- export and import

## never leaves or enters: the access to the account and what c2nu keeps of the server
func private_file(f: String) -> bool:
	var n := f.to_lower()
	return n.begins_with("c2") and n.get_extension() in ["ini", "bak", "gz", "txt"] and n != "c2flow.txt" or n.begins_with("web_")


## VPA's own memory: data base, notes, markers, settings - not the files of the turn
func own_file(f: String) -> bool:
	var n := f.to_lower()
	return n != "vpa64nu.ini" and (n.begins_with("vpa64") or n in ["map.ini", "vpaaddon.ini", "randmax.ini"])


func download(name_: String, file: String) -> void:
	JavaScriptBridge.get_interface("GP").save(name_, Marshalls.raw_to_base64(FileAccess.get_file_as_bytes(file)))


func save_zip() -> void:
	var x := chosen()
	if x.is_empty() or busy:
		return
	var d := dir_of(x)
	var z := ZIPPacker.new()
	if files_in(d).size() == 0 or z.open("user://save.zip") != OK:
		note.text = L.t("Hier liegt noch nichts.", "There is nothing here yet.")
		return
	var all := {}
	for f in files_in(d):
		if not private_file(f):
			all[f] = d.path_join(f)
	if FileAccess.file_exists(OWN.path_join("VPA64.INI")):
		all["vpa64/VPA64.INI"] = OWN.path_join("VPA64.INI")			# settings of VPA64 for all games
	for f: String in all:
		z.start_file(f)
		z.write_file(FileAccess.get_file_as_bytes(all[f]))
		z.close_file()
	z.close()
	var t := have(x)
	download(("%s.zip" % x["game"]["id"] if x.has("local") else "NU%d%s.zip" % [int(x["game"]["id"]), "-%s%d" % [L.t("zug", "turn"), t] if t > 0 else ""]), "user://save.zip")
	DirAccess.remove_absolute("user://save.zip")
	note.text = L.t("Export fertig: %d Dateien.", "Exported: %d files.") % all.size()


## game and turn out of VPA64NU.INI -> {id, turn, ...}, keys in small letters
func nu_text(t: String) -> Dictionary:
	var r := {}
	for l in t.split("\n"):
		var p := l.split("=", true, 1)
		if p.size() == 2:
			if not r.has(p[0].strip_edges().to_lower()):
				r[p[0].strip_edges().to_lower()] = p[1].strip_edges()
	return r


func nu_ini(d: String) -> Dictionary:
	for f in files_in(d):
		if f.to_lower() == "vpa64nu.ini":
			return nu_text(FileAccess.get_file_as_bytes(d.path_join(f)).get_string_from_ascii())
	return {}


func import_files() -> void:
	var x := chosen()
	if x.is_empty() or busy:
		return
	var js: JavaScriptObject = JavaScriptBridge.get_interface("GP")
	js.pick(".zip,.ini,.db,.dat,.dis,.rst,.trn,.txt,.nm,.src,.hst")
	var s := ""
	while s == "":
		await get_tree().process_frame
		if not is_instance_valid(list) or busy:
			return
		s = str(js.picked())
	var files := {}			# small letters -> [name, bytes]
	for e: Dictionary in JSON.parse_string(s):
		var b := Marshalls.base64_to_raw(e["data"])
		if str(e["name"]).to_lower().ends_with(".zip"):
			from_zip(b, files)
		else:
			files[str(e["name"]).get_file().to_lower()] = [str(e["name"]).get_file(), b]
	for k: String in files.keys():
		if private_file(k):
			files.erase(k)
	if files.is_empty():
		note.text = L.t("Nichts eingelesen.", "Nothing was read.")
		return
	if x.has("local"):
		var n := write_all(x, files.values())
		fill()
		note.text = L.t("%d Dateien eingelesen.", "%d files read.") % n
		return
	var nu := nu_text(files["vpa64nu.ini"][1].get_string_from_ascii()) if files.has("vpa64nu.ini") else {}
	var id := str(int(x["game"]["id"]))
	var from := str(nu.get("id", ""))
	if from != "" and from != id:
		note.text = L.t("Das ist ein anderes Spiel (%s). Nichts eingelesen.", "That is another game (%s). Nothing was read.") % from
		return
	var cur := int(x["game"].get("turn", 0))
	var t := int(nu.get("turn", "0"))
	var here := int(nu_ini(dir_of(x)).get("turn", "0"))
	var full := t == cur and t > 0
	var text := (L.t("Zug %d mit allen Befehlen einlesen?", "Read turn %d with all its orders?") % t) if full else L.t("Datenbank, Notizen und Einstellungen von VPA64 einlesen? Den aktuellen Zug holt danach planets.nu.", "Read the data base, the notes and the settings of VPA64? The current turn then comes from planets.nu.")
	if here > 0:
		text += L.t(" Was hier liegt (Zug %d), wird ersetzt.", " What is here (turn %d) is replaced.") % here
	if t > 0 and here > t:
		text = L.t("ACHTUNG: Die Datei ist älter (Zug %d) als der Stand hier. ", "CAUTION: The file is older (turn %d) than what is here. ") % t + text
	ask(text, "Import", func(): take(x, files, full, t))


## all files of the folder in the ZIP that holds the game (ARCH and the like stay out), and vpa64/VPA64.INI
func from_zip(b: PackedByteArray, files: Dictionary) -> void:
	var f := FileAccess.open("user://load.zip", FileAccess.WRITE)
	f.store_buffer(b)
	f.close()
	var z := ZIPReader.new()
	if z.open("user://load.zip") == OK:
		var count := {}
		for n in z.get_files():
			if not n.ends_with("/") and n.get_extension().to_lower() in ["dat", "db", "dis", "rst", "nm"]:
				count[n.get_base_dir()] = int(count.get(n.get_base_dir(), 0)) + 1
		var best := ""
		for d: String in count:
			if int(count[d]) > int(count.get(best, 0)):
				best = d
		for n in z.get_files():
			if not n.ends_with("/") and not private_file(n.get_file()) and (n.get_base_dir() == best or n.to_lower().ends_with("vpa64/vpa64.ini")):
				files[n.get_file().to_lower()] = [n.get_file(), z.read_file(n)]
		z.close()
	DirAccess.remove_absolute("user://load.zip")


## writes the files over those of the same name, large and small letters do not matter
func write_all(x: Dictionary, files: Array) -> int:
	var d := dir_of(x)
	DirAccess.make_dir_recursive_absolute(d)
	var there := {}
	for f in files_in(d):
		there[f.to_lower()] = f
	for e: Array in files:
		var low := str(e[0]).to_lower()
		if there.has(low):
			DirAccess.remove_absolute(d.path_join(there[low]))
		var f := FileAccess.open(OWN.path_join("VPA64.INI") if low == "vpa64.ini" else d.path_join(e[0]), FileAccess.WRITE)
		if f != null:
			f.store_buffer(e[1])
			f.close()
	return files.size()


func take(x: Dictionary, files: Dictionary, full: bool, t: int) -> void:
	var some := files.values() if full else files.values().filter(func(e): return own_file(e[0]))
	if some.is_empty():
		note.text = L.t("Darin ist nichts von VPA64.", "There is nothing of VPA64 in it.")
		return
	if full:
		# what the server has, for the comparison when sending; the orders come from the file
		var c := await c2nu(["rst", str(int(x["game"]["id"]))], dir_made(x), L.t("Hole den Stand von planets.nu …", "Fetching the state of planets.nu …"))
		if c == null or int(c.get_meta("code")) != 0:
			return
	var n := write_all(x, some)
	if full:
		set_have(x, t)
	else:
		DirAccess.remove_absolute(dir_of(x).path_join("web_turn.txt"))
		if t > 0:
			var f := FileAccess.open(dir_of(x).path_join("web_db.txt"), FileAccess.WRITE)
			f.store_string(str(t))
			f.close()
	fill()
	note.text = L.t("%d Dateien eingelesen.", "%d files read.") % n
	var cur := int(x["game"].get("turn", 0))
	if not full and t > 0 and t < cur - 1:
		note.text += L.t(" Es fehlen die Züge %d bis %d: „Fehlende Züge (#)“.", " Turns %d to %d are missing: “Missing turns (#)”.") % [t + 1, cur - 1]


func dir_made(x: Dictionary) -> String:
	DirAccess.make_dir_recursive_absolute(dir_of(x))
	return dir_of(x)


func _unhandled_key_input(e: InputEvent) -> void:
	if e is InputEventKey and e.pressed and e.unicode == 35 and page.visible and is_instance_valid(list) and not busy:		# '#', as in the suite
		ask_catchup()
