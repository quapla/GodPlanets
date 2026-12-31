# VPA64 Suite (C) 2026 by Steffen Frey.
# This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
# If a copy of the MPL was not distributed with this file, You can obtain one at
# https://mozilla.org/MPL/2.0/.
extends Control
## VPA64 Suite - the window.  Left the games, right the selected game with
## its steps (fetch, optimise, play, upload, mark done), below what the
## programs said.  The guide and the settings editor open over the window.

const C_BG := Color("#0d1320")
const C_PANEL := Color("#111a2b")
const C_CARD := Color("#141e31")
const C_LINE := Color("#1f2a40")
const C_TEXT := Color("#e6ecf5")
const C_DIM := Color("#8a97ad")
const C_ACCENT := Color("#4a7af0")
const C_GREEN := Color("#2a9a68")
const C_GOLD := Color("#ffd27a")
const C_RED := Color("#ff9b8a")
const C_OK := Color("#7fdca7")
const VERSION := "0.60"               ## GodPlanets: last window suite of VPA64 taken over
var app_version := str(ProjectSettings.get_setting("application/config/version", "?"))   ## shown in title, heading and About
var app_shown := app_version + (" · Stand %d" % ProjectSettings.get_setting("application/config/stand") if int(ProjectSettings.get_setting("application/config/stand", 0)) > 0 else "")		# 1.0.49: updates of one version; 0 = finished
const SLEEP_GAP_S := 60.0            ## 0.56: a pause of _process longer than this = the PC slept

var sel: int = 0                     ## index into Suite.games
var runner := Runner.new()
var checker := Runner.new()
var busy := false
var playing := false                  ## 0.58: busy only because VPA64 runs: the server may be asked
var stop_check := false               ## 0.58: end the check after the current question
var checking := false                 ## 0.58: _check_all is under way
var _err_logged := {}                 ## 0.58: game number -> last error of the server check in the log
const CHECK_LIMIT_S := 55             ## 0.58: one question to the server is ended after this time
var check_limit_s := CHECK_LIMIT_S   ## for tests
var last_check_ms: int = -1          ## 0.56: kept for "asked at"; the due check uses the wall clock
var last_check_unix: float = -1.0    ## 0.56: wall clock of the last server check
var _last_tick_unix: float = 0.0     ## 0.56: wall clock of the last _process (sleep detection)
var overlay: Control = null

# widgets
var root_box: HBoxContainer
var list_box: VBoxContainer
var check_label: Label
var head_sub: Label
var head_title: Label
var head_host: Label
var head_host_name: Label
var cards: Dictionary = {}
var step_buttons: Array = []
var extra_box: HFlowContainer
var progress: ProgressBar
var status_label: Label
var log_view: RichTextLabel
var hint_label: Label
var helps_btn: Button = null           ## 0.55
var extra_btn: Dictionary = {}       ## 0.52: the extra buttons by key
var last_output: String = ""         ## 0.53: what the last program of run() printed
var vpa_screen: GPVpaScreen = null   ## GodPlanet: the built-in VPA64 while it runs


func _ready() -> void:
	theme = _make_theme(Suite.gui_font)
	get_window().title = "GodPlanets V" + app_shown		# 0.56
	if Suite.mobile():
		_mobile_scale()
		get_window().size_changed.connect(_mobile_scale)
	else:
		get_window().min_size = Vector2i(900, 600)
	if Suite.dry_run:
		get_window().title += L.t("   (Probelauf: Befehle werden nur angezeigt)", "   (dry run: commands are only shown)")
	get_tree().auto_accept_quit = false	# GodPlanet: see _notification
	L.changed.connect(_build)
	_build()
	var bank := Timer.new()			# 1.0.49: the countdown of the Home Sector
	bank.wait_time = 15
	bank.autostart = true
	bank.timeout.connect(_bank_tick)
	add_child(bank)
	if GPBuiltin.old_core() != "":
		log_add(GPBuiltin.old_core_text(), C_RED)
		_show_old_core.call_deferred()
	if Suite.first_start:
		_ask_language()
	elif Suite.private_dir and not FileAccess.file_exists(OS.get_user_data_dir().path_join("no_folder")):
		_ask_folder.call_deferred()


## phone: about 600 dots high, so that the texts can be read
func _mobile_scale() -> void:
	if vpa_screen != null:
		return
	var w := get_window()
	w.content_scale_factor = maxf(1.0, mini(w.size.x, w.size.y) / 600.0)
	_safe_edges.call_deferred()


## the camera hole and the round corners stay free
func _safe_edges() -> void:
	if root_box == null or OS.get_name() != "Android":
		return
	var k := get_window().content_scale_factor
	var r := DisplayServer.get_display_safe_area()
	if r.size.x < get_window().size.x / 2:
		return
	for c in [root_box, overlay]:
		if c != null and is_instance_valid(c):
			c.offset_left = r.position.x / k
			c.offset_top = r.position.y / k
			c.offset_right = -(get_window().size.x - r.end.x) / k
			c.offset_bottom = -(get_window().size.y - r.end.y) / k


## a dialog never larger than the screen
func _fit(v: Vector2i) -> Vector2i:
	if not Suite.mobile():
		return v
	var s := get_viewport().get_visible_rect().size
	return Vector2i(mini(v.x, int(s.x) - 40), mini(v.y, int(s.y) - 70))


## 1.0.1: the library of VPA is from another version
func _show_old_core() -> void:
	var d := AcceptDialog.new()
	d.title = "GodPlanets"
	d.dialog_text = GPBuiltin.old_core_text()
	d.dialog_autowrap = true
	d.min_size = Vector2i(620, 200)
	add_child(d)
	d.confirmed.connect(d.queue_free)
	d.canceled.connect(d.queue_free)
	d.popup_centered()


## GodPlanet: the built-in VPA64 would end with the suite - end it there first
func _notification(what: int) -> void:
	if what == NOTIFICATION_APPLICATION_RESUMED and is_inside_tree() and Suite.private_dir:
		_folder_granted.call_deferred()
	if what == NOTIFICATION_WM_CLOSE_REQUEST and is_inside_tree():
		if vpa_screen != null:
			log_add(L.t("VPA64 läuft noch – erst dort beenden.", "VPA64 is still running – end it there first."), C_GOLD)
			vpa_screen.get_window().grab_focus()
		else:
			get_tree().quit()


## the colours change with the time, too (2 hours before the host run)
var _lights_shown := ""
var _lights_at := 0

func _lights_now() -> String:
	var s := ""
	for g in Suite.games:
		s += Suite.light(g) + ","
	return s


func _process(_d: float) -> void:
	if list_box != null and Time.get_ticks_msec() - _lights_at > 30000:
		_lights_at = Time.get_ticks_msec()
		if _lights_now() != _lights_shown:
			_fill_list()
	if runner.running:
		progress.value = fmod(Time.get_ticks_msec() / 12.0, 100.0)
		status_label.text = status_label.get_meta("base", "") + "  " + str(runner.elapsed_s()) + " s"
	# 0.56: energy saving - the suite runs in low processor mode and never asks
	# Windows to stay awake (no wake timers, keep_screen_on=false).  While the
	# PC sleeps nothing is polled; a jump of the wall clock between two frames
	# means it slept, and the due server check runs right away.
	var now := Time.get_unix_time_from_system()
	if _last_tick_unix > 0.0 and now - _last_tick_unix > SLEEP_GAP_S:
		if Suite.auto_check_min > 0:
			log_add(L.t("Zurück aus dem Ruhezustand (%d min) – frage die Server jetzt.", "Back from sleep (%d min) – asking the servers now.") % int((now - _last_tick_unix) / 60.0), C_DIM)
			last_check_unix = -1.0
	_last_tick_unix = now
	if Suite.auto_check_min > 0 and not checking and (not busy or playing):		# 0.58: also with VPA64, the guide or the settings open
		if last_check_unix < 0.0 or now - last_check_unix > Suite.auto_check_min * 60.0 or now < last_check_unix:
			_check_all()


# ================================================================ theme

func _box(bg: Color, border: Color = Color(0, 0, 0, 0), radius: int = 10, pad: int = 12) -> StyleBoxFlat:
	var s := StyleBoxFlat.new()
	s.bg_color = bg
	s.border_color = border
	s.set_border_width_all(1 if border.a > 0 else 0)
	s.set_corner_radius_all(radius)
	s.content_margin_left = pad
	s.content_margin_right = pad
	s.content_margin_top = pad * 0.7
	s.content_margin_bottom = pad * 0.7
	return s


func _make_theme(fs: int) -> Theme:
	var t := Theme.new()
	t.default_font_size = fs
	t.set_color("font_color", "Label", C_TEXT)
	t.set_color("font_color", "Button", C_TEXT)
	t.set_color("font_hover_color", "Button", Color.WHITE)
	t.set_color("font_pressed_color", "Button", Color.WHITE)
	t.set_color("font_disabled_color", "Button", Color("#5d6a80"))
	t.set_stylebox("normal", "Button", _box(Color("#1a2438"), Color("#2c3a55"), 8, 14))
	t.set_stylebox("hover", "Button", _box(Color("#22304a"), Color("#3a4c70"), 8, 14))
	t.set_stylebox("pressed", "Button", _box(Color("#2a3a5a"), C_ACCENT, 8, 14))
	t.set_stylebox("disabled", "Button", _box(Color("#151d2c"), Color("#1f2a40"), 8, 14))
	t.set_stylebox("focus", "Button", _box(Color(0, 0, 0, 0), C_ACCENT, 8, 14))
	t.set_stylebox("panel", "PanelContainer", _box(C_PANEL, C_LINE, 12, 16))
	t.set_stylebox("normal", "LineEdit", _box(Color("#0b111c"), Color("#2c3a55"), 6, 8))
	t.set_stylebox("focus", "LineEdit", _box(Color("#0b111c"), C_ACCENT, 6, 8))
	t.set_color("font_color", "LineEdit", C_TEXT)
	t.set_stylebox("background", "ProgressBar", _box(C_LINE, Color(0, 0, 0, 0), 4, 0))
	t.set_stylebox("fill", "ProgressBar", _box(C_ACCENT, Color(0, 0, 0, 0), 4, 0))
	t.set_color("default_color", "RichTextLabel", C_TEXT)
	t.set_icon("unchecked", "CheckBox", _check_icon(false, fs))		# 1.0.29: the one of Godot is dark on dark
	t.set_icon("checked", "CheckBox", _check_icon(true, fs))
	t.set_stylebox("panel", "AcceptDialog", _box(C_PANEL, C_LINE, 10, 16))
	return t


func _check_icon(on: bool, n: int) -> ImageTexture:
	var img := Image.create(n, n, false, Image.FORMAT_RGBA8)
	img.fill(C_TEXT)
	img.fill_rect(Rect2i(2, 2, n - 4, n - 4), Color("#0b111c"))
	if on:
		img.fill_rect(Rect2i(4, 4, n - 8, n - 8), C_OK)
	return ImageTexture.create_from_image(img)


func _label(text: String, size: int = 0, color: Color = C_TEXT) -> Label:
	var l := Label.new()
	l.text = text
	l.add_theme_color_override("font_color", color)
	if size > 0:
		l.add_theme_font_size_override("font_size", size)
	return l


func _button(text: String, cb: Callable, color: Color = Color(0, 0, 0, 0)) -> Button:
	var b := Button.new()
	b.text = text
	b.pressed.connect(cb)
	b.custom_minimum_size.y = 38 if Suite.mobile() else 44
	if color.a > 0:
		b.add_theme_stylebox_override("normal", _box(color.darkened(0.35), color, 8, 14))
		b.add_theme_stylebox_override("hover", _box(color.darkened(0.2), color.lightened(0.2), 8, 14))
	return b


# ================================================================ layout

func _build() -> void:
	for c in get_children():
		if c != overlay and not (c is Window):		# 0.55: open menus and dialogs stay (the server check rebuilds the page)
			c.queue_free()
	var bg := ColorRect.new()
	bg.color = C_BG
	bg.set_anchors_preset(Control.PRESET_FULL_RECT)
	add_child(bg)
	move_child(bg, 0)
	root_box = HBoxContainer.new()
	root_box.set_anchors_preset(Control.PRESET_FULL_RECT)
	root_box.add_theme_constant_override("separation", 0)
	add_child(root_box)
	if Suite.mobile():
		_safe_edges.call_deferred()
	if overlay != null:
		move_child(overlay, get_child_count() - 1)

	# ---- left: the games
	var side := PanelContainer.new()
	side.custom_minimum_size.x = 320
	side.add_theme_stylebox_override("panel", _box(Color("#0f1726"), C_LINE, 0, 18))
	root_box.add_child(side)
	var sv := VBoxContainer.new()
	sv.add_theme_constant_override("separation", 6 if Suite.mobile() else 10)
	side.add_child(sv)
	var title_row := HBoxContainer.new()
	title_row.add_child(_label("GodPlanets", int(Suite.gui_font * 1.4)))
	var ver := _label("  V" + app_shown, 0, C_DIM)
	ver.size_flags_vertical = Control.SIZE_SHRINK_END
	title_row.add_child(ver)
	sv.add_child(title_row)
	var n_new := 0
	for g in Suite.games:
		if Suite.new_turn_there(g):
			n_new += 1
	sv.add_child(_label(L.t("Spiele: %d · neue Züge: %d", "games: %d · new turns: %d") % [Suite.games.size(), n_new], 0, C_DIM))
	var scroll := ScrollContainer.new()
	scroll.size_flags_vertical = Control.SIZE_EXPAND_FILL
	scroll.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED
	sv.add_child(scroll)
	list_box = VBoxContainer.new()
	list_box.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	list_box.add_theme_constant_override("separation", 8)
	scroll.add_child(list_box)
	_fill_list()
	check_label = _label("", int(Suite.gui_font * 0.8), C_DIM)
	check_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	sv.add_child(check_label)
	_update_check_label()
	var row1 := HBoxContainer.new()
	sv.add_child(row1)
	var nb := _button(L.t("+ Neues Spiel", "+ New game"), _new_game_dialog)
	nb.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row1.add_child(nb)
	row1.add_child(_button(L.t("Jetzt fragen", "Ask now"), _ask_now))
	var row1b := HBoxContainer.new()		# 1.0.29: hand over a game as one file
	sv.add_child(row1b)
	for e in [[L.t("Importieren", "Import"), _import_dialog], [L.t("Exportieren", "Export"), _export_dialog]]:
		var ib := _button(e[0], e[1])
		ib.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		row1b.add_child(ib)
	var row2 := HBoxContainer.new()
	sv.add_child(row2)
	var sb := _button(L.t("Einstellungen", "Settings"), _open_settings.bind(Suite.ini_path(), "VPA64SUITE.INI.cat", ""))
	sb.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row2.add_child(sb)
	var hb := _button(L.t("Anleitung", "Guide"), _open_guide)
	hb.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row2.add_child(hb)
	# 0.53: the collection of help files (was Alt-F1 in VPA) next to the language
	var row3 := HBoxContainer.new()
	sv.add_child(row3)
	var hf := _button(L.t("Hilfen …", "Help files …"), _helps_menu)
	helps_btn = hf
	hf.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row3.add_child(hf)
	var lb := _button(L.t("Language: English", "Sprache: Deutsch"), _toggle_lang)
	lb.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row3.add_child(lb)
	# GodPlanet: [S] and [C] of the console suite; the credits with the licences
	var row4 := HBoxContainer.new()
	sv.add_child(row4)
	var stb := _button(L.t("Statistik", "Statistics"), _statistics)
	stb.tooltip_text = L.t("Mitspieler: mit wem du schon gespielt hast", "Players: who you have played with before")
	stb.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row4.add_child(stb)
	var chb := _button(L.t("Prüfen", "Check"), _check_setup)
	chb.tooltip_text = L.t("Einstellungen prüfen", "Check the settings")
	chb.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row4.add_child(chb)
	var abb := _button(L.t("Über …", "About …"), _about_dialog)
	abb.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row4.add_child(abb)

	# ---- right: the selected game
	var main := MarginContainer.new()
	main.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	for s in ["left", "right", "top", "bottom"]:
		main.add_theme_constant_override("margin_" + s, 12 if Suite.mobile() else 26)
	root_box.add_child(main)
	var mv := VBoxContainer.new()
	mv.add_theme_constant_override("separation", 8 if Suite.mobile() else 16)
	if Suite.mobile():					# the report below the buttons is reached by scrolling
		var ms := ScrollContainer.new()
		ms.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED
		mv.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		mv.size_flags_vertical = Control.SIZE_EXPAND_FILL
		main.add_child(ms)
		var mm := MarginContainer.new()
		mm.add_theme_constant_override("margin_right", 12)
		mm.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		mm.size_flags_vertical = Control.SIZE_EXPAND_FILL
		ms.add_child(mm)
		mm.add_child(mv)
	else:
		main.add_child(mv)
	var headline := HBoxContainer.new()
	mv.add_child(headline)
	var hl := VBoxContainer.new()
	hl.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	headline.add_child(hl)
	head_sub = _label("", 0, C_DIM)
	hl.add_child(head_sub)
	head_title = _label("", int(Suite.gui_font * 2.0))
	hl.add_child(head_title)
	var hr := VBoxContainer.new()
	headline.add_child(hr)
	head_host_name = _label(L.t("Nächster Hostlauf", "Next host run"), 0, C_DIM)
	head_host_name.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	hr.add_child(head_host_name)
	head_host = _label("", int(Suite.gui_font * 1.5), C_GOLD)
	head_host.horizontal_alignment = HORIZONTAL_ALIGNMENT_RIGHT
	hr.add_child(head_host)

	var grid := GridContainer.new()
	grid.columns = 4
	grid.add_theme_constant_override("h_separation", 12)
	mv.add_child(grid)
	cards.clear()
	for k in [["turn", L.t("Zug", "Turn")], ["status", L.t("Status", "Status")], ["server", L.t("Server", "Server")], ["msg", L.t("Nachrichten", "Messages")]]:
		var pc := PanelContainer.new()
		pc.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		grid.add_child(pc)
		var cv := VBoxContainer.new()
		pc.add_child(cv)
		cv.add_child(_label(k[1], int(Suite.gui_font * 0.8), C_DIM))
		var v := _label("", int(Suite.gui_font * 1.3))
		v.clip_text = true
		cv.add_child(v)
		cards[k[0]] = v

	var steps := PanelContainer.new()
	mv.add_child(steps)
	var stv := VBoxContainer.new()
	stv.add_theme_constant_override("separation", 6 if Suite.mobile() else 12)
	steps.add_child(stv)
	var sth := HBoxContainer.new()
	stv.add_child(sth)
	var stl := _label(L.t("Dein Zug", "Your turn"))
	stl.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	sth.add_child(stl)
	sth.add_child(_button(L.t("Alles der Reihe nach", "All in a row"), _act.bind("all"), C_GREEN))
	var sg := GridContainer.new()
	sg.columns = 4							# 0.60: the planets are set by VPA64 itself (Alt-R)
	sg.add_theme_constant_override("h_separation", 10)
	stv.add_child(sg)
	step_buttons.clear()
	for s in [["fetch", L.t("1 · Zug holen", "1 · Fetch turn")],
			["play", L.t("2 · Spielen und hochladen", "2 · Play and upload")], ["upload", L.t("3 · Hochladen", "3 · Upload")],
			["ready", L.t("4 · Zug fertig melden", "4 · Mark turn done")]]:
		var b := _button(s[1], _act.bind(s[0]), C_ACCENT if s[0] == "play" else Color(0, 0, 0, 0))
		b.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		b.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		b.custom_minimum_size.y = 56
		sg.add_child(b)
		step_buttons.append(b)
	var pr := HBoxContainer.new()
	stv.add_child(pr)
	progress = ProgressBar.new()
	progress.show_percentage = false
	progress.custom_minimum_size = Vector2(200, 10)
	progress.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	progress.size_flags_vertical = Control.SIZE_SHRINK_CENTER
	progress.value = 0
	pr.add_child(progress)
	status_label = _label(L.t("Bereit.", "Ready."), int(Suite.gui_font * 0.85), C_DIM)
	status_label.custom_minimum_size.x = 380
	pr.add_child(status_label)
	hint_label = _label("", int(Suite.gui_font * 0.85), C_GOLD)
	hint_label.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	stv.add_child(hint_label)

	extra_box = HFlowContainer.new()
	extra_box.add_theme_constant_override("h_separation", 8)
	extra_box.add_theme_constant_override("v_separation", 8)
	mv.add_child(extra_box)
	for e in [["messages", L.t("Nachrichten lesen", "Read messages")], ["ai", L.t("KI-Prüfung", "AI check")], ["vcrsim", L.t("Kampfsimulator", "Combat simulator")], ["catchup", L.t("# Fehlende Züge nachholen", "# Catch up on missing turns")],
			["login", L.t("An-/Ummelden", "Log in / switch account")], ["backup", L.t("Sicherung jetzt", "Backup now")],
			["list", L.t("Spieleliste vom Server", "Server game list")], ["players", L.t("Spielerprofile holen", "Fetch player profiles")],
			["game_settings", L.t("Spiel-Einstellungen", "Game settings")],
			["vpa_settings", L.t("VPA64-Einstellungen", "VPA64 settings")], ["folder", L.t("Ordner öffnen", "Open folder")],
			["remove", L.t("Aus der Liste nehmen", "Remove from list")]]:
		if Suite.mobile() and e[0] in ["folder", "vcrsim"]:
			continue
		var eb := _button(e[1], _act.bind(e[0]))
		extra_box.add_child(eb)
		extra_btn[e[0]] = eb

	var lp := PanelContainer.new()
	lp.size_flags_vertical = Control.SIZE_EXPAND_FILL
	if Suite.mobile():
		lp.custom_minimum_size.y = 170
	mv.add_child(lp)
	log_view = RichTextLabel.new()
	log_view.bbcode_enabled = true
	log_view.scroll_following = true
	log_view.selection_enabled = true
	log_view.context_menu_enabled = true	# 0.44: right click: copy / select all
	log_view.focus_mode = Control.FOCUS_CLICK	# 0.44: Ctrl-C / Ctrl-A after a click into the report
	log_view.deselect_on_focus_loss_enabled = false
	log_view.add_theme_font_size_override("normal_font_size", int(Suite.gui_font * 0.85))
	log_view.add_theme_font_override("normal_font", _mono())
	lp.add_child(log_view)
	_show_game()


func _mono() -> Font:
	var f := SystemFont.new()
	f.font_names = PackedStringArray(["Consolas", "Cascadia Mono", "DejaVu Sans Mono", "Liberation Mono", "monospace"])
	return f


## GodPlanets 1.0.14: the colours of the games (Suite.light)
const LIGHTS := {
	"new": Color("#ffffff"),
	"open": Color("#ffd84a"),
	"urgent": Color("#ff5a4a"),
	"sent": Color("#5fd38d"),
	"": Color("#9fb0c8")}


## a small envelope at the right of a game: unread = blinking, read = still, answered = with an arrow
class Envelope extends Control:
	var state := "read"

	func _ready() -> void:
		mouse_filter = Control.MOUSE_FILTER_IGNORE
		if state == "unread":
			var t := Timer.new()
			t.wait_time = 0.6
			t.autostart = true
			t.timeout.connect(func(): modulate.a = 0.15 if modulate.a > 0.5 else 1.0)
			add_child(t)

	func _draw() -> void:
		var c := {"unread": Color("#ffd84a"), "read": Color("#ffd84a"), "answered": Color("#5fd38d")}[state] as Color
		var r := Rect2(Vector2(1, 1), Vector2(size.x - 2, size.y - 2))
		if state == "answered":
			r = Rect2(Vector2(1, 1), Vector2(size.x * 0.66, size.y - 2))
			var y := size.y / 2
			draw_line(Vector2(r.end.x + 2, y), Vector2(size.x, y), c, 2.0, true)
			draw_polyline(PackedVector2Array([Vector2(size.x - 4, y - 4), Vector2(size.x, y), Vector2(size.x - 4, y + 4)]), c, 2.0, true)
		if state == "read":                                             # 1.0.17: open, as in VPA
			r = Rect2(Vector2(1, size.y * 0.36), Vector2(size.x - 2, size.y * 0.64 - 1))
			draw_polyline(PackedVector2Array([r.position, Vector2(r.get_center().x, 0), Vector2(r.end.x, r.position.y)]), c, 1.6, true)
		draw_rect(r, c, false, 1.6)
		draw_polyline(PackedVector2Array([r.position, Vector2(r.get_center().x, r.position.y + r.size.y * 0.58), Vector2(r.end.x, r.position.y)]), c, 1.6, true)


## the messages of other players: "" = none, "unread", "read" (at least one player waits for an answer), "answered".
## Public ones and the diplomacy notes of the host need no answer
func _mail_state(g: Dictionary) -> String:
	if Suite.new_msg_there(g):
		return "unread"
	var seen := Suite.seen_msg(g)
	for m in _chat(g):
		if m[3] != "O" and _msg_is_new(m, seen) and m[4] != int(g["player"]):
			return "unread"
	var by := _mail_by_player(g)
	return "" if by.is_empty() else "read" if by.values().has(false) else "answered"


## GodPlanets 1.0.17: player -> has his last private message an answer?  The same rules as MailStates in Scores.cpp:
## VPA64CHAT.TXT has the own messages without the receiver (0), VPA64CHAT.SNT or the copy in the turn messages tells it
func _mail_by_player(g: Dictionary) -> Dictionary:
	var txt := _mail_lines(g, "VPA64CHAT.TXT")
	var snt := _mail_lines(g, "VPA64CHAT.SNT")
	var out := _mail_lines(g, "VPA64CHAT.OUT")
	var own: Array = txt.filter(func(x): return x.dir == "O" and x.id > 0)
	var last := {}
	for x in txt:
		if x.dir != "I" or x.race < 1 or x.race == int(g["player"]) or x.key.begins_with("diplomaticcouncil"):
			continue
		if x.id == 0 and txt.any(func(y): return y.id > 0 and y.dir != "O" and y.race == x.race and _mail_same(x, y)):
			continue
		if not last.has(x.race) or _mail_after(x, last[x.race]):
			last[x.race] = x
	var res := {}
	for r in last:
		var to_r := func(x, y): return y.dir == "O" and y.id == 0 and y.race == r and _mail_same(x, y)
		var done: bool = out.any(func(x): return x.race == r)          # waits for the upload
		for x in txt:
			if done or x.dir != "O" or not _mail_after(x, last[r]):
				continue
			if x.id > 0:
				done = x.race == r or (x.race == 0 and (txt + snt).any(func(y): return to_r.call(x, y)))
			elif x.race == r:
				done = not own.any(func(y): return _mail_same(x, y))
		for x in snt:                                                   # sent, but not yet seen on the board
			done = done or (x.race == r and _mail_after(x, last[r]) and not own.any(func(y): return _mail_same(x, y)))
		res[r] = done
	return res


func _mail_lines(g: Dictionary, name: String) -> Array:
	var res := []
	var fn := Suite.game_path(g).path_join(name)
	if not FileAccess.file_exists(fn):
		return res
	var bias: int = Time.get_time_zone_from_system()["bias"] * 60
	for line in _cp437(FileAccess.get_file_as_bytes(fn)).split("\n"):
		var f := line.strip_edges(false, true).split("\t")
		var x := {"id": 0, "turn": 0, "date": "", "dir": "O", "race": 0, "key": ""}
		var k := 2
		if name.ends_with(".TXT"):                                      # id, turn, date, I/P/O, race, text
			if f.size() < 6:
				continue
			x.id = int(f[0]) if f[0].is_valid_int() else 0
			x.turn = int(f[1])
			x.date = f[2]
			x.dir = f[3]
			x.race = int(f[4])
			k = 5
		else:                                                           # (D date,) turn, race, text
			if f[0].begins_with("D"):                                   # local time -> UTC as in the .TXT
				x.date = Time.get_datetime_string_from_unix_time(int(Time.get_unix_time_from_datetime_string(f[0].substr(1).replace(" ", "T") + ":00")) - bias, true).substr(0, 16)
				f.remove_at(0)
			if f.size() < 3:
				continue
			x.turn = int(f[0])
			x.race = int(f[1])
		var key := ""
		for c in "".join(f.slice(k)).to_lower():
			if (c >= "a" and c <= "z") or (c >= "0" and c <= "9"):
				key += c
				if key.length() >= 200:
					break
		x.key = key
		res.append(x)
	return res


func _mail_same(a: Dictionary, b: Dictionary) -> bool:
	return a.turn == b.turn and a.key != "" and b.key != "" and (a.key.contains(b.key.substr(0, 40)) or b.key.contains(a.key.substr(0, 40)))


func _mail_after(a: Dictionary, b: Dictionary) -> bool:
	if a.id > 0 and b.id > 0:
		return a.id > b.id
	if a.turn != b.turn:
		return a.turn > b.turn
	return a.date == "" or b.date == "" or a.date >= b.date


func _fill_list() -> void:
	_lights_shown = _lights_now()
	for c in list_box.get_children():
		c.queue_free()
	if Suite.games.is_empty():
		var l := _label(L.t("Noch keine Spiele.\nMit „+ Neues Spiel“ anlegen.", "No games yet.\nCreate one with “+ New game”."), 0, C_DIM)
		list_box.add_child(l)
		return
	for i in Suite.games.size():
		var g: Dictionary = Suite.games[i]
		var b := Button.new()
		b.alignment = HORIZONTAL_ALIGNMENT_LEFT
		b.custom_minimum_size.y = 64
		b.size_flags_horizontal = Control.SIZE_EXPAND_FILL
		var badge := ""
		if Suite.new_turn_there(g):
			badge = L.t("  – NEU: Zug %d", "  – NEW: turn %d") % Suite.srv_turn[g["n"]]
		var over := _over_tag(g)
		b.text = "%s%s\n%s %s%s · %s %s · %s" % [g["title"], badge, g["host"], g["hostid"], _race_tag(g), L.t("Zug", "turn"), Suite.game_turn(g), over if over != "" else Suite.status_text(g["status"])]
		var on: bool = i == sel
		b.add_theme_stylebox_override("normal", _box(Color("#1b2b47") if on else C_CARD, C_ACCENT if on else C_LINE, 10, 14))
		b.add_theme_stylebox_override("hover", _box(Color("#20314f"), Color("#3a5a9a"), 10, 14))
		var state := Suite.light(g)
		for c in ["font_color", "font_hover_color", "font_pressed_color", "font_focus_color"]:
			b.add_theme_color_override(c, C_DIM if over == L.t("beendet", "finished") else LIGHTS[state])   # 1.0.25: finished = grey
		var mail := _mail_state(g)
		if mail != "":
			var e := Envelope.new()
			e.state = mail
			e.set_anchors_and_offsets_preset(Control.PRESET_TOP_RIGHT)
			e.offset_left = -40
			e.offset_right = -14
			e.offset_top = 10
			e.offset_bottom = 28
			b.add_child(e)
		b.pressed.connect(func(): _select(i))
		list_box.add_child(b)


func _select(i: int) -> void:
	sel = i
	_fill_list()
	_show_game()


func _game() -> Dictionary:
	if sel < 0 or sel >= Suite.games.size():
		return {}
	return Suite.games[sel]


func _show_game() -> void:
	var g := _game()
	var has := not g.is_empty()
	for b in step_buttons:
		b.disabled = not has or busy
	if step_buttons.size() == 4:			# 1.0.42: grey while the turn is not played; a click still works and asks
		step_buttons[3].modulate = Color(1, 1, 1, 0.4) if has and Suite.not_played(g) else Color.WHITE
	for b in extra_box.get_children():
		b.disabled = not has or busy
	if not has:
		head_sub.text = ""
		head_title.text = L.t("Willkommen", "Welcome")
		head_host.text = ""
		for k in cards:
			cards[k].text = "–"
		hint_label.text = L.t("Lege links mit „+ Neues Spiel“ dein erstes Spiel an. Die Anleitung erklärt jeden Schritt.",
			"Create your first game with “+ New game” on the left. The guide explains every step.")
		return
	var hostname: String = {"NU": "planets.nu", "PCC": "PlanetsCentral", "FILE": L.t("Dateien", "files")}.get(g["host"], g["host"])
	head_sub.text = "%s · %s %s" % [hostname, L.t("Spiel", "game"), g["hostid"]]
	if int(g["player"]) > 0:			# 1.0.43: not known before the first turn
		head_sub.text += " · %s %d" % [L.t("Spieler", "player"), g["player"]]
	head_title.text = g["title"]
	_profiles_hint(g)                            # 0.49
	var nh := Suite.next_host(g)
	head_host.text = nh if nh != "" else "–"
	head_host_name.text = L.t("Freie Züge", "Free turns") if Suite.home_sector(g) else L.t("Nächster Hostlauf", "Next host run")		# 1.0.49
	cards["turn"].text = Suite.game_turn(g)
	cards["status"].text = Suite.status_text(g["status"])
	cards["status"].add_theme_color_override("font_color", LIGHTS[Suite.light(g)])
	cards["server"].text = str(Suite.srv_turn.get(g["n"], "–")) if g["host"] == "NU" else "–"
	cards["msg"].text = L.t("neu", "new") if Suite.new_msg_there(g) else "–"
	var hint := ""
	if Suite.new_turn_there(g):
		hint = L.t("Auf planets.nu liegt Zug %d bereit – „Alles der Reihe nach“ holt und startet ihn.", "Turn %d is ready on planets.nu – “All in a row” fetches and starts it.") % Suite.srv_turn[g["n"]]
	elif g["status"] in ["geaendert", "geaendert-fertig"]:
		hint = L.t("In VPA64 wurde seit dem letzten Hochladen etwas geändert – „3 · Hochladen“.", "Something changed in VPA64 since the last upload – “3 · Upload”.")
	elif g["host"] == "NU" and g["status"] in ["gespielt", "ueberarbeitet", "gesendet"]:
		hint = L.t("Hochgeladen, aber noch nicht fertig gemeldet – „4 · Zug fertig melden“.", "Uploaded, but not marked done yet – “4 · Mark turn done”.")
		if Suite.home_sector(g) and Suite.turn_bank(g)["free"] == 0:			# 1.0.49
			hint = L.t("Hochgeladen. Kein Zug frei, der nächste kommt in %d Minuten – dann „4 · Zug fertig melden“.", "Uploaded. No turn is free, the next one comes in %d minutes – then “4 · Mark turn done”.") % Suite.turn_bank(g)["wait"]
	var no_access: bool = not Suite.has_access(g)		# 0.53: an access key must be in the file
	if hint == "" and no_access:
		hint = L.t("Noch kein Zugang – „An-/Ummelden“.", "No access yet – “Log in / switch account”.")
	hint_label.text = hint
	# 0.53: log in again or switch the account at any time - the button stays for NU and PCC
	if extra_btn.has("vcrsim"):			# only when it is there, as [K] of the console suite
		extra_btn["vcrsim"].visible = Suite.vcr_sim() != ""
	if extra_btn.has("login"):
		extra_btn["login"].visible = g["host"] != "FILE"


var _bank_free := {}

func _bank_tick() -> void:
	for g in Suite.games:
		if not Suite.home_sector(g):
			continue
		var free: int = Suite.turn_bank(g)["free"]
		if _bank_free.get(g["n"], free) == 0 and free > 0:
			log_add(L.t("%s: Ein neuer Zug ist frei.", "%s: a new turn is free.") % g["title"], C_OK)
		_bank_free[g["n"]] = free
		if not busy and sel >= 0 and sel < Suite.games.size() and Suite.games[sel] == g:
			_show_game()


func _update_check_label() -> void:
	if check_label == null:
		return
	if last_check_ms < 0:
		check_label.text = L.t("planets.nu wird gleich gefragt …", "planets.nu will be asked shortly …") if Suite.auto_check_min > 0 else ""
		return
	var t := str(check_label.get_meta("at", Time.get_time_string_from_system().substr(0, 5)))
	var lines := PackedStringArray([L.t("planets.nu zuletzt gefragt um ", "planets.nu last asked at ") + t])
	# 0.58: games without an answer are named; the reason is in the log
	var bad := PackedStringArray()
	for g in Suite.games:
		if Suite.srv_err.get(g["n"], "") != "":
			bad.append(g["title"])
	if not bad.is_empty():
		lines.append(L.t("Keine Antwort für: ", "No answer for: ") + ", ".join(bad))
	check_label.text = "\n".join(lines)
	check_label.add_theme_color_override("font_color", C_RED if not bad.is_empty() else C_DIM)


func log_add(text: String, color: Color = C_TEXT) -> void:
	if log_view == null:
		return
	log_view.push_color(color)
	log_view.add_text(text.strip_edges(false, true) + "\n")
	log_view.pop()


# ================================================================ running programs

func _set_busy(b: bool, label: String = "") -> void:
	busy = b
	status_label.set_meta("base", label)
	status_label.text = label if b else L.t("Bereit.", "Ready.")
	if not b:
		progress.value = 0
	_show_game()


func win(p: String) -> String:
	return p.replace("/", "\\") if OS.get_name() == "Windows" else p


## runs one program and waits; returns the exit code
func run(workdir: String, exe: String, args: Array, label: String, hide_from: int = -1, interactive: bool = false) -> int:
	var a := PackedStringArray()
	for x in args:
		var sx := str(x)
		# a switch like /FF stays as it is; only paths get backslashes
		a.append(sx if sx.begins_with("/") and not sx.begins_with("//") else win(sx))
	status_label.set_meta("base", label)
	last_output = ""
	if Suite.dry_run:
		var shown := Array(a)
		for i in shown.size():
			if hide_from >= 0 and i >= hide_from:
				shown[i] = "***"
		log_add("> [%s] %s %s" % [win(workdir), win(exe), " ".join(shown)], C_DIM)
		return 0
	# 0.58: never two c2nu.pl at once - a check under way stops after its current question
	if checking and not interactive:
		status_label.set_meta("base", L.t("Warte auf die laufende Abfrage …", "Waiting for the question under way …"))
	while checking and not interactive:
		stop_check = true
		await get_tree().create_timer(0.1).timeout
	status_label.set_meta("base", label)
	var kind := _kind_of(exe, args)
	if kind == "vpa" and interactive and Suite.builtin("vpa"):
		return await _run_vpa_screen(workdir, a)
	if kind != "" and not Suite.builtin(kind) and not _external_there(kind):
		log_add(L.t("FEHLER: %s ist nicht da: nicht eingebaut (%s) und %s nicht gefunden.", "ERROR: %s is missing: not built in (%s) and %s not found.") % [_kind_name(kind), "GodPlanetCore" if kind == "vpa" else GPBuiltin.SCRIPTS.get(kind, "?"), win(exe)], C_RED)
		return -1
	if not _launch(runner, kind, workdir, exe, a, hide_from, interactive):
		log_add(L.t("FEHLER: %s lässt sich nicht starten.", "ERROR: %s cannot be started.") % _kind_name(kind), C_RED)
		return -1
	log_add(runner.shown_line, C_DIM)
	var res: Array = await runner.finished
	var code: int = res[0]
	last_output = str(res[1])		# 0.53
	if str(res[1]).strip_edges() != "":
		log_add(str(res[1]))
	return code


# ---- GodPlanet: which program a command line means, built in or external

func _kind_name(kind: String) -> String:
	return {"vpa": "VPA64", "c2nu": "c2nu.pl", "c2connect": "c2connect.pl"}.get(kind, kind)


func _kind_of(exe: String, args: Array) -> String:
	if exe == Suite.abs_path(Suite.vpa64):
		return "vpa"
	if args.size() > 0 and exe == Suite.exe_path(Suite.perl):
		if str(args[0]) == Suite.abs_path(Suite.c2nu):
			return "c2nu"
		if str(args[0]) == Suite.abs_path(Suite.c2connect):
			return "c2connect"
	return ""


func _external_there(kind: String) -> bool:
	match kind:
		"vpa":
			return FileAccess.file_exists(Suite.abs_path(Suite.vpa64))
		"c2nu":
			return FileAccess.file_exists(Suite.abs_path(Suite.c2nu))
		"c2connect":
			return FileAccess.file_exists(Suite.abs_path(Suite.c2connect))
	return true


## starts the built-in program, or the external one of the INI as before
func _launch(r: Runner, kind: String, workdir: String, exe: String, a: PackedStringArray, hide_from: int, interactive: bool) -> bool:
	if kind != "" and Suite.builtin(kind):
		match kind:
			"c2nu", "c2connect":
				return r.start_script(workdir, GPBuiltin.script_path(kind), kind, a.slice(1), hide_from - 1 if hide_from > 0 else hide_from)
			"vpa":
				if GPBuiltin.old_core() != "":
					log_add(GPBuiltin.old_core_text(), C_RED)
					return false
				var core := GPBuiltin.new_core()
				return core != null and r.start_core(core, kind, workdir, a, workdir)
	return r.start(win(workdir), win(exe), a, hide_from, interactive)


## VPA64 built in: its window stays open until the program ends
func _run_vpa_screen(workdir: String, a: PackedStringArray) -> int:
	if GPBuiltin.old_core() != "":		# 1.0.1: never with an old library
		log_add(GPBuiltin.old_core_text(), C_RED)
		_show_old_core()
		return -1
	log_add("> [" + workdir + "] vpa " + " ".join(a), C_DIM)
	var core := GPBuiltin.new_core()
	if core == null:
		return -1
	vpa_screen = load("res://ui/vpa_screen.tscn").instantiate()
	vpa_screen.read_switches(Array(a))
	vpa_screen.open_window(self)
	var rest := [""]
	vpa_screen.console_output.connect(func(t: String):
		last_output += t
		var lines: PackedStringArray = (rest[0] + t).split("\n")
		rest[0] = lines[lines.size() - 1]
		for i in lines.size() - 1:
			if lines[i].strip_edges() != "":
				log_add(lines[i].strip_edges(false, true), C_DIM))
	await get_tree().process_frame
	# 1.0.35: VPA64 asks for the turns that two players have had together (P, W, T): VPA64ASK.TMP
	var ask := Timer.new()
	ask.wait_time = 0.4
	ask.autostart = true
	ask.timeout.connect(_vpa_asks.bind(workdir, a))
	add_child(ask)
	var code: int = await vpa_screen.run(core, Array(a), workdir, workdir)
	ask.queue_free()
	if str(rest[0]).strip_edges() != "":
		log_add(rest[0], C_DIM)
	vpa_screen.close_window()
	vpa_screen = null
	if Suite.mobile():
		_mobile_scale()
	get_window().grab_focus()
	return code


var _asked := false


func _vpa_asks(workdir: String, a: PackedStringArray) -> void:
	if _asked:
		return
	var dir := ""
	for x in a:					# the game folder is one of the arguments
		for d: String in [str(x).replace("\\", "/"), workdir.path_join(str(x).replace("\\", "/"))]:
			if dir == "" and str(x) != "" and FileAccess.file_exists(d.path_join("VPA64ASK.TMP")):
				dir = d
	if dir == "":
		return
	_asked = true
	var words := FileAccess.get_file_as_string(dir.path_join("VPA64ASK.TMP")).strip_edges().split(" ", false)
	DirAccess.rename_absolute(dir.path_join("VPA64ASK.TMP"), dir.path_join("VPA64ASK.RUN"))
	var ok := words.size() == 2
	for w in words:
		ok = ok and RegEx.create_from_string("^(x?[0-9]{1,2})$").search(w) != null
	if ok:
		await run(dir, Suite.exe_path(Suite.perl), [Suite.abs_path(Suite.c2nu), "together", words[0], words[1]], L.t("Hole die gemeinsamen Züge …", "Fetching the turns together …"))
	DirAccess.remove_absolute(dir.path_join("VPA64ASK.RUN"))
	_asked = false


func perl_script(g: Dictionary) -> String:
	return Suite.abs_path(Suite.c2nu if g["host"] == "NU" else Suite.c2connect)


func _act(what: String) -> void:
	if busy:
		return
	var g := _game()
	if g.is_empty():
		return
	match what:
		"game_settings":
			_open_settings(Suite.ini_path(), "VPA64SUITE.INI.cat", Suite.section(g))
			return
		"vpa_settings":
			_vpa_settings_menu(g)
			return
		"login":
			_login_dialog(g)
			return
		"folder":
			DirAccess.make_dir_recursive_absolute(Suite.game_path(g))
			OS.shell_open(Suite.game_path(g))
			return
		"remove":
			_remove_dialog(g)
			return
		"messages":
			_messages_dialog(g)
			return
		"vcrsim":
			_start_vcr_sim(g)
			return
		"ai":
			_ai_dialog(g)
			return
		"catchup":
			_catchup_dialog(g)
			return
	if what in ["fetch", "all", "list", "upload", "ready"] and not Suite.dry_run and Suite.builtin("c2nu") and not Suite.has_access(g):		# 1.0.29
		log_add(L.t("Noch kein Zugang – zuerst anmelden.", "No access yet – log in first."), C_GOLD)
		_login_dialog(g)
		return
	_set_busy(true, "…")
	match what:
		"fetch":
			await do_fetch(g)
		"play":
			if await do_play(g):
				await do_upload(g)
		"upload":
			await do_upload(g)
		"ready":
			await do_ready(g)
		"all":
			if await do_fetch(g):
				if await do_play(g):
					await do_upload(g)
		"backup":
			log_add(Suite.backup(g))
		"list":
			if g["host"] == "FILE":
				log_add(L.t("Dieses Spiel hat keinen Server.", "This game has no server."), C_GOLD)
			else:
				await run(Suite.game_path(g), Suite.exe_path(Suite.perl), [perl_script(g), "list"], L.t("Frage den Server …", "Asking the server …"))
		"players":
			await do_players(g, true)
	_set_busy(false)
	_fill_list()
	_show_game()


func do_fetch(g: Dictionary) -> bool:
	var gd := Suite.game_path(g)
	var before := Suite.game_turn(g)
	DirAccess.make_dir_recursive_absolute(gd)
	if Suite.backup_before_fetch:
		log_add(Suite.backup(g), C_DIM)
	var rc := 0
	var label := L.t("Hole den Zug …", "Fetching the turn …")
	if g["host"] == "NU":
		rc = await run(gd, Suite.exe_path(Suite.perl), [Suite.abs_path(Suite.c2nu), "--dropmines=0", "unpack", g["hostid"]], label)
	elif g["host"] == "PCC":
		var args := [Suite.abs_path(Suite.c2connect), "rst"]
		var path := await _pcc_path(g)		# 0.54: the server path, not the game's name
		if path == "":
			return false
		args += [path, str(g["player"])]
		rc = await run(gd, Suite.exe_path(Suite.perl), args, label)
		if rc == 0 and not Suite.dry_run and last_output.find("Result downloaded successfully") < 0:
			rc = 1
		log_add(L.t("Die RST-Datei packt VPA64 beim Start selbst aus.", "VPA64 unpacks the RST file itself when it starts."), C_DIM)
	else:
		var inb: String = g["inbox"] if str(g["inbox"]) != "" else "Up-Down"		# 0.54: like VGAPSUIT.BAT
		DirAccess.make_dir_recursive_absolute(Suite.abs_path(inb))
		var src := Suite.abs_path(inb).path_join(g["rst_file"])
		if Suite.dry_run:
			log_add("> %s -> %s" % [src, gd], C_DIM)
		elif not FileAccess.file_exists(src):
			log_add(L.t("FEHLER: %s nicht gefunden", "ERROR: %s not found") % src, C_RED)
			rc = -1
		elif DirAccess.rename_absolute(src, gd.path_join(src.get_file())) != OK:
			log_add(L.t("FEHLER: Datei lässt sich nicht verschieben", "ERROR: file cannot be moved"), C_RED)
			rc = -1
		if str(g["rst_file"]).get_extension().to_lower() != "rst":
			log_add(L.t("Hinweis: gepackte Ergebnisse (ZIP) bitte vorher auspacken – noch nicht eingebaut.", "Note: please unpack zipped results (ZIP) first – not built in yet."), C_GOLD)
	if rc != 0:
		log_add(L.t("Holen fehlgeschlagen (Code %d).", "Fetch failed (code %d).") % rc, C_RED)
		return false
	Suite.sync_player(g)			# 1.0.43
	Suite.set_status(g, "geholt")
	if Suite.dry_run:
		return true
	if g["host"] == "NU":
		var nh := Suite.note_next_host(g)
		if nh != "":
			log_add((L.t("Freie Züge in der Home Sector: ", "Free turns in the Home Sector: ") if Suite.home_sector(g) else L.t("Nächster Hostlauf laut planets.nu: ", "Next host run according to planets.nu: ")) + nh)
		if before != "-" and Suite.game_turn(g) == before:
			log_add(L.t("Der Server hat wieder Zug %s geliefert – der Host ist noch nicht gelaufen.", "The server delivered turn %s again – the host has not run yet.") % before, C_GOLD)
		else:
			log_add(L.t("Zug %s geholt.", "Turn %s fetched.") % Suite.game_turn(g), C_OK)
		if not FileAccess.file_exists(gd.path_join("VPA64PLAYERS.INI")):
			await do_players(g, false)
	else:
		log_add(L.t("Geholt.", "Fetched."), C_OK)
	return true


## 0.54: PlanetsCentral wants the game's path on the server (e.g. u/quapla/northstar20), as
## "c2connect.pl list" shows it. HostId may hold the game number or the name: then the path is
## looked up in the list once and stored as HostId.
func _pcc_path(g: Dictionary) -> String:
	var id := str(g["hostid"]).strip_edges()
	if id.find("/") >= 0:
		return id
	var gd := Suite.game_path(g)
	var rc := await run(gd, Suite.exe_path(Suite.perl), [Suite.abs_path(Suite.c2connect), "list"], L.t("Suche den Spielpfad bei PlanetsCentral …", "Looking up the game path at PlanetsCentral …"))
	var found := ""
	if rc == 0:
		for line in last_output.split("\n"):
			var l := line.strip_edges()
			if l == "" or l.begins_with("Game ") or l.begins_with("---"):
				continue
			var parts := l.split(" ", false)
			var nr := ""
			var p := ""
			if parts.size() >= 2 and parts[0].is_valid_int():
				nr = parts[0]
				p = parts[1]
			elif parts.size() >= 1:
				p = parts[0]
			if p.find("/") < 0:
				continue
			var rest := l.substr(l.find(p) + p.length()).strip_edges()
			if (id != "" and (nr == id or p.get_file().to_lower() == id.to_lower() or rest.to_lower().begins_with(id.to_lower()))) \
					or (id == "" and found == ""):
				found = p
				break
	if found == "":
		log_add(L.t("Spielpfad bei PlanetsCentral nicht gefunden für „%s“. Unter „Spiel-Einstellungen“ bei der Spielnummer den Pfad aus der Liste oben eintragen (z. B. u/name/spiel).", "Game path at PlanetsCentral not found for “%s”. In “Game settings” enter the path from the list above as game number (e.g. u/name/game).") % id, C_RED)
		return ""
	g["hostid"] = found
	Suite.ini.put("Game%d" % g["n"], "HostId", found)
	Suite.ini.save()
	log_add(L.t("Spielpfad bei PlanetsCentral: %s (gespeichert)", "Game path at PlanetsCentral: %s (stored)") % found, C_OK)
	return found


func do_players(g: Dictionary, force: bool) -> void:
	if g["host"] != "NU":
		if force:
			log_add(L.t("Spielerprofile gibt es nur bei planets.nu.", "Player profiles exist only on planets.nu."), C_GOLD)
		return
	if not FileAccess.file_exists(Suite.game_path(g).path_join("c2rst.txt")):
		if force:
			log_add(L.t("Noch kein Zug geholt.", "No turn fetched yet."), C_GOLD)
		return
	var rc := await run(Suite.game_path(g), Suite.exe_path(Suite.perl), [Suite.abs_path(Suite.c2nu), "players"], L.t("Hole die Spielerprofile …", "Fetching the player profiles …"))
	if rc != 0:
		log_add(L.t("Die Spielerprofile ließen sich nicht holen.", "The player profiles could not be fetched."), C_GOLD)


func _split_opts(s: String) -> Array:
	var out: Array = []
	for p in s.split(" ", false):
		out.append(p)
	return out


## a path relative to a folder (VPA64 keeps the game folder in a short string)
func rel_path(from_dir: String, to: String) -> String:
	var a := from_dir.replace("\\", "/").trim_suffix("/").split("/")
	var b := to.replace("\\", "/").trim_suffix("/").split("/")
	if a.size() == 0 or b.size() == 0 or a[0].to_lower() != b[0].to_lower():
		return to
	var i := 0
	while i < a.size() and i < b.size() and a[i].to_lower() == b[i].to_lower():
		i += 1
	var parts := PackedStringArray()
	for _k in range(i, a.size()):
		parts.append("..")
	for k in range(i, b.size()):
		parts.append(b[k])
	return "/".join(parts) if parts.size() > 0 else "."


func do_play(g: Dictionary) -> bool:
	Suite.sync_player(g)			# 1.0.43
	if int(g["player"]) <= 0:
		log_add(L.t("Noch kein Zug da – zuerst „1 · Zug holen“.", "No turn yet – “1 · Fetch turn” first."), C_GOLD)
		return false
	if Suite.nu_ini_old(g):
		log_add(L.t("VPA64NU.INI ist älter als diese Version – wird neu geschrieben.", "VPA64NU.INI is older than this version – it is written again."))
		if await run(Suite.game_path(g), Suite.exe_path(Suite.perl), [Suite.abs_path(Suite.c2nu), "nuini"], "nuini …") != 0:
			log_add(L.t("HINWEIS: Das hat nicht geklappt. Sternkarte und Wurmlöcher erscheinen erst nach dem nächsten Abholen.", "NOTE: That did not work. Star map and wormholes appear after the next fetch."), C_GOLD)
	Suite.mark_seen(g)
	var vpa := Suite.abs_path(Suite.vpa64)
	var vdir := Suite.program_dir("vpa")
	var args := [str(g["player"]), rel_path(vdir, Suite.game_path(g))] + _split_opts(Suite.vpa_options)
	if Suite.builtin("vpa") or Suite.dry_run:		# GodPlanet: its output comes straight from the screen
		var brc := await run(vdir, vpa, args, L.t("VPA64 läuft – nach dem Beenden wird hochgeladen …", "VPA64 is running – the turn is uploaded when it ends …"), -1, true)
		return _play_ended(g, brc, last_output)
	# 0.49: what VPA64 writes into its window (VPA64CON.LOG, VPA64 4.1.66) shows here too
	var con := vdir.path_join("VPA64CON.LOG")
	if FileAccess.file_exists(con):
		DirAccess.remove_absolute(con)
	var tail := {"pos": 0, "rest": ""}
	# 0.56: how long until VPA64 shows a sign of life (start delay, item 24):
	# VPA64CON.LOG is created by VPA64 at once (empty), the first line in it
	# or VPA64START.LOG (written by VPA64 at its first start phase) is "output"
	var slog := vdir.path_join("VPA64START.LOG")
	if FileAccess.file_exists(slog):
		DirAccess.remove_absolute(slog)
	var watch := {"t0": Time.get_ticks_msec(), "created": -1.0, "first": -1.0, "warned": false}
	log_add(L.t("VPA64 wird gestartet …", "starting VPA64 …"), C_DIM)
	var tm := Timer.new()
	tm.wait_time = 0.5
	add_child(tm)
	tm.timeout.connect(func():
		_con_tail(con, tail)
		_start_watch(con, slog, watch))
	tm.start()
	playing = true
	var rc := await run(vdir, vpa, args, L.t("VPA64 läuft – nach dem Beenden wird hochgeladen …", "VPA64 is running – the turn is uploaded when it ends …"), -1, true)
	playing = false
	tm.stop()
	_con_tail(con, tail)
	if str(tail["rest"]).strip_edges() != "":
		log_add(str(tail["rest"]).strip_edges(), C_DIM)
	tm.queue_free()
	return _play_ended(g, rc, FileAccess.get_file_as_string(con) if FileAccess.file_exists(con) else "")


func _play_ended(g: Dictionary, rc: int, ct: String) -> bool:
	# 0.50: VPA64 crashed and its window was closed by hand - no upload
	if ct != "":
		if ct.contains("has occurred. Please report") or ct.contains("unhandled exception") or ct.contains("Runtime error"):
			log_add(L.t("VPA64 ist abgestürzt (siehe oben) – es wird nicht hochgeladen.", "VPA64 crashed (see above) – nothing is uploaded."), C_RED)
			return false
	if rc == Runner.QUICK_END:
		log_add(L.t("VPA64 hat sich gleich wieder beendet – der Grund stand im VPA64-Fenster. Es wird nicht hochgeladen.", "VPA64 ended right away – the reason was shown in the VPA64 window. Nothing is uploaded."), C_GOLD)
		return false
	if rc != 0:
		log_add(L.t("VPA64 wurde mit Code %d beendet.", "VPA64 ended with code %d.") % rc, C_RED)
		return false
	Suite.set_status(g, "geaendert-fertig" if Suite.was_ready(g) else "geaendert")
	return true


## 0.56: start delay - notes in the report while VPA64 starts (see do_play)
func _start_watch(con: String, slog: String, w: Dictionary) -> void:
	if float(w["first"]) >= 0.0:
		return
	var el := (Time.get_ticks_msec() - int(w["t0"])) / 1000.0
	if float(w["created"]) < 0.0 and FileAccess.file_exists(con):
		w["created"] = el
	var out := FileAccess.file_exists(slog)
	if not out and FileAccess.file_exists(con):
		var f := FileAccess.open(con, FileAccess.READ)
		if f != null:
			out = f.get_length() > 0
			f.close()
	if out:
		w["first"] = el
		if el > 5.0:
			var t := L.t("VPA64 brauchte %d s bis zur ersten Ausgabe", "VPA64 took %d s until first output") % int(el)
			if float(w["created"]) >= 0.0 and el - float(w["created"]) > 5.0:
				t += L.t(" (das Programm lief schon nach %d s).", " (the program was already running after %d s).") % int(w["created"])
			else:
				t += "."
			log_add(t, C_GOLD)
	elif el >= 10.0 and not bool(w["warned"]):
		w["warned"] = true
		log_add(L.t("Windows/Virenscanner prüft das Programm noch … (Klick ins Fenster kann helfen)", "Windows/virus scanner is still checking the program … (clicking into the window may help)"), C_GOLD)


## The turn checker of PCC2ng (c2check, built in since GodPlanets 1.0.12) before a
## THost/PHost/PlanetsCentral turn goes out.  Needs the TRN and its RST or, as VPA
## deletes the RST after unpacking it, the .dis files (planets.nu turns are no TRN
## files).  Returns false only when it found errors and the player chose not to upload.
func check_turn(g: Dictionary) -> bool:
	if Suite.dry_run:
		return true
	var gd := Suite.game_path(g)
	var p := int(g["player"])
	var files := {}
	for n in ["player%d.trn" % p, "player%d.rst" % p, "gen%d.dat" % p, "ship%d.dis" % p, "pdata%d.dis" % p, "bdata%d.dis" % p, "xyplan%d.dat" % p]:
		_add_file(files, gd, n)
	for n in ["xyplan.dat", "hullspec.dat", "engspec.dat", "beamspec.dat", "torpspec.dat", "truehull.dat"]:
		for d in [gd, gd.get_base_dir(), Suite.base_dir, Suite.base_dir + "vpa64"]:
			if not files.has(n):
				_add_file(files, d, n)
	if not files.has("player%d.trn" % p) or not (files.has("player%d.rst" % p) or files.has("ship%d.dis" % p)):
		log_add(L.t("Zugprüfung übersprungen (kein Zug oder keine Daten des Ergebnisses im Spielordner).", "Turn check skipped (no turn or no data of the result in the game folder)."), C_DIM)
		return true
	var core := GPBuiltin.new_core()
	if core == null or not core.has_method("check_turn"):
		return true
	var res: Array = core.call("check_turn", p, files)
	var rc := int(res[0])
	var out := str(res[1])
	var f := FileAccess.open(gd.path_join("check.log"), FileAccess.WRITE)
	if f != null:
		f.store_string(out.replace("\n", "\r\n"))
		f.close()
	if rc == 0:
		log_add(L.t("Zugprüfung: keine Fehler gefunden.", "Turn check: no errors found."), C_OK)
		return true
	log_add(out)
	if rc == 3:
		log_add(L.t("Zugprüfung: Dieses Spiel lässt sich nicht prüfen (z. B. erweiterte Schiffsliste oder eine Datei fehlt) – der Zug wird ungeprüft hochgeladen.", "Turn check: this game cannot be checked (e.g. an extended ship list or a missing file) – the turn is uploaded unchecked."), C_GOLD)
		return true
	log_add(L.t("Zugprüfung: Fehler gefunden – Einzelheiten oben und in check.log im Spielordner.", "Turn check: errors found – details above and in check.log in the game folder."), C_RED)
	if await _ask_yes(L.t("Zugprüfung", "Turn check"), L.t("Die Zugprüfung hat Fehler im Zug gefunden (siehe Bericht und check.log).\nDer Host könnte Befehle verwerfen oder den Zug ablehnen.\n\nTrotzdem hochladen?", "The turn check found errors in the turn (see the report and check.log).\nThe host may drop commands or reject the turn.\n\nUpload anyway?"), L.t("Trotzdem hochladen", "Upload anyway"), L.t("Abbrechen", "Cancel")):
		log_add(L.t("Wird trotz der Fehler hochgeladen.", "Uploading despite the errors."), C_GOLD)
		return true
	log_add(L.t("Nicht hochgeladen – erst in VPA64 nachsehen.", "Not uploaded – have a look in VPA64 first."), C_GOLD)
	return false


## one file of a folder, whatever the case of its name
func _add_file(files: Dictionary, dir: String, name: String) -> void:
	for f in DirAccess.get_files_at(dir):
		if f.to_lower() == name:
			files[name] = FileAccess.get_file_as_bytes(dir.path_join(f))
			return


func do_upload(g: Dictionary) -> bool:
	var gd := Suite.game_path(g)
	var rc := 0
	var label := L.t("Lade den Zug hoch …", "Uploading the turn …")
	if g["host"] != "NU" and not await check_turn(g):		# 0.56
		return false
	if g["host"] == "NU":
		# 0.59: was the turn marked done before?  Then it stays done - ask the server,
		# the suite does not see what was done in the browser
		if not Suite.was_ready(g):
			await _ask_ready(g)
		rc = await run(gd, Suite.exe_path(Suite.perl), [Suite.abs_path(Suite.c2nu), "maketurn"], label)
	elif g["host"] == "PCC":
		rc = await run(gd, Suite.exe_path(Suite.perl), [Suite.abs_path(Suite.c2connect), "trn", str(g["player"])], label)
	else:
		var trn := gd.path_join("PLAYER%d.TRN" % g["player"])
		var outb: String = g["outbox"] if str(g["outbox"]) != "" else "Up-Down"		# 0.54
		var dst := Suite.abs_path(outb).path_join("player%d.trn" % g["player"])
		if Suite.dry_run:
			log_add("> %s -> %s" % [trn, dst], C_DIM)
		elif not FileAccess.file_exists(trn):
			log_add(L.t("FEHLER: keine TRN-Datei – erst mit VPA64 spielen und speichern.", "ERROR: no TRN file – play and save with VPA64 first."), C_RED)
			rc = -1
		else:
			DirAccess.make_dir_recursive_absolute(dst.get_base_dir())
			rc = DirAccess.copy_absolute(trn, dst)
			log_add(L.t("Kopiert nach ", "Copied to ") + dst)
	if rc != 0:
		log_add(L.t("Hochladen fehlgeschlagen (Code %d).", "Upload failed (code %d).") % rc, C_RED)
		return false
	if g["host"] != "NU":
		Suite.set_status(g, "gesendet")
		return true
	if Suite.was_ready(g):
		if await run(gd, Suite.exe_path(Suite.perl), [Suite.abs_path(Suite.c2nu), "ready"], L.t("Melde wieder fertig …", "Marking done again …")) == 0:
			Suite.set_status(g, "fertig")
			log_add(L.t("Hochgeladen und wieder fertig gemeldet.", "Uploaded and marked done again."), C_OK)
		else:
			Suite.set_status(g, "gespielt")
			log_add(L.t("Hochgeladen, aber das Fertigmelden ging nicht – „4 · Zug fertig melden“.", "Uploaded, but marking done failed – “4 · Mark turn done”."), C_GOLD)
	else:
		Suite.set_status(g, "gespielt")
		log_add(L.t("Hochgeladen. Wenn alles passt: „4 · Zug fertig melden“.", "Uploaded. When all is right: “4 · Mark turn done”."), C_OK)
	return true


func do_ready(g: Dictionary) -> void:
	if g["host"] != "NU":
		log_add(L.t("Fertig melden geht von hier nur bei planets.nu.", "Marking done works from here only on planets.nu."), C_GOLD)
		return
	if Suite.not_played(g) and not Suite.dry_run:			# 1.0.42
		log_add(L.t("ACHTUNG: Dieser Zug wurde noch nicht gespielt.", "CAUTION: this turn has not been played yet."), C_GOLD)
		if not await _ask_yes(L.t("Zug fertig melden", "Mark turn done"), L.t("Dieser Zug wurde noch nicht gespielt.\nWenn du ihn fertig meldest, kann der Host ohne deine Befehle laufen.\n\nTrotzdem fertig melden?", "This turn has not been played yet.\nIf you mark it done, the host may run without your orders.\n\nMark it done anyway?"), L.t("Trotzdem fertig melden", "Mark done anyway"), L.t("Abbrechen", "Cancel")):
			log_add(L.t("Nicht fertig gemeldet.", "Not marked done."), C_DIM)
			return
	if g["status"] in ["geaendert", "geaendert-fertig"]:
		log_add(L.t("ACHTUNG: In VPA64 wurde seit dem letzten Hochladen etwas geändert – erst hochladen.", "CAUTION: something changed in VPA64 since the last upload – upload first."), C_GOLD)
	var gd := Suite.game_path(g)
	var rc := await run(gd, Suite.exe_path(Suite.perl), [Suite.abs_path(Suite.c2nu), "ready"], L.t("Melde den Zug fertig …", "Marking the turn done …"))
	if rc != 0:
		log_add(L.t("Fertigmelden fehlgeschlagen (Code %d).", "Marking done failed (code %d).") % rc, C_RED)
		return
	Suite.set_status(g, "fertig")
	rc = await run(gd, Suite.exe_path(Suite.perl), [Suite.abs_path(Suite.c2nu), "runhost"], L.t("Starte den Host …", "Starting the host …"))
	if rc == 0:
		log_add(L.t("Fertig gemeldet, Host gestartet.", "Marked done, host started."), C_OK)
	elif last_output.contains("No turns available"):			# 1.0.49: Home Sector
		Suite.set_status(g, "gespielt")
		var wait: int = Suite.turn_bank(g)["wait"]
		log_add(L.t("Der Host lief nicht: Im Moment ist kein Zug frei. ", "The host did not run: no turn is available now. ") + (L.t("Der nächste kommt in %d Minuten. ", "The next one comes in %d minutes. ") % wait if wait >= 0 else "") + L.t("Danach noch einmal „4 · Zug fertig melden“.", "Then “4 · Mark turn done” again."), C_GOLD)
	else:
		log_add(L.t("Fertig gemeldet. Den Host startet der Server nicht (das darf meist nur der Spielleiter).", "Marked done. The server did not start the host (usually only the game master may)."), C_OK)


# ================================================================ asking planets.nu

## 0.58: the question of one game failed - once per reason into the log
func _check_error(g: Dictionary, why: String, asked: bool = true) -> void:
	if asked:
		Suite.srv_err[g["n"]] = why
	if _err_logged.get(g["n"], "") != why:
		_err_logged[g["n"]] = why
		log_add(L.t("planets.nu, Spiel %s: %s", "planets.nu, game %s: %s") % [g["title"], why], C_GOLD)


## 0.59: before an upload: does planets.nu have this turn as done already?
func _ask_ready(g: Dictionary) -> void:
	if str(g["hostid"]).strip_edges() == "":
		return
	while checking:
		stop_check = true
		await get_tree().create_timer(0.1).timeout
	checking = true					# no second c2nu.pl meanwhile
	stop_check = false
	var r: Array = await _ask_server(g, ["info", g["hostid"], "--brief"])
	checking = false
	if r[0] != "":
		log_add(L.t("Ob der Zug schon fertig gemeldet war, ließ sich nicht fragen: %s", "Could not ask whether the turn was marked done already: %s") % r[0], C_GOLD)
	elif Suite.sync_ready(g, str(r[1])):
		log_add(L.t("Der Zug war auf planets.nu schon fertig gemeldet und bleibt es.", "The turn was marked done on planets.nu already and stays so."), C_DIM)


## 0.58: asks c2nu.pl one question; "" = answered, else the reason
func _ask_server(g: Dictionary, args: Array) -> Array:
	var a := PackedStringArray([win(Suite.abs_path(Suite.c2nu))])
	for x in args:
		a.append(str(x))
	checker.limit_s = check_limit_s
	if not _launch(checker, "c2nu", Suite.game_path(g), Suite.exe_path(Suite.perl), a, -1, false):
		return [L.t("c2nu lässt sich nicht starten", "c2nu cannot be started"), ""]
	var r: Array = await checker.finished
	var out := str(r[1])
	if r[0] == Runner.TIMED_OUT:
		return [L.t("keine Antwort innerhalb von %d s", "no answer within %d s") % check_limit_s, out]
	if r[0] != 0:
		var last := ""
		for line in out.split("\n"):
			if line.strip_edges() != "":
				last = line.strip_edges()
		return [last if last != "" else L.t("Fehler (Code %d)", "error (code %d)") % r[0], out]
	return ["", out]


func _ask_now() -> void:
	if checking:
		log_add(L.t("Die Abfrage läuft schon.", "The server is being asked already."), C_DIM)
		return
	if busy and not playing:
		log_add(L.t("Bitte warten, bis der laufende Schritt fertig ist.", "Please wait until the current step is done."), C_DIM)
		return
	_err_logged.clear()
	_check_all()


func _check_all() -> void:
	if checking or Suite.dry_run:
		return
	checking = true
	stop_check = false
	last_check_ms = Time.get_ticks_msec()
	last_check_unix = Time.get_unix_time_from_system()		# 0.56
	var news := false
	for g in Suite.games.duplicate():
		if stop_check:
			break
		if g["host"] != "NU":
			continue
		if str(g["hostid"]).strip_edges() == "":				# 0.58: no longer skipped silently
			_check_error(g, L.t("keine Spielnummer eingetragen (Einstellungen des Spiels)", "no game number entered (settings of the game)"), false)
			continue
		var gd := Suite.game_path(g)
		if not FileAccess.file_exists(gd.path_join("c2nu.ini")):
			_check_error(g, L.t("noch nicht angemeldet („Anmelden“)", "not logged in yet (“Log in”)"), false)
			continue
		if not Suite.builtin("c2nu") and not _external_there("c2nu"):
			_check_error(g, L.t("c2nu ist nicht da", "c2nu is missing"), false)
			continue
		if check_label != null:
			check_label.text = L.t("Frage planets.nu nach %s …", "Asking planets.nu about %s …") % g["title"]
		var r: Array = await _ask_server(g, ["info", g["hostid"], "--brief"])
		var got := false
		for line in str(r[1]).split("\n"):
			line = line.strip_edges()
			if line.begins_with("info.turn="):
				got = true
				var t := int(line.substr(10))
				if t > Suite.srv_turn.get(g["n"], 0) and t > Suite.local_turn(g):
					news = true
				Suite.srv_turn[g["n"]] = t
			elif line.begins_with("info.timetohost="):
				Suite.srv_text[g["n"]] = line.substr(16)
		if not got:
			_check_error(g, r[0] if r[0] != "" else L.t("keine gültige Antwort", "no valid answer"))
			continue
		Suite.srv_err.erase(g["n"])
		_err_logged.erase(g["n"])
		Suite.sync_ready(g, str(r[1]))			# 0.59
		if stop_check:
			break
		r = await _ask_server(g, ["activity"])
		if r[0] == "":
			for line in str(r[1]).split("\n"):
				line = line.strip_edges()
				if line.begins_with("activity.maxid="):
					var m := int(line.substr(15))
					if m > Suite.srv_msg.get(g["n"], 0) and m > Suite.seen_msg(g) and Suite.seen_msg(g) > 0:
						news = true
					Suite.srv_msg[g["n"]] = m
			if Suite.srv_msg.get(g["n"], 0) > 0 and not FileAccess.file_exists(Suite.seen_file(g)):
				Suite.mark_seen(g)
	if stop_check:
		last_check_unix = -1.0				# 0.58: broken off by a step: ask again right after it
	checking = false
	if check_label != null:
		check_label.set_meta("at", Time.get_time_string_from_system().substr(0, 5))
	_update_check_label()
	for g in Suite.games:                        # 0.45: like the console suite, new messages right away
		if Suite.new_msg_there(g) and not _msg_logged.has(str(g["n"]) + ":" + str(Suite.srv_msg.get(g["n"], 0))):
			_msg_logged[str(g["n"]) + ":" + str(Suite.srv_msg.get(g["n"], 0))] = true
			_log_new_messages(g)
	if news:
		_beep()                                  # like the console suite: 880 Hz, 150 ms
		DisplayServer.window_request_attention()
	_fill_list()
	_show_game()


var _beeper: AudioStreamPlayer


## a short tone for a new turn or message (the console suite uses
## Windows.Beep(880,150)); made once as a small WAV in memory
func _beep() -> void:
	if _beeper == null:
		var rate := 22050
		var n := int(rate * 0.15)
		var data := PackedByteArray()
		data.resize(n * 2)
		for i in n:
			var env := minf(1.0, minf(i, n - i) / (rate * 0.005))   # 5 ms fade in/out, no click
			var v := int(sin(TAU * 880.0 * i / rate) * 0.5 * env * 32767.0)
			data.encode_s16(i * 2, v)
		var wav := AudioStreamWAV.new()
		wav.format = AudioStreamWAV.FORMAT_16_BITS
		wav.mix_rate = rate
		wav.stereo = false
		wav.data = data
		_beeper = AudioStreamPlayer.new()
		_beeper.stream = wav
		add_child(_beeper)
	_beeper.play()


# ================================================================ dialogs

func _dialog(title: String) -> AcceptDialog:
	var d := AcceptDialog.new()
	d.title = title
	d.theme = theme
	d.min_size = Vector2i(520, 0)
	add_child(d)
	d.close_requested.connect(d.queue_free)
	d.canceled.connect(d.queue_free)
	return d


func _ask_language() -> void:
	var d := ConfirmationDialog.new()
	d.title = "GodPlanets"
	d.theme = theme
	d.dialog_text = "Sprache / Language"
	d.ok_button_text = "Deutsch"
	d.cancel_button_text = "English"
	add_child(d)
	d.confirmed.connect(func(): Suite.create_ini("DE"); d.queue_free(); _build(); _after_language())
	d.canceled.connect(func(): Suite.create_ini("EN"); d.queue_free(); _build(); _after_language())
	d.popup_centered()


func _after_language() -> void:
	if Suite.private_dir:
		_ask_folder()
	elif not Suite.mobile():
		_open_guide()


func _toggle_lang() -> void:
	var l := "DE" if L.is_en() else "EN"
	Suite.ini.put("Global", "Language", l)
	L.set_lang(l)


## 0.53: log in with user name and password; true = the script said so.
## c2nu.pl before 0.4.43 ended with code 0 even when the login failed, so the answer counts.
## The password goes to the script as an argument (as in the batch files);
## the log shows *** in its place, the suite stores it nowhere.
## 1.0.29: to look at what was typed; keyboard on the screen without capitals and suggestions
func _show_password(pw: LineEdit, user: LineEdit) -> CheckBox:
	pw.virtual_keyboard_type = LineEdit.KEYBOARD_TYPE_PASSWORD
	user.virtual_keyboard_type = LineEdit.KEYBOARD_TYPE_EMAIL_ADDRESS
	var c := CheckBox.new()
	c.text = L.t("Passwort anzeigen", "Show the password")
	c.toggled.connect(func(on): pw.secret = not on)
	return c


func _do_login(g: Dictionary, u: String, p: String) -> bool:
	DirAccess.make_dir_recursive_absolute(Suite.game_path(g))
	var rc := await run(Suite.game_path(g), Suite.exe_path(Suite.perl), [perl_script(g), "login", u, p], L.t("Melde an …", "Logging in …"), 3)
	return rc == 0 and last_output.find("Login succeeded") >= 0


## 1.0.29: said in a window, with the answer of the server, and once more
func _login_failed(g: Dictionary) -> void:
	var why := ""
	for l in last_output.split("\n"):
		if l.to_lower().find("login failed:") >= 0 or l.find("ERROR:") >= 0:
			why = l.strip_edges()
	if await _ask_yes(L.t("Anmeldung fehlgeschlagen", "Login failed"), L.t("Die Anmeldung hat nicht geklappt.\n%s\nBenutzername und Passwort prüfen („Passwort anzeigen“).", "The login did not work.\n%s\nCheck user name and password (“Show the password”).") % (why + "\n" if why != "" else ""), L.t("Noch einmal", "Once more"), L.t("Abbrechen", "Cancel")):
		_login_dialog(g)


## 0.53: "Log in / switch account" - at any time, for NU and PCC: user name and
## password, for planets.nu also the access of another planets.nu game
func _login_dialog(g: Dictionary) -> void:
	if g["host"] == "FILE":
		log_add(L.t("Dieses Spiel hat keinen Server.", "This game has no server."), C_GOLD)
		return
	var nu: bool = g["host"] == "NU"
	var d := _dialog(L.t("An-/Ummelden bei ", "Log in / switch account at ") + ("planets.nu" if nu else "PlanetsCentral"))
	var v := VBoxContainer.new()
	v.add_theme_constant_override("separation", 8)
	d.add_child(v)
	var cur := Suite.access_user(g)
	var state := L.t("Noch kein Zugang in diesem Spiel.", "No access in this game yet.")
	if Suite.has_access(g):
		state = L.t("Angemeldet als „%s“.", "Logged in as “%s”.") % cur if cur != "" else L.t("Ein Zugang ist eingerichtet.", "An access is set up.")
	v.add_child(_label(state, 0, C_GOLD))
	var script := "c2nu.pl" if nu else "c2connect.pl"
	var info := _label(L.t("Benutzername und Passwort gehen nur an %s; die Suite speichert sie nicht.\nIm Spielordner bleibt nur ein Zugangsschlüssel. Ein anderes Konto ersetzt den alten Zugang.",
		"User name and password go to %s only; the suite does not store them.\nOnly an access key stays in the game folder. Another account replaces the old access.") % script, 0, C_DIM)
	info.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	info.custom_minimum_size.x = 760				# without a width the window became far too high
	v.add_child(info)
	# planets.nu: the access key belongs to the account - take it from another game
	var src := OptionButton.new()
	src.add_item(L.t("– mit Benutzername und Passwort anmelden –", "– log in with user name and password –"))
	var src_games := []
	if nu:
		for og in Suite.games:
			if og["n"] != g["n"] and og["host"] == "NU" and Suite.has_access(og):
				var ou := Suite.access_user(og)
				src.add_item(L.t("Zugang aus „%s“ übernehmen", "access of “%s”") % og["title"] + ("  (" + ou + ")" if ou != "" else ""))
				src_games.append(og)
	if not src_games.is_empty():
		v.add_child(src)
	var user := LineEdit.new()
	user.placeholder_text = L.t("Benutzername", "User name")
	user.text = cur
	v.add_child(user)
	var pw := LineEdit.new()
	pw.secret = true
	pw.placeholder_text = L.t("Passwort (wird nicht gespeichert)", "Password (is not stored)")
	v.add_child(pw)
	v.add_child(_show_password(pw, user))
	src.item_selected.connect(func(i):
		user.editable = i == 0
		pw.editable = i == 0)
	d.ok_button_text = L.t("Anmelden", "Log in")
	d.add_cancel_button(L.t("Abbrechen", "Cancel"))
	d.register_text_enter(pw)
	d.confirmed.connect(func():
		var u := user.text.strip_edges()
		var p := pw.text
		var from := src.selected
		d.queue_free()
		if from > 0:
			if _copy_access(src_games[from - 1], g):
				log_add(L.t("Zugang aus „%s“ übernommen.", "Access of “%s” taken over.") % src_games[from - 1]["title"], C_OK)
			else:
				log_add(L.t("Im anderen Spiel ist kein Zugang.", "The other game has no access."), C_RED)
			_show_game()
			return
		if u == "" or p == "":
			log_add(L.t("Benutzername und Passwort fehlen – nicht angemeldet.", "User name and password missing – not logged in."), C_GOLD)
			return
		_set_busy(true, "…")
		var ok: bool = await _do_login(g, u, p)
		log_add(L.t("Angemeldet als „%s“.", "Logged in as “%s”.") % u if ok else L.t("Anmeldung fehlgeschlagen – Benutzername und Passwort prüfen (der alte Zugang bleibt).", "Login failed – check user name and password (the old access stays)."), C_OK if ok else C_RED)
		_set_busy(false)
		if ok:
			_text_note(L.t("Angemeldet als „%s“. Als Nächstes: „1 · Zug holen“.", "Logged in as “%s”. Next: “1 · Fetch turn”.") % u, C_OK)
		else:
			_login_failed(g))
	d.popup_centered()
	if user.text == "":
		user.grab_focus()
	else:
		pw.grab_focus()


func _new_game_dialog() -> void:
	var d := _dialog(L.t("Neues Spiel", "New game"))
	var gr := GridContainer.new()
	gr.columns = 2
	gr.add_theme_constant_override("h_separation", 12)
	d.add_child(gr)
	var f := {}
	var add := func(key: String, label: String, ctl: Control):
		gr.add_child(_label(label))
		ctl.custom_minimum_size.x = 300
		gr.add_child(ctl)
		f[key] = ctl
	var host := OptionButton.new()
	host.add_item("planets.nu")
	host.add_item("PlanetsCentral")
	host.add_item(L.t("Ergebnisdatei (Mail, anderer Host)", "result file (mail, other host)"))
	add.call("host", "Server", host)
	var hid := LineEdit.new()
	hid.placeholder_text = L.t("z. B. 541612 (aus der Adresszeile)", "e.g. 541612 (from the address bar)")
	add.call("hostid", L.t("Spielnummer", "Game number"), hid)
	var pl := SpinBox.new()
	pl.min_value = 1
	pl.max_value = 11
	pl.value = 1
	add.call("player", L.t("Deine Spielernummer (Slot)", "Your player number (slot)"), pl)
	var pl_label: Control = gr.get_child(gr.get_child_count() - 2)		# 1.0.43: planets.nu says it itself
	var dir := LineEdit.new()
	dir.placeholder_text = L.t("Ordnername, z. B. HS541612", "folder name, e.g. HS541612")
	add.call("dir", L.t("Ordner", "Folder"), dir)
	var title := LineEdit.new()
	add.call("title", L.t("Name in der Liste", "Name in the list"), title)
	var inbox := LineEdit.new()
	add.call("inbox", L.t("Nur Dateien: Eingangsordner", "Files only: inbox folder"), inbox)
	var rst := LineEdit.new()
	rst.placeholder_text = "player1.rst"
	add.call("rst", L.t("Nur Dateien: RST-Datei", "Files only: RST file"), rst)
	var outbox := LineEdit.new()
	add.call("outbox", L.t("Nur Dateien: Ausgangsordner", "Files only: outbox folder"), outbox)
	# 0.52: the access right away - from another planets.nu game of the account, or user name and password
	var src := OptionButton.new()
	src.add_item(L.t("– mit Benutzername und Passwort anmelden –", "– log in with user name and password –"))
	var src_games := []
	for og in Suite.games:
		if og["host"] == "NU" and FileAccess.file_exists(Suite.game_path(og).path_join("c2nu.ini")):
			src.add_item(L.t("Zugang aus „%s“ übernehmen", "access of “%s”") % og["title"])
			src_games.append(og)
	add.call("src", L.t("Zugang (planets.nu)", "Access (planets.nu)"), src)
	var user := LineEdit.new()
	user.placeholder_text = L.t("Benutzername", "User name")
	add.call("user", L.t("Benutzername", "User name"), user)
	var pw := LineEdit.new()
	pw.secret = true
	pw.placeholder_text = L.t("wird nicht gespeichert", "is not stored")
	add.call("pw", L.t("Passwort", "Password"), pw)
	gr.add_child(_label(""))
	gr.add_child(_show_password(pw, user))
	if src_games.size() > 0:
		src.selected = 1
	var upd := func(_i = 0):
		var nu: bool = host.selected == 0
		var srv: bool = host.selected != 2
		pl.visible = not nu
		pl_label.visible = not nu
		src.disabled = not nu or src_games.is_empty()
		var by_pw: bool = srv and (not nu or src.selected == 0)
		user.editable = by_pw
		pw.editable = by_pw
		# 0.53: PlanetsCentral wants the path of the game on the server (c2connect.pl rst PATH PLAYER)
		hid.placeholder_text = L.t("z. B. 541612 (aus der Adresszeile)", "e.g. 541612 (from the address bar)") if nu else (L.t("Pfad auf dem Server, z. B. u/name/games/1-spiel", "path on the server, e.g. u/name/games/1-game") if srv else "")
	src.item_selected.connect(upd)
	host.item_selected.connect(upd)
	upd.call()
	hid.text_changed.connect(func(t): if dir.text == "" or dir.text.begins_with("NU"): dir.text = "NU" + t.strip_edges())
	d.ok_button_text = L.t("Anlegen", "Create")
	d.add_cancel_button(L.t("Abbrechen", "Cancel"))
	d.confirmed.connect(func():
		if dir.text.strip_edges() == "":
			return
		var hosts := ["NU", "PCC", "FILE"]
		Suite.add_game({"dir": dir.text.strip_edges(), "title": title.text.strip_edges() if title.text.strip_edges() != "" else dir.text.strip_edges(),
			"host": hosts[host.selected], "hostid": hid.text.strip_edges(), "player": 0 if host.selected == 0 else int(pl.value),		# 1.0.43: 0 = the first fetched turn says it
			"inbox": inbox.text.strip_edges(), "rst_file": rst.text.strip_edges(), "outbox": outbox.text.strip_edges()})
		var u := user.text.strip_edges()
		var p := pw.text
		var from := src.selected
		var h: String = hosts[host.selected]
		d.queue_free()
		sel = Suite.games.size() - 1
		_build()
		log_add(L.t("Spiel angelegt.", "Game created."), C_OK)
		for line in Suite.unpack_startup(Suite.game_path(Suite.games[sel])):
			log_add(line, C_DIM)
		var ng: Dictionary = Suite.games[sel]
		if h == "NU" and from > 0 and _copy_access(src_games[from - 1], ng):
			log_add(L.t("Zugang aus „%s“ übernommen. Als Nächstes: „1 · Zug holen“.", "Access of “%s” taken over. Next: “1 · Fetch turn”.") % src_games[from - 1]["title"], C_OK)
		elif h != "FILE" and u != "" and p != "":
			_set_busy(true, "…")
			var ok: bool = await _do_login(ng, u, p)		# 0.53
			log_add(L.t("Angemeldet. Als Nächstes: „1 · Zug holen“.", "Logged in. Next: “1 · Fetch turn”.") if ok else L.t("Anmeldung fehlgeschlagen – „An-/Ummelden“.", "Login failed – “Log in / switch account”."), C_OK if ok else C_RED)
			_set_busy(false)
			if not ok:
				_login_failed(ng)
		elif h != "FILE":
			log_add(L.t("Noch kein Zugang – „An-/Ummelden“.", "No access yet – “Log in / switch account”."), C_GOLD)
		_show_game())
	d.popup_centered()


# 0.52: archive (final ZIP to OldGamesDir or <games>/old games, folder deleted),
# delete (asked twice), only off the list, or cancel
func _remove_dialog(g: Dictionary) -> void:
	var dir := Suite.game_path(g).simplify_path()
	var games := Suite.abs_path(Suite.games_dir).simplify_path()
	var inside: bool = g["dir"] != "" and dir.to_lower().begins_with(games.to_lower() + "/") and dir.length() > games.length() + 1 \
			and dir.to_lower() != Suite.base_dir.trim_suffix("/").to_lower()
	var shared := false
	for og in Suite.games:
		if og["n"] != g["n"] and Suite.game_path(og).simplify_path().to_lower() == dir.to_lower():
			shared = true
	var there := DirAccess.dir_exists_absolute(dir)
	var may_delete := there and inside and not shared
	var old := _old_dir()
	var d := AcceptDialog.new()
	d.theme = theme
	d.title = L.t("Aus der Liste nehmen", "Remove from list")
	var txt := L.t("„%s“ aus der Liste nehmen?\n\n", "Remove “%s” from the list?\n\n") % g["title"]
	if there:
		var cnt := _count_tree(dir)
		txt += L.t("%s\n%d Dateien, %d KB (mit den Sicherungen in ARCH)\n\n", "%s\n%d files, %d KB (with the backups in ARCH)\n\n") % [dir, cnt[0], cnt[1] / 1024]
	else:
		txt += dir + L.t("\n(nicht vorhanden)\n\n", "\n(does not exist)\n\n")
	if may_delete:
		txt += L.t("Archivieren: ZIP nach %s, dann den Spielordner löschen.\nLöschen: den Spielordner ohne Sicherung löschen.\n", "Archive: a ZIP to %s, then the game folder is deleted.\nDelete: the game folder is deleted without a backup.\n") % old
	elif there:
		txt += L.t("Der Ordner wird noch von einem anderen Spiel benutzt oder liegt nicht im Spieleordner – er bleibt.\n", "The folder is used by another game or is not inside the games folder – it stays.\n")
	txt += L.t("Nur aus der Liste: alle Dateien bleiben.", "Only off the list: all files stay.")
	d.dialog_text = txt
	d.ok_button_text = L.t("Abbrechen", "Cancel")
	if may_delete:
		d.add_button(L.t("Archivieren", "Archive"), false, "archive")
		d.add_button(L.t("Löschen", "Delete"), false, "delete")
	d.add_button(L.t("Nur aus der Liste", "Only off the list"), false, "list")
	add_child(d)
	d.confirmed.connect(d.queue_free)
	d.canceled.connect(d.queue_free)
	d.custom_action.connect(func(a: StringName):
		d.hide()							# else the second question cannot be modal
		d.queue_free()
		if Suite.dry_run:
			log_add(L.t("(Probelauf: nichts gelöscht)", "(dry run: nothing deleted)"), C_GOLD)
			return
		if a == "list":
			_take_off_list(g)
			log_add(L.t("Aus der Liste genommen – die Dateien liegen weiter in %s", "Taken off the list – the files stay in %s") % dir, C_OK)
		elif a == "archive":
			var zn := old.path_join(dir.get_file() + "-" + Time.get_datetime_string_from_system().replace("-", "").replace(":", "").replace("T", "-") + ".zip")
			var err := _zip_tree(dir, zn)
			if err != "":
				log_add(err + L.t(" – nichts gelöscht.", " – nothing deleted."), C_RED)
				return
			_take_off_list(g)
			if _delete_tree(dir):
				log_add(L.t("Archiviert nach %s, Spielordner gelöscht.", "Archived to %s, game folder deleted.") % zn, C_OK)
			else:
				log_add(L.t("Archiviert nach %s.", "Archived to %s.") % zn + _not_all_deleted(dir), C_GOLD)
		elif a == "delete":
			var c := ConfirmationDialog.new()
			c.theme = theme
			c.title = L.t("Löschen", "Delete")
			c.dialog_text = L.t("„%s“ wirklich löschen – ohne Sicherung?\nDas lässt sich nicht rückgängig machen.", "Really delete “%s” – without a backup?\nThis cannot be undone.") % g["title"]
			c.ok_button_text = L.t("Löschen", "Delete")
			c.cancel_button_text = L.t("Abbrechen", "Cancel")
			add_child(c)
			c.confirmed.connect(func():
				c.queue_free()
				_take_off_list(g)
				if _delete_tree(dir):
					log_add(L.t("Aus der Liste genommen und gelöscht.", "Taken off the list and deleted."), C_OK)
				else:
					log_add(L.t("Aus der Liste genommen.", "Taken off the list.") + _not_all_deleted(dir), C_GOLD))
			c.canceled.connect(c.queue_free)
			c.popup_centered())
	d.popup_centered()


func _old_dir() -> String:
	if Suite.old_games_dir != "":
		return Suite.abs_path(Suite.old_games_dir)
	return Suite.abs_path(Suite.games_dir).path_join("old games")


func _take_off_list(g: Dictionary) -> void:
	var n: int = g["n"]
	var cnt := Suite.ini.get_int("Global", "Count", 0)
	Suite.ini.remove_section("Game%d" % n)
	for k in range(n + 1, cnt + 1):
		Suite.ini.rename_section("Game%d" % k, "Game%d" % (k - 1))
	Suite.ini.save()
	Suite.ini.put("Global", "Count", str(cnt - 1))
	Suite.reload()
	Suite.forget_server_state()			# GodPlanet: the numbers have moved - ask again
	_msg_logged.clear()
	_prof_hint.clear()
	last_check_unix = -1.0
	sel = 0
	_build()


## all files below dir into one ZIP (the login files only with BackupKeyFiles=1); "" = done
func _zip_tree(dir: String, zn: String) -> String:
	DirAccess.make_dir_recursive_absolute(zn.get_base_dir())
	var z := ZIPPacker.new()
	if z.open(zn) != OK:
		return L.t("FEHLER: ZIP nicht möglich: ", "ERROR: cannot write the ZIP: ") + zn
	var stack := [""]
	while not stack.is_empty():
		var rel: String = stack.pop_back()
		var da := DirAccess.open(dir.path_join(rel))
		if da == null:
			continue
		for sub in da.get_directories():
			stack.append(rel.path_join(sub) if rel != "" else sub)
		for name in da.get_files():
			if not Suite.backup_key_files and name.to_lower() in ["c2nu.ini", "c2nu.bak", "c2connect.ini"]:
				continue
			var rp: String = rel.path_join(name) if rel != "" else name
			z.start_file(rp)
			z.write_file(FileAccess.get_file_as_bytes(dir.path_join(rp)))
			z.close_file()
	z.close()
	if not FileAccess.file_exists(zn):
		return L.t("FEHLER: ZIP fehlt: ", "ERROR: ZIP missing: ") + zn
	return ""


# ================================================================ 1.0.29: import / export

const TRANSFER := "godplanets-game.json"		## in the ZIP: how the game stands in the list; the files lie in game/

## never handed over: login and access key, exchange files of c2nu, other ZIPs (backups hold the login files)
static func transfer_ok(rel: String, registration: bool) -> bool:
	var low := rel.to_lower().replace("\\", "/")
	var n := low.get_file()
	if low.begins_with("arch/") or n.get_extension() in ["zip", "gz", "tmp", "log"]:
		return false
	if n.begins_with("c2nu.") or n.begins_with("c2connect.") or n.begins_with("c2rst") or n.begins_with("c2trn") or n.begins_with("c2sent"):
		return false
	if not registration and (n in ["reg.key", "key.reg", "fizz.bin", "planets.exe"] or n.get_extension() == "trn"):
		return false					# the turn file holds the registration, too
	return true


static func _all_files(dir: String, rel: String = "") -> PackedStringArray:
	var out := PackedStringArray()
	for n in DirAccess.get_files_at(dir.path_join(rel)):
		out.append(rel.path_join(n))
	for d in DirAccess.get_directories_at(dir.path_join(rel)):
		out.append_array(_all_files(dir, rel.path_join(d)))
	return out


static func export_game(g: Dictionary, to: String, registration: bool) -> int:
	var z := ZIPPacker.new()
	var tmp := OS.get_user_data_dir().path_join("transfer.zip")
	if z.open(tmp) != OK:
		return -1
	var s := "Game%d" % g["n"]
	var info := {"format": 1, "from": "GodPlanets " + str(ProjectSettings.get_setting("application/config/version", "")), "turn": Suite.game_turn(g), "registration": registration}
	for k in ["Dir", "Title", "Host", "HostId", "Player", "HostDays", "HostTime"]:
		info[k] = str(Suite.ini.get_value(s, k, ""))
	info["Dir"] = str(info["Dir"]).replace("\\", "/").get_file()
	z.start_file(TRANSFER)
	z.write_file(JSON.stringify(info, "\t").to_utf8_buffer())
	z.close_file()
	var count := 0
	for rel in _all_files(Suite.game_path(g)):
		if transfer_ok(rel, registration):
			z.start_file("game/" + rel)
			z.write_file(FileAccess.get_file_as_bytes(Suite.game_path(g).path_join(rel)))
			z.close_file()
			count += 1
	if g["host"] != "NU":						# 1.0.30: planet names, ship lists ... that the game shares with others
		var have := {}
		for n in DirAccess.get_files_at(Suite.game_path(g)):
			have[n.to_upper()] = true
		for dir in [Suite.base_dir + "vpa64/", Suite.base_dir]:
			for n in DirAccess.get_files_at(dir):
				if n.to_upper() in Suite.SHARED_FILES and not have.has(n.to_upper()):
					have[n.to_upper()] = true
					z.start_file("game/" + n)
					z.write_file(FileAccess.get_file_as_bytes(dir + n))
					z.close_file()
					count += 1
	z.close()
	var b := FileAccess.get_file_as_bytes(tmp)
	DirAccess.remove_absolute(tmp)
	var f := FileAccess.open(to, FileAccess.WRITE)
	if f == null:
		return -1
	f.store_buffer(b)
	f.close()
	return count if FileAccess.get_file_as_bytes(to) == b else -1


## what is in a ZIP: {"info": {...} or {}, "names": {name in the ZIP: name in the game folder}}; {} = not readable
static func read_transfer(z: ZIPReader) -> Dictionary:
	var info := {}
	var names := {}
	var list := []
	for n in z.get_files():
		if n == "" or n.ends_with("/") or n.ends_with("\\") or n.find("..") >= 0 or n.find(":") >= 0 or n[0] == "/" or n[0] == "\\":
			continue
		list.append(n)
	if TRANSFER in list:
		var j: Variant = JSON.parse_string(z.read_file(TRANSFER).get_string_from_utf8())
		if not (j is Dictionary):
			return {}
		info = j
		for n in list:
			if n.begins_with("game/"):
				names[n] = n.substr(5)
	else:									# any other ZIP: one folder around everything is left out
		var top: String = list[0].get_slice("/", 0) + "/" if not list.is_empty() and list[0].find("/") > 0 else ""
		if top != "" and not list.all(func(n): return n.begins_with(top)):
			top = ""
		for n in list:
			names[n] = n.substr(top.length())
	return {"info": info, "names": names}


static func _write_files(z: ZIPReader, names: Dictionary, dir: String) -> int:
	var n_ok := 0
	for n in names:
		var to: String = dir.path_join(names[n].replace("\\", "/"))
		DirAccess.make_dir_recursive_absolute(to.get_base_dir())
		var o := FileAccess.open(to, FileAccess.WRITE)
		if o != null:
			o.store_buffer(z.read_file(n))
			o.close()
			n_ok += 1
	return n_ok


func _download_dir() -> String:
	if OS.get_name() == "Android":
		return "/storage/emulated/0/Download"
	return OS.get_user_data_dir().path_join("Download") if Suite.mobile() else OS.get_system_dir(OS.SYSTEM_DIR_DOWNLOADS)


## in a small window, too: on a phone the report lies below the edge
func _text_note(t: String, c: Color) -> void:
	log_add(t.replace("\n", " "), c)
	var d := _dialog("GodPlanets")
	d.dialog_text = t
	d.dialog_autowrap = true
	d.min_size = Vector2i(560, 0)
	d.confirmed.connect(d.queue_free)
	d.popup_centered()


func _file_dialog(save: bool, name: String, cb: Callable) -> void:
	var fd := FileDialog.new()
	fd.theme = theme
	fd.access = FileDialog.ACCESS_FILESYSTEM
	fd.file_mode = FileDialog.FILE_MODE_SAVE_FILE if save else FileDialog.FILE_MODE_OPEN_FILE
	fd.use_native_dialog = true
	fd.title = L.t("Spiel exportieren", "Export the game") if save else L.t("Spiel importieren", "Import a game")
	fd.add_filter("*.zip", "ZIP")
	fd.current_dir = _download_dir()
	if save:
		fd.current_file = name
	fd.min_size = _fit(Vector2i(820, 560))
	add_child(fd)
	fd.canceled.connect(fd.queue_free)
	fd.file_selected.connect(func(path: String):
		fd.queue_free()
		cb.call_deferred(path))
	fd.popup_centered()


func _export_dialog() -> void:
	var g := _game()
	if busy or g.is_empty():
		return
	var d := _dialog(L.t("Spiel exportieren", "Export the game"))
	var v := VBoxContainer.new()
	v.add_theme_constant_override("separation", 8)
	d.add_child(v)
	v.add_child(_label(L.t("„%s“ als eine Datei, zum Weitergeben oder für ein anderes Gerät.", "“%s” as one file, to hand over or for another device.") % g["title"]))
	v.add_child(_label(L.t("Nicht dabei: Anmeldung, Zugangsschlüssel und Sicherungen.", "Not included: login, access key and backups."), 0, C_DIM))
	if g["host"] == "NU":
		v.add_child(_label(L.t("Offene Befehle vorher hochladen: Der Zug wird dort neu geholt.", "Upload open orders first: the turn is fetched again there."), 0, C_GOLD))
	var reg := CheckBox.new()
	reg.text = L.t("Registrierung mitnehmen (FIZZ.BIN, REG.KEY) – nur für dich selbst!", "Take the registration along (FIZZ.BIN, REG.KEY) – only for yourself!")
	v.add_child(reg)
	d.ok_button_text = L.t("Exportieren", "Export")
	d.add_cancel_button(L.t("Abbrechen", "Cancel"))
	d.confirmed.connect(func():
		var with_reg := reg.button_pressed
		d.queue_free()
		var name: String = "GodPlanets-%s.zip" % str(g["dir"]).replace("\\", "/").get_file().validate_filename()
		if Suite.mobile():
			DirAccess.make_dir_recursive_absolute(_download_dir())
			var t := Time.get_datetime_string_from_system().replace("-", "").replace(":", "").replace("T", "-").left(13)
			_export_to.call_deferred(g, _download_dir().path_join(name.get_basename() + "-" + t + ".zip"), with_reg)
		else:
			_file_dialog(true, name, func(path): _export_to(g, path, with_reg)))
	d.popup_centered()


func _export_to(g: Dictionary, path: String, with_reg: bool) -> void:
	if path.get_extension().to_lower() != "zip":
		path += ".zip"
	var n := export_game(g, path, with_reg)
	if n < 0:
		_text_note(L.t("FEHLER: Die Datei lässt sich nicht schreiben:\n%s", "ERROR: the file cannot be written:\n%s") % win(path), C_RED)
	else:
		_text_note(L.t("Exportiert (%d Dateien):\n%s", "Exported (%d files):\n%s") % [n, win(path)] + (L.t("\n\nMit deiner Registrierung – nicht weitergeben!", "\n\nWith your registration – do not hand it over!") if with_reg else ""), C_GOLD if with_reg else C_OK)


func _import_dialog() -> void:
	if busy:
		return
	if not Suite.mobile():
		_file_dialog(false, "", import_file)
		return
	if OS.get_name() == "Android" and not Suite.all_files_access():
		_ask_folder(true)
		return
	var dir := _download_dir()
	var list := Array(DirAccess.get_files_at(dir)).filter(func(n): return n.to_lower().ends_with(".zip"))
	list.sort_custom(func(x, y): return FileAccess.get_modified_time(dir.path_join(x)) > FileAccess.get_modified_time(dir.path_join(y)))
	var d := _dialog(L.t("Spiel importieren", "Import a game"))
	d.ok_button_text = L.t("Abbrechen", "Cancel")
	d.confirmed.connect(d.queue_free)
	var v := VBoxContainer.new()
	d.add_child(v)
	v.add_child(_label(L.t("ZIP-Dateien in „Download“, die neueste oben:", "ZIP files in “Download”, the newest first:") if not list.is_empty() else L.t("In „Download“ liegt keine ZIP-Datei.", "There is no ZIP file in “Download”."), 0, C_DIM))
	for n in list.slice(0, 8):
		var zb := _button(n, func():
			d.queue_free()
			import_file(dir.path_join(n)))
		zb.clip_text = true
		zb.custom_minimum_size.x = 640
		v.add_child(zb)
	d.popup_centered()


func import_file(path: String) -> void:
	var z := ZIPReader.new()
	var tr := {}
	if z.open(path) == OK:
		tr = read_transfer(z)
	if tr.is_empty() or tr["names"].is_empty():
		_text_note(L.t("FEHLER: Das ist keine lesbare ZIP mit einem Spiel.", "ERROR: this is no readable ZIP with a game."), C_RED)
		return
	if tr["info"].is_empty():				# no export of GodPlanets: its files go into the selected game
		var cur := _game()
		if cur.is_empty():
			_text_note(L.t("Diese ZIP ist kein Export von GodPlanets. Lege zuerst mit „+ Neues Spiel“ das Spiel an, dann kommen die Dateien dort hinein.", "This ZIP is no export of GodPlanets. First create the game with “+ New game”, then the files go in there."), C_GOLD)
		elif await _ask_yes(L.t("Dateien übernehmen", "Take over files"), L.t("Diese ZIP ist kein Export von GodPlanets.\n%d Dateien in das Spiel „%s“ übernehmen?\nGleichnamige Dateien werden ersetzt.", "This ZIP is no export of GodPlanets.\nTake %d files into the game “%s”?\nFiles of the same name are replaced.") % [tr["names"].size(), cur["title"]]):
			var c := _write_files(z, tr["names"], Suite.game_path(cur))
			_text_note(L.t("%d von %d Dateien übernommen.", "%d of %d files taken over.") % [c, tr["names"].size()], C_OK if c == tr["names"].size() else C_RED)
			_show_game()
		return
	var info: Dictionary = tr["info"]
	var dir := str(info.get("Dir", "")).validate_filename().strip_edges()
	if dir == "" or dir.begins_with("."):
		dir = "import"
	var name := dir
	var k := 1
	while DirAccess.dir_exists_absolute(Suite.game_path({"dir": name})) or Suite.games.any(func(x): return str(x["dir"]).to_lower() == name.to_lower()):
		k += 1
		name = "%s-%d" % [dir, k]
	if k > 1 and not await _ask_yes(L.t("Spiel importieren", "Import a game"), L.t("Den Spielordner „%s“ gibt es schon, er bleibt unverändert.\nDas Spiel als „%s“ zusätzlich anlegen?", "The game folder “%s” is there already, it stays as it is.\nCreate the game as “%s” in addition?") % [dir, name]):
		return
	var host := str(info.get("Host", "FILE")).to_upper()
	var title := str(info.get("Title", name))
	Suite.add_game({"dir": name, "title": title if k == 1 else "%s (%d)" % [title, k], "host": host if host in ["NU", "PCC", "FILE"] else "FILE", "hostid": str(info.get("HostId", "")), "player": clampi(int(str(info.get("Player", "1"))), 1, 11)})
	var g: Dictionary = Suite.games[Suite.games.size() - 1]
	for key in ["HostDays", "HostTime"]:
		if str(info.get(key, "")) != "":
			Suite.ini.put("Game%d" % g["n"], key, str(info[key]))
	Suite.reload()
	var c := _write_files(z, tr["names"], Suite.game_path(g))
	sel = Suite.games.size() - 1
	_build()
	var good: bool = c == tr["names"].size()
	_text_note((L.t("„%s“ importiert, %d Dateien.", "“%s” imported, %d files.") % [title, c] if good else L.t("FEHLER: nur %d von %d Dateien geschrieben.", "ERROR: only %d of %d files written.") % [c, tr["names"].size()])
		+ (L.t("\n\nJetzt mit dem eigenen Konto anmelden („An-/Ummelden“) und den Zug holen.", "\n\nNow log in with your own account (“Log in / switch account”) and fetch the turn.") if host != "FILE" else ""), C_OK if good else C_RED)


# ---------------------------------------------------------------- Android: the folder GodPlanets

func _ask_folder(needed: bool = false) -> void:
	if await _ask_yes(L.t("Ordner „GodPlanets“", "Folder “GodPlanets”"), (L.t("Zum Importieren braucht GodPlanets den Dateizugriff.\n\n", "To import GodPlanets needs the access to files.\n\n") if needed else "")
			+ L.t("Deine Spiele können in einem normalen Ordner „GodPlanets“ neben „Download“ liegen,\nerreichbar mit der Datei-App und vom PC. Android öffnet dafür die Einstellung\n„Zugriff auf alle Dateien“. Danach mit der Zurück-Geste hierher.", "Your games can lie in a normal folder “GodPlanets” next to “Download”, reachable\nwith the file app and from the PC. Android opens the setting “All files access”\nfor it. Then come back here with the back gesture."), L.t("Weiter", "Continue"), L.t("Jetzt nicht", "Not now")):
		OS.request_permission("android.permission.MANAGE_EXTERNAL_STORAGE")
	else:
		var f := FileAccess.open(OS.get_user_data_dir().path_join("no_folder"), FileAccess.WRITE)
		if f != null:
			f.close()


## back from the settings with the access: the games move to the visible folder
func _folder_granted() -> void:
	if not Suite.private_dir or busy or vpa_screen != null or not Suite.all_files_access():
		return
	if not Suite.to_shared_folder():
		_text_note(L.t("FEHLER: Der Ordner „GodPlanets“ lässt sich nicht füllen. Die Spiele bleiben, wo sie sind.", "ERROR: the folder “GodPlanets” cannot be filled. The games stay where they are."), C_RED)
		return
	Suite._unpack_mobile()
	Suite.load_all()
	sel = 0
	_build()
	_text_note(L.t("Die Spiele liegen jetzt im Ordner „GodPlanets“ neben „Download“:\ngames = Spiele, vpa64 = Programmdateien.", "The games now lie in the folder “GodPlanets” next to “Download”:\ngames = games, vpa64 = program files."), C_OK)


func _not_all_deleted(dir: String) -> String:
	return L.t(" Einige Dateien ließen sich nicht löschen (noch geöffnet?): ", " Some files could not be deleted (still open?): ") + dir


## [number of files, bytes] below dir
func _count_tree(dir: String) -> Array:
	var da := DirAccess.open(dir)
	var out := [0, 0]
	if da == null:
		return out
	for name in da.get_files():
		out[0] += 1
		var f := FileAccess.open(dir.path_join(name), FileAccess.READ)
		if f != null:
			out[1] += f.get_length()
	for sub in da.get_directories():
		if da.is_link(sub):
			continue
		var r := _count_tree(dir.path_join(sub))
		out[0] += r[0]
		out[1] += r[1]
	return out


## true = everything is gone
func _delete_tree(dir: String) -> bool:
	var da := DirAccess.open(dir)
	if da == null:
		return false
	da.include_hidden = true
	var ok := true
	for sub in da.get_directories():
		if da.is_link(sub):			# a link goes, not what it points to
			ok = DirAccess.remove_absolute(dir.path_join(sub)) == OK and ok
		else:
			ok = _delete_tree(dir.path_join(sub)) and ok
	for name in da.get_files():
		var fn := dir.path_join(name)
		if OS.get_name() == "Windows" and FileAccess.get_read_only_attribute(fn):
			FileAccess.set_read_only_attribute(fn, false)
		ok = DirAccess.remove_absolute(fn) == OK and ok
	return DirAccess.remove_absolute(dir) == OK and ok


## 0.52: the access key belongs to the planets.nu account - user, apikey and cookies from one game into another
func _copy_access(from_g: Dictionary, to_g: Dictionary) -> bool:
	var src := Suite.game_path(from_g).path_join("c2nu.ini")
	if not FileAccess.file_exists(src):
		return false
	var keep := PackedStringArray()
	for line in FileAccess.get_file_as_string(src).split("\n"):
		var l := line.strip_edges()
		if l.begins_with("user=") or l.begins_with("apikey=") or l.begins_with("cookie_"):
			keep.append(l)
	if keep.is_empty():
		return false
	var dst_dir := Suite.game_path(to_g)
	DirAccess.make_dir_recursive_absolute(dst_dir)
	# 0.53: switching the account of a game: its other lines stay, only the access is replaced
	var dst := dst_dir.path_join("c2nu.ini")
	if FileAccess.file_exists(dst):
		var other := PackedStringArray()
		for line in FileAccess.get_file_as_string(dst).split("\n"):
			var l := line.strip_edges()
			if l != "" and not (l.begins_with("user=") or l.begins_with("apikey=") or l.begins_with("cookie_")):
				other.append(l)
		other.append_array(keep)
		keep = other
	var f := FileAccess.open(dst, FileAccess.WRITE)
	if f == null:
		return false
	f.store_string("\n".join(keep) + "\n")
	f.close()
	return true


## 0.55: a menu right below its button (above it when the window has no room below)
func _popup_below(m: PopupMenu, b) -> void:
	if b == null or not is_instance_valid(b):
		m.popup_centered()
		return
	m.reset_size()
	var r: Rect2 = b.get_global_rect()
	var sz := m.get_contents_minimum_size()
	var win := get_viewport().get_visible_rect().size
	var y := r.position.y + r.size.y + 2
	if y + sz.y > win.y:
		y = r.position.y - sz.y - 2
	var x := clampf(r.position.x, 0, max(0.0, win.x - sz.x))
	m.popup(Rect2i(Vector2i(int(x), int(y)), Vector2i(int(max(sz.x, r.size.x)), int(sz.y))))


func _vpa_settings_menu(g: Dictionary) -> void:
	var m := PopupMenu.new()
	m.theme = theme
	var vdir := Suite.abs_path(Suite.vpa64).get_base_dir()
	var files := [[vdir.path_join("VPA64.INI"), "VPA64.INI.cat", L.t("VPA64.INI – für alle Spiele", "VPA64.INI – for all games")],
		[Suite.game_path(g).path_join("VPA64ADDON.INI"), "VPA64ADDON.INI.cat", L.t("VPA64ADDON.INI – Zusätze dieses Spiels", "VPA64ADDON.INI – add-ons of this game")],
		[Suite.game_path(g).path_join("VPA64CM%d.INI" % g["player"]), "VPA64CM.INI.cat", L.t("Liste der häufigen Fehler (Umschalt-F11)", "list of common mistakes (Shift-F11)")],
		[Suite.game_path(g).path_join("VPA64CLR%d.INI" % g["player"]), "VPA64CLR.INI.cat", L.t("Verbündete und Gegner (Farben)", "allies and enemies (colours)")]]
	m.add_separator(L.t("Welche Einstellungen?", "Which settings?"))	# 0.55
	for i in files.size():
		m.add_item(files[i][2], i)
	add_child(m)
	m.id_pressed.connect(func(id):
		var f: Array = files[id]
		# 0.56: a missing file is no longer refused with "VPA64 creates it on its
		# first start" (wrong: VPA64 writes it only when saved in VPA64); the
		# editor shows the defaults and creates the file when saving
		var names := {}
		if f[1] == "VPA64CLR.INI.cat":		# 1.0.34
			for r in range(1, 12):
				names["RACECOLOR%d" % r] = _race_short(g, r)
		_open_settings(f[0], f[1], "", names)
		m.queue_free())
	_popup_below(m, extra_btn.get("vpa_settings", null))


# 0.53: the collection of help files - Alt-F1 of VPA moved into the suite.
# VPA64SUITE.INI [Helps] Count / Help1=Title|Target ...; [Global] HelpViewer
func _helps_menu() -> void:
	var list: Array = Suite.helps()
	var m := PopupMenu.new()
	m.theme = theme
	if FileAccess.file_exists(Suite.shared_file("TIPPS.md", "res://suite/guide/TIPPS.md")):		# GodPlanet: only when the page is there
		m.add_item("1st start", 1007)		# 1.0.50: the text of the release, made by tools/readme.py
		m.add_item(L.t("Tipps und Tricks", "Tips and tricks"), 1003)
		m.add_item(L.t("Rassen: Tipps und Vergleich", "Races: tips and comparison"), 1005)		# 1.0.49
		m.add_item("Friendly Codes", 1004)		# 1.0.35
		m.add_item(L.t("Host Order: was wann passiert", "Host order: what happens when"), 1006)		# 1.0.49
		m.add_item("History", 1008)		# 1.0.50: "What is new" of the guide, made by tools/readme.py
		m.add_separator()
	for i in list.size():
		m.add_item(list[i]["title"] + {"": "", "ext": L.t("  (extern)", "  (external)"), "web": L.t("  (Web)", "  (web)")}[Suite.help_kind(list[i])], i)		# 1.0.36
	if list.is_empty():
		m.add_item(L.t("(noch keine Hilfen eingetragen)", "(no help files yet)"), 999)
		m.set_item_disabled(m.get_item_index(999), true)
	m.add_separator()
	m.add_item(L.t("Hilfe hinzufügen …", "Add a help file …"), 1000)
	m.add_item(L.t("Hilfen bearbeiten …", "Edit help files …"), 1001)
	m.add_item(L.t("Hilfen im Texteditor …", "Help files in the text editor …"), 1002)
	add_child(m)
	m.id_pressed.connect(func(id):
		m.queue_free()
		if id == 1000:
			_edit_helps_dialog(true)
		elif id == 1001:
			_edit_helps_dialog(false)
		elif id == 1002:
			Suite.save_helps(list)			# 0.57: the lines must be in the file to be edited there
			OS.create_process(Suite.exe_path(Suite.editor), PackedStringArray([win(Suite.ini_path())]))
		elif id == 1003:
			_open_md("TIPPS.md", "TIPS.md")
		elif id == 1004:
			_open_md("CODES_DE.md", "CODES_EN.md")
		elif id == 1005:
			_open_md("RASSEN.md", "RACES.md")
		elif id == 1006:
			_open_md("HOSTORDER_DE.md", "HOSTORDER_EN.md")
		elif id == 1007:
			_open_md("START_DE.md", "START_EN.md")
		elif id == 1008:
			_open_md("HISTORY_DE.md", "HISTORY_EN.md")
		elif id >= 0 and id < list.size():
			_open_help(list[id]))
	m.close_requested.connect(m.queue_free)
	_popup_below(m, helps_btn)		# 0.55


func _open_help(h: Dictionary) -> void:
	var target: String = Suite.help_target(h["path"])
	var web: bool = target.find("://") > 0
	if not web and not FileAccess.file_exists(target) and not DirAccess.dir_exists_absolute(target):
		log_add(L.t("Hilfe „%s“: %s nicht gefunden.", "Help “%s”: %s not found.") % [h["title"], win(target)], C_RED)
		return
	if Suite.help_kind(h) == "" and not DirAccess.dir_exists_absolute(target):		# 1.0.36: in the suite itself
		_open_reader(target, "")
		log_add(L.t("Hilfe geöffnet: ", "Help opened: ") + h["title"], C_DIM)
		return
	var viewer := Suite.help_viewer.strip_edges()
	if web or viewer == "":			# 0.57: a web address always in the browser
		if OS.shell_open(target if web else win(target)) != OK:
			log_add(L.t("Hilfe „%s“ lässt sich nicht öffnen.", "Help “%s” cannot be opened.") % h["title"], C_RED)
			return
	elif OS.create_process(Suite.exe_path(viewer), PackedStringArray([win(target)])) < 0:
		log_add(L.t("HelpViewer „%s“ lässt sich nicht starten.", "HelpViewer “%s” cannot be started.") % viewer, C_RED)
		return
	log_add(L.t("Hilfe geöffnet: ", "Help opened: ") + h["title"] + (L.t(" (im Browser)", " (in the browser)") if web else L.t(" (in einem anderen Programm)", " (in another program)")), C_DIM)


## 0.57: the help files with two fields each: name and target (file or web
## address).  add = only one new entry, else the whole list.
func _edit_helps_dialog(add: bool) -> void:
	var list: Array = Suite.helps()
	var d := ConfirmationDialog.new()
	d.title = L.t("Hilfe hinzufügen", "Add a help file") if add else L.t("Hilfen bearbeiten", "Edit help files")
	d.theme = theme
	d.ok_button_text = L.t("Speichern", "Save")
	d.cancel_button_text = L.t("Abbrechen", "Cancel")
	d.dialog_hide_on_ok = false
	add_child(d)
	var v := VBoxContainer.new()
	d.add_child(v)
	var headline := HBoxContainer.new()
	v.add_child(headline)
	var h1 := _label(L.t("1. Name", "1. Name"), 0, C_DIM)
	h1.custom_minimum_size.x = 300
	headline.add_child(h1)
	headline.add_child(_label(L.t("2. Ziel (Datei oder Internetadresse)", "2. Target (file or web address)"), 0, C_DIM))
	var sc := ScrollContainer.new()
	sc.horizontal_scroll_mode = ScrollContainer.SCROLL_MODE_DISABLED
	sc.custom_minimum_size = Vector2(900, 60 if add else mini(440, 50 * maxi(list.size(), 1) + 10))
	sc.size_flags_vertical = Control.SIZE_EXPAND_FILL
	v.add_child(sc)
	var box := VBoxContainer.new()
	box.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	sc.add_child(box)
	var warn := _label("", 0, C_RED)
	v.add_child(warn)
	for h in ([{"title": "", "path": ""}] if add else list):
		_help_row(box, h, not add)
	d.canceled.connect(d.queue_free)
	d.confirmed.connect(func():
		var out: Array = list.duplicate() if add else []
		for row in box.get_children():
			if row.is_queued_for_deletion():
				continue
			var t: String = row.get_child(0).text.strip_edges()
			var p: String = Suite.help_store_target(row.get_child(1).text)
			if t == "" or p == "":
				warn.text = L.t("Bitte Name und Ziel ausfüllen.", "Please fill in name and target.")
				return
			out.append({"title": t, "path": p, "ext": row.get_child(2).visible and not row.get_child(2).button_pressed})
		if Suite.save_helps(out):
			log_add(L.t("Hilfen gespeichert.", "Help files saved."), C_OK)
		else:
			log_add(L.t("FEHLER: VPA64SUITE.INI kann nicht geschrieben werden.", "ERROR: VPA64SUITE.INI cannot be written."), C_RED)
		d.queue_free())
	d.popup_centered()
	if add:
		box.get_child(0).get_child(0).grab_focus()


## 0.57: one line of the dialog: name, target, file chooser, delete
func _help_row(box: VBoxContainer, h: Dictionary, can_delete: bool) -> void:
	var row := HBoxContainer.new()
	box.add_child(row)
	var name_edit := LineEdit.new()
	name_edit.text = h["title"]
	name_edit.custom_minimum_size.x = 300
	row.add_child(name_edit)
	var target := LineEdit.new()
	target.text = h["path"]
	target.placeholder_text = L.t("https://…  oder Datei", "https://…  or file")
	target.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	row.add_child(target)
	var intern := CheckBox.new()		# 1.0.36: only for what the suite can show
	intern.text = L.t("intern", "internal")
	intern.tooltip_text = L.t("In der Suite anzeigen (.md und .txt); ohne Haken öffnet sie ein anderes Programm", "Show it in the suite (.md and .txt); without the tick another program opens it")
	intern.button_pressed = not h.get("ext", false)
	var fits := func(_t: String): intern.visible = target.text.find("://") < 0 and target.text.replace("\"", "").strip_edges().get_extension().to_lower() in ["md", "txt"]
	target.text_changed.connect(fits)
	fits.call("")
	row.add_child(intern)
	var fb := _button("…", func(): _choose_help_file(row, target, name_edit))
	fb.tooltip_text = L.t("Datei wählen", "Choose a file")
	row.add_child(fb)
	if can_delete:
		var x := _button("×", row.queue_free)
		x.tooltip_text = L.t("Eintrag löschen", "Delete the entry")
		row.add_child(x)


func _choose_help_file(row: Control, target: LineEdit, name_edit: LineEdit) -> void:
	var fd := FileDialog.new()
	fd.theme = theme
	fd.access = FileDialog.ACCESS_FILESYSTEM
	fd.file_mode = FileDialog.FILE_MODE_OPEN_FILE
	fd.title = L.t("Hilfedatei wählen", "Choose a help file")
	fd.current_dir = Suite.base_dir
	fd.min_size = _fit(Vector2i(820, 560))
	row.add_child(fd)
	fd.canceled.connect(fd.queue_free)
	fd.file_selected.connect(func(path: String):
		fd.queue_free()
		target.text = Suite.help_store_target(path)
		target.text_changed.emit(target.text)
		if name_edit.text.strip_edges() == "":
			name_edit.text = path.replace("\\", "/").get_file())
	fd.popup_centered()


# ================================================================ overlays

func _close_overlay() -> void:
	if overlay != null:
		overlay.queue_free()
		overlay = null


func _keep_font(size: int) -> void:
	Suite.gui_font = size
	Suite.ini.put("Global", "GuiFontSize", str(size))


func _open_guide() -> void:
	_open_md("LIESMICH.md", "README.md")


## 0.57: the guide or the tips page, German and English file next to the suite
func _open_md(de_name: String, en_name: String) -> void:
	var de: String = Suite.shared_file(de_name, "res://suite/guide/" + de_name)
	var en: String = Suite.shared_file(en_name, "res://suite/guide/" + en_name)
	if L.is_en():
		_open_reader(en, de)
	else:
		_open_reader(de, en)


func _open_reader(path: String, other: String) -> void:
	var gs := load("res://suite/scripts/guide_view.gd")
	if gs == null:
		return
	_close_overlay()
	overlay = gs.new()
	overlay.set_anchors_preset(Control.PRESET_FULL_RECT)
	add_child(overlay)
	if Suite.mobile():
		_safe_edges()
	overlay.font_size = Suite.gui_font
	if overlay.has_signal("font_size_changed"):
		overlay.font_size_changed.connect(_keep_font)
	overlay.closed.connect(_close_overlay)
	overlay.open(path, other)


func _open_settings(file: String, cat: String, section_filter: String, names := {}) -> void:
	var es := load("res://suite/scripts/settings_editor.gd")
	if es == null:
		return
	_close_overlay()
	overlay = es.new()
	overlay.set_anchors_preset(Control.PRESET_FULL_RECT)
	add_child(overlay)
	if Suite.mobile():
		_safe_edges()
	overlay.font_size = Suite.gui_font
	if overlay.has_signal("font_size_changed"):
		overlay.font_size_changed.connect(_keep_font)
	overlay.closed.connect(func(_saved): _close_overlay(); Suite.reload(); theme = _make_theme(Suite.gui_font); _build())
	if overlay.has_signal("open_external"):
		overlay.open_external.connect(func(p): OS.create_process(Suite.exe_path(Suite.editor), PackedStringArray([win(p)])))
	overlay.names = names
	overlay.open(file, Suite.shared_file("help/" + cat, "res://suite/help/" + cat), section_filter)


func _unhandled_input(ev: InputEvent) -> void:
	if overlay != null:
		return
	if ev is InputEventKey and ev.pressed and ev.ctrl_pressed:
		if ev.keycode == KEY_PLUS or ev.keycode == KEY_KP_ADD or ev.keycode == KEY_EQUAL:
			_zoom(1)
		elif ev.keycode == KEY_MINUS or ev.keycode == KEY_KP_SUBTRACT:
			_zoom(-1)
	elif ev is InputEventKey and ev.pressed and ev.keycode == KEY_F1:
		_open_guide()


func _zoom(d: int) -> void:
	var s := clampi(Suite.gui_font + d, 11, 40)
	if s == Suite.gui_font:
		return
	_keep_font(s)
	theme = _make_theme(s)
	_build()


# ---------------------------------------------------------------- 0.45
# messages of the players (VPA64CHAT.TXT, written by c2nu.pl when fetching and
# on every look at the server) and catching up on missing turns - both as in
# the console suite ([M] and [#])

var _msg_logged := {}


func _race_short(g: Dictionary, r: int) -> String:
	if r == 0:
		return "Host"
	var res := L.t("Spieler ", "Player ") + str(r)
	if r < 1 or r > 11:
		return res
	var f := FileAccess.open(Suite.game_path(g).path_join("RACE.NM"), FileAccess.READ)
	if f == null:
		return res
	f.seek(11 * 30 + (r - 1) * 20)
	var b := f.get_buffer(20)
	f.close()
	var t := ""
	for c in b:
		if c >= 32:
			t += char(c)
	t = t.strip_edges()
	return res if t == "" else "%s (%d)" % [t, r]


## the lines of VPA64CHAT.TXT: [id, turn, date, dir, race, text]
func _chat(g: Dictionary) -> Array:
	var fn := Suite.game_path(g).path_join("VPA64CHAT.TXT")
	var out := []
	if not FileAccess.file_exists(fn):
		return out
	for line in _cp437(FileAccess.get_file_as_bytes(fn)).split("\n"):
		var f := line.strip_edges(false, true).split("\t")
		if f.size() < 6:
			continue
		var txt := f[5]
		for j in range(6, f.size()):
			txt += " " + f[j]
		out.append([f[0], f[1], _local_date(f[2]), f[3], int(f[4]) if f[4].is_valid_int() else 0, txt])
	# 0.49: sent ones (VPA64CHAT.SNT, c2nu 0.4.38: "D<date time>" first) - unless the list has them
	var snt := Suite.game_path(g).path_join("VPA64CHAT.SNT")
	if FileAccess.file_exists(snt):
		var have := {}
		for m in out:
			if m[3] == "O" or (m[3] == "P" and m[4] == int(g["player"])):		# 1.0.53: own ones to all too
				have[str(m[5]).strip_edges().substr(0, 40)] = true
		for line in _cp437(FileAccess.get_file_as_bytes(snt)).split("\n"):
			var f := line.strip_edges(false, true).split("\t")
			var date := ""
			if f.size() > 0 and f[0].begins_with("D"):
				date = f[0].substr(1)
				f.remove_at(0)
			if f.size() < 3:
				continue
			var txt := f[2]
			for j in range(3, f.size()):
				txt += " " + f[j]
			if have.has(txt.strip_edges().substr(0, 40)):
				continue
			out.append(["s", f[0], date, "O", int(f[1]) if f[1].is_valid_int() else 0, txt])
		out.sort_custom(func(a, b): return int(a[1]) < int(b[1]) if int(a[1]) != int(b[1]) else str(a[2]) < str(b[2]))
	return out


## 1.0.17: "2026-12-23 13:39" from UTC (VPA64CHAT.TXT) to local time, as VPA64CHAT.SNT has it
func _local_date(s: String) -> String:
	if s.length() != 16:
		return s
	var bias: int = Time.get_time_zone_from_system()["bias"] * 60
	return Time.get_datetime_string_from_unix_time(int(Time.get_unix_time_from_datetime_string(s.replace(" ", "T") + ":00")) + bias, true).substr(0, 16)


func _msg_is_new(m: Array, seen: int) -> bool:
	return m[0] != "" and m[0].substr(0, 1).is_valid_int() and int(m[0]) > seen


func _msg_head(g: Dictionary, m: Array) -> String:
	var h := ""
	if m[3] == "O":
		h = L.t("an alle", "to all") if m[4] == int(g["player"]) else L.t("an ", "to ") + _race_short(g, m[4])
	elif m[3] == "P":
		h = _race_short(g, m[4]) + L.t(" an alle", " to all")
	else:
		h = L.t("Diplomatie", "Diplomacy") if m[0].begins_with("m") else _race_short(g, m[4])
	return L.t("Zug ", "Turn ") + m[1] + ("" if m[2] == "" else " " + m[2]) + "  " + h


## below, in the report: the new messages, short (they stay new until read)
func _log_new_messages(g: Dictionary) -> void:
	var seen := Suite.seen_msg(g)
	var first := true
	for m in _chat(g):
		if not _msg_is_new(m, seen) or m[3] == "O":
			continue
		if first:
			log_add(L.t("Neue Nachrichten in %s:", "New messages in %s:") % g["title"], C_GOLD)
			first = false
		var t: String = m[5]
		log_add("  " + _msg_head(g, m) + ": " + (t if t.length() <= 220 else t.substr(0, 220) + " …"))
	if not first:
		log_add(L.t("  (ganz: „Nachrichten lesen“)", "  (in full: “Read messages”)"), C_DIM)


func _messages_dialog(g: Dictionary) -> void:
	var msgs := _chat(g)
	var d := _dialog(L.t("Nachrichten – ", "Messages – ") + g["title"])
	d.min_size = _fit(Vector2i(900, 640))
	var v := VBoxContainer.new()
	d.add_child(v)
	var opt := OptionButton.new()
	opt.add_item(L.t("Neue und die letzten 15", "New ones and the last 15"))
	opt.add_item(L.t("Alle", "All"))
	opt.add_item(L.t("Alle ohne Diplomatie-Meldungen", "All without diplomacy notes"))
	v.add_child(opt)
	var rt := RichTextLabel.new()
	rt.selection_enabled = true
	rt.context_menu_enabled = true
	rt.focus_mode = Control.FOCUS_CLICK
	rt.size_flags_vertical = Control.SIZE_EXPAND_FILL
	rt.custom_minimum_size = Vector2(_fit(Vector2i(860, 540)))
	rt.add_theme_font_override("normal_font", _mono())
	v.add_child(rt)
	var seen := Suite.seen_msg(g)
	var fill := func(mode: int) -> void:
		rt.clear()
		var shown := 0
		for i in msgs.size():
			var m: Array = msgs[i]
			var isnew := _msg_is_new(m, seen)
			if mode == 2 and m[0].begins_with("m"):
				continue
			if mode == 0 and not isnew and i < msgs.size() - 15:
				continue
			rt.push_color(C_GOLD if isnew else (Color("#7fc8ff") if m[3] == "O" else C_DIM))
			rt.add_text((L.t("NEU ", "NEW ") if isnew else "    ") + _msg_head(g, m) + "\n")
			rt.pop()
			rt.add_text("    " + m[5] + "\n\n")
			shown += 1
		if shown == 0:
			rt.add_text(L.t("Keine Nachrichten (VPA64CHAT.TXT entsteht beim Holen des Zugs).", "No messages (VPA64CHAT.TXT is made when the turn is fetched)."))
		rt.add_text(L.t("Antworten: in VPA64 mit Alt-D, dann Enter auf dem Spieler.", "To reply: in VPA64 press Alt-D, then Enter on the player."))
	opt.item_selected.connect(fill)
	fill.call(0)
	# everything shown is read now
	var mx := 0
	for m in msgs:
		if m[0] != "" and m[0].substr(0, 1).is_valid_int():
			mx = maxi(mx, int(m[0]))
	if mx > Suite.srv_msg.get(g["n"], 0):
		Suite.srv_msg[g["n"]] = mx
	Suite.mark_seen(g)
	d.confirmed.connect(d.queue_free)
	d.popup_centered()
	_fill_list()
	_show_game()


func _catchup_dialog(g: Dictionary) -> void:
	if g["host"] != "NU":
		log_add(L.t("Fehlende Züge nachholen geht nur bei planets.nu.", "Catching up on missing turns works only on planets.nu."), C_GOLD)
		return
	var t := Suite.local_turn(g)
	var cur: int = maxi(t, Suite.srv_turn.get(g["n"], 0))
	var d := ConfirmationDialog.new()
	d.title = L.t("Fehlende Züge nachholen", "Catch up on missing turns")
	d.theme = theme
	add_child(d)
	var v := VBoxContainer.new()
	d.add_child(v)
	var info := _label(L.t("Jeder Zug wird geholt und in VPA64 eingelesen, der älteste zuerst; zum Schluss der aktuelle.",
		"Each turn is fetched and read into VPA64, the oldest first; at the end the current one."))
	info.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	info.custom_minimum_size.x = 560
	v.add_child(info)
	if g["status"] in ["geaendert", "geaendert-fertig"]:
		var w := _label(L.t("ACHTUNG: Was in VPA64 seit dem letzten Hochladen geändert wurde, geht dabei verloren – erst hochladen.",
			"CAUTION: What was changed in VPA64 since the last upload is lost – upload first."), 0, C_RED)
		w.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		w.custom_minimum_size.x = 560
		v.add_child(w)
	var h := HBoxContainer.new()
	v.add_child(h)
	h.add_child(_label(L.t("Erster fehlender Zug:", "First missing turn:")))
	var sa := SpinBox.new()
	sa.min_value = 1
	sa.max_value = maxi(cur, 1)
	sa.value = maxi(t - 1, 1)
	h.add_child(sa)
	h.add_child(_label(L.t("  bis Zug:", "  up to turn:")))
	var sb := SpinBox.new()
	sb.min_value = 1
	sb.max_value = maxi(cur, 1)
	sb.value = maxi(cur, 1)
	h.add_child(sb)
	d.ok_button_text = L.t("Nachholen", "Catch up")
	d.confirmed.connect(func(): d.queue_free(); _do_catchup(g, int(sa.value), int(sb.value), cur))
	d.canceled.connect(d.queue_free)
	d.popup_centered()


func _ask_yes(title: String, text: String, ok_text: String = "", cancel_text: String = "") -> bool:
	var d := ConfirmationDialog.new()
	d.title = title
	d.theme = theme
	d.dialog_text = text
	if ok_text != "":					# 0.56
		d.ok_button_text = ok_text
	if cancel_text != "":
		d.cancel_button_text = cancel_text
	add_child(d)
	var res := [false, false]                     # [yes, answered]
	d.confirmed.connect(func(): res[0] = true; res[1] = true)
	d.canceled.connect(func(): res[1] = true)
	d.close_requested.connect(func(): res[1] = true)
	d.popup_centered()
	while not res[1]:
		await get_tree().process_frame
	d.hide()
	d.queue_free()
	return res[0]


func _do_catchup(g: Dictionary, a: int, b: int, cur: int) -> void:
	if b < a:
		log_add(L.t("Ungültiger Bereich.", "Invalid range."), C_RED)
		return
	_set_busy(true, L.t("Hole fehlende Züge …", "Catching up …"))
	var gd := Suite.game_path(g)
	var perl := Suite.exe_path(Suite.perl)
	var c2 := Suite.abs_path(Suite.c2nu)
	var vpa := Suite.abs_path(Suite.vpa64)
	var vdir := Suite.program_dir("vpa")
	log_add(Suite.backup(g, "-vor-nachholen"), C_DIM)
	var rc := 0
	var aborted := false
	for t in range(a, b + 1):
		log_add(L.t("--- Zug %d ---", "--- Turn %d ---") % t, C_GOLD)
		var args := [c2, "--dropmines=0", "unpack", g["hostid"]]
		if t != b:                               # as the console suite: the last one is the current turn
			args.append(str(t))
		rc = await run(gd, perl, args, L.t("Hole Zug %d …", "Fetching turn %d …") % t)
		if rc == 3:
			if not await _ask_yes(L.t("Anderer Zug", "Another turn"), L.t("planets.nu liefert Zug %d nicht, sondern einen anderen (meist den aktuellen).\nTrotzdem überschreiben und einlesen?", "planets.nu does not deliver turn %d but another one (usually the current one).\nOverwrite and read it in anyway?") % t):
				log_add(L.t("Abgebrochen, nichts überschrieben.", "Aborted, nothing overwritten."), C_GOLD)
				aborted = true
				break
			rc = await run(gd, perl, [c2, "--dropmines=0", "--anyturn", "unpack", g["hostid"], str(t)], L.t("Hole Zug %d …", "Fetching turn %d …") % t)
		log_add(Suite.backup(g, "-nachgeholt-" + str(t)), C_DIM)
		if rc != 0:
			log_add(L.t("Holen von Zug %d fehlgeschlagen (Code %d) – abgebrochen.", "Fetching turn %d failed (code %d) – aborted.") % [t, rc], C_RED)
			break
		Suite.sync_player(g)		# 1.0.43
		rc = await run(vdir, vpa, [str(g["player"]), rel_path(vdir, gd)] + _split_opts(Suite.vpa_options) + ["/B"], L.t("VPA64 liest Zug %d ein …", "VPA64 reads turn %d …") % t)
		if rc != 0:
			log_add(L.t("VPA64 hat Zug %d nicht eingelesen (Code %d) – abgebrochen.", "VPA64 did not read turn %d (code %d) – aborted.") % [t, rc], C_RED)
			break
	if not aborted:
		if rc != 0:
			log_add(L.t("Den aktuellen Zug jetzt mit „1 · Zug holen“ holen, damit das Spielverzeichnis wieder stimmt.", "Now fetch the current turn with “1 · Fetch turn” so that the game folder is right again."), C_GOLD)
		else:
			Suite.set_status(g, "geholt")
			Suite.note_next_host(g)
			log_add(L.t("Fertig: Züge %d bis %d sind in VPA64.", "Done: turns %d to %d are in VPA64.") % [a, b], C_OK)
	_set_busy(false)
	_fill_list()
	_show_game()


## 0.48: VPA64CHAT.TXT is code page 437 (like everything VPA64 reads), not UTF-8
const CP437_HI := "ÇüéâäàåçêëèïîìÄÅÉæÆôöòûùÿÖÜ¢£¥₧ƒáíóúñÑªº¿⌐¬½¼¡«»░▒▓│┤╡╢╖╕╣║╗╝╜╛┐└┴┬├─┼╞╟╚╔╩╦╠═╬╧╨╤╥╙╘╒╓╫╪┘┌█▄▌▐▀αßΓπΣσµτΦΘΩδ∞φε∩≡±≥≤⌠⌡÷≈°∙·√ⁿ²■ "

func _cp437(b: PackedByteArray) -> String:
	var parts := PackedStringArray()
	for c in b:
		if c < 128:
			parts.append(char(c))
		else:
			parts.append(CP437_HI[c - 128])
	return "".join(parts)


## 0.49: new lines of VPA64CON.LOG into the report
func _con_tail(path: String, tail: Dictionary) -> void:
	if not FileAccess.file_exists(path):
		return
	var f := FileAccess.open(path, FileAccess.READ)
	if f == null:
		return
	var n := f.get_length()
	if n < int(tail["pos"]):
		tail["pos"] = 0
	if n > int(tail["pos"]):
		f.seek(int(tail["pos"]))
		var b := f.get_buffer(n - int(tail["pos"]))
		tail["pos"] = n
		var txt: String = str(tail["rest"]) + _cp437(b)
		var lines := txt.split("\n")
		tail["rest"] = lines[lines.size() - 1]
		for i in lines.size() - 1:
			var l := lines[i].strip_edges(false, true)
			if l.strip_edges() != "":
				log_add(l, C_DIM)
	f.close()


## 0.49: the player profiles are older than about a month - a hint (once per game and session)
var _prof_hint := {}

# 0.50: planets.nu says the game is over (VPA64NU.INI Status = 3, c2nu 0.4.39)
func _over_tag(g: Dictionary) -> String:
	var fn := Suite.game_path(g).path_join("VPA64NU.INI")
	if g.get("host", "") != "NU" or not FileAccess.file_exists(fn):
		return ""
	var st := 0
	var race := 0
	var winners := ""
	for line in FileAccess.get_file_as_string(fn).split("\n"):
		var l := line.strip_edges()
		if l.begins_with("Status ") or l.begins_with("Status="):
			st = int(l.get_slice("=", 1).strip_edges())
		elif l.begins_with("Race ") or l.begins_with("Race="):
			race = int(l.get_slice("=", 1).strip_edges())
		elif l.begins_with("Winners"):
			winners = "," + l.get_slice("=", 1).strip_edges().replace(" ", "") + ","
	if st != 3:
		return ""
	if race > 0 and winners.find("," + str(race) + ",") >= 0:
		return L.t("gewonnen!", "won!")
	return L.t("beendet", "finished")

const RACE_SHORT := ["", "FED", "LIZ", "BIRD", "KLIN", "PRIV", "BORG", "CRYS", "EMP", "ROBO", "REB", "COLO", "HORW"]

# 0.50: the race you play, at most 4 letters - NU: Race in VPA64NU.INI, else the player number
func _race_tag(g: Dictionary) -> String:
	var r := int(g.get("player", 0))
	var fn := Suite.game_path(g).path_join("VPA64NU.INI")
	if g.get("host", "") == "NU" and FileAccess.file_exists(fn):
		for line in FileAccess.get_file_as_string(fn).split("\n"):
			var l := line.strip_edges()
			if l.begins_with("Race ") or l.begins_with("Race="):
				r = int(l.get_slice("=", 1).strip_edges())
				break
	if r <= 0 or r >= RACE_SHORT.size():
		return ""
	return " (%s)" % RACE_SHORT[r]

func _profiles_hint(g: Dictionary) -> void:
	if g.is_empty() or g["host"] != "NU" or _prof_hint.has(g["n"]):
		return
	var fn := Suite.game_path(g).path_join("VPA64PLAYERS.INI")
	if not FileAccess.file_exists(fn):
		return
	var date := ""
	for line in FileAccess.get_file_as_string(fn).split("\n"):
		var l := line.strip_edges()
		if l.begins_with("Date"):
			date = l.get_slice("=", 1).strip_edges()
			break
	if date.length() < 10:
		return
	var then := Time.get_unix_time_from_datetime_string(date.substr(0, 10) + "T00:00:00")
	var days := int((Time.get_unix_time_from_system() - then) / 86400.0)
	_prof_hint[g["n"]] = true
	if days >= 30:
		log_add(L.t("Die Spielerprofile von %s sind %d Tage alt (Stand %s) – „Spielerprofile holen“ frischt sie auf.",
			"The player profiles of %s are %d days old (as of %s) – “Fetch player profiles” refreshes them.") % [g["title"], days, date.substr(0, 10)], C_GOLD)


# ---------------------------------------------------------------- GodPlanet
# from the console suite: statistics [S], checking the settings [C], the combat
# simulator [K]; and the credits with the licences

## a dialog with a report that can be selected and copied
func _text_dialog(title: String, text: String) -> AcceptDialog:
	var d := _dialog(title)
	var rt := RichTextLabel.new()
	rt.selection_enabled = true
	rt.context_menu_enabled = true
	rt.focus_mode = Control.FOCUS_CLICK
	rt.custom_minimum_size = Vector2(clampf(size.x - 80.0, 780.0, 1060.0), 390 if Suite.mobile() else 540)
	rt.size_flags_vertical = Control.SIZE_EXPAND_FILL
	rt.add_theme_font_override("normal_font", _mono())
	rt.add_text(text)
	d.add_child(rt)
	d.confirmed.connect(d.queue_free)
	d.popup_centered()
	return d


## the turn for an AI and its answer (AiCheck).  Without a direct line: the player gives the text to an AI of his choice
func _ai_dialog(g: Dictionary) -> void:
	_set_busy(true, L.t("VPA64 schreibt den Zug auf …", "VPA64 writes the turn …"))
	var res: Array = await AiCheck.turn_data(g, get_tree())
	_set_busy(false)
	if res[1] != "":
		log_add(L.t("KI-Prüfung: ", "AI check: ") + res[1], C_RED)
		return
	var head := AiCheck.data_head(res[0])
	var turn := int(head.get("turn", 0))
	var player := int(g["player"])
	var order := ""
	var file := Suite.base_dir + "KI/" + "%s_%d_%d.md" % [str(g["dir"]).replace("\\", "/").get_file(), player, turn]
	if FileAccess.file_exists(AiCheck.know_path()):
		order = AiCheck.order_text(FileAccess.get_file_as_string(AiCheck.know_path()), FileAccess.get_file_as_string(Suite.shared_file("TIPPS.md", "res://suite/guide/TIPPS.md")) + "\n" + AiCheck.race_tips(FileAccess.get_file_as_string(Suite.shared_file("RASSEN.md", "res://suite/guide/RASSEN.md"))) + AiCheck.host_tips(FileAccess.get_file_as_string(Suite.shared_file("HOSTORDER_DE.md", "res://suite/guide/HOSTORDER_DE.md"))), FileAccess.get_file_as_string(Suite.shared_file("CODES_DE.md", "res://suite/guide/CODES_DE.md")), res[0])
		DirAccess.make_dir_recursive_absolute(file.get_base_dir())
		var f := FileAccess.open(file, FileAccess.WRITE)
		if f != null:
			f.store_string(order)
			f.close()
	var d := _dialog(L.t("KI-Prüfung · %s · Zug %d", "AI check · %s · turn %d") % [g["title"], turn])
	d.ok_button_text = L.t("Schließen", "Close")
	d.confirmed.connect(d.queue_free)
	var v := VBoxContainer.new()
	v.add_theme_constant_override("separation", 12)
	v.custom_minimum_size.x = 760
	d.add_child(v)
	var note := _label("", 0, C_GOLD)
	note.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
	note.custom_minimum_size.x = 740
	var say := func(t: String, c: Color):
		note.text = t
		note.add_theme_color_override("font_color", c)
	var add_row := func(text: String, buttons: Array):
		var l := _label(text)
		l.autowrap_mode = TextServer.AUTOWRAP_WORD_SMART
		l.custom_minimum_size.x = 740
		v.add_child(l)
		var r := HBoxContainer.new()
		r.add_theme_constant_override("separation", 8)
		v.add_child(r)
		for b in buttons:
			r.add_child(b)
	var state := {"since": 0, "clip": "", "busy": false, "bad": PackedStringArray(), "text": "", "focus": false, "files": []}
	var show := _button(L.t("Analyse ansehen", "Show the analysis"), func():
		d.queue_free()
		_open_reader(AiCheck.answer_path(g, turn), ""), C_GREEN)
	show.visible = AiCheck.answer_path(g, turn) != ""
	var go_on := CheckBox.new()
	go_on.text = L.t("VPA64 starten, sobald die Antwort da und geprüft ist", "Start VPA64 as soon as the answer is there and checked")
	go_on.size_flags_horizontal = Control.SIZE_SHRINK_BEGIN
	go_on.button_pressed = Suite.ini.get_value("Global", "AiStart", "1") != "0"
	go_on.toggled.connect(func(on: bool): Suite.ini.put("Global", "AiStart", "1" if on else "0"))
	var go_site := CheckBox.new()				# off: the text is only copied
	go_site.text = L.t("KI gleich im Browser öffnen", "Open the AI in the browser at once")
	go_site.button_pressed = Suite.ini.get_value("Global", "AiOpen", "0") == "1"
	go_site.toggled.connect(func(on: bool): Suite.ini.put("Global", "AiOpen", "1" if on else "0"))
	var fix_row := HBoxContainer.new()			# only when VPA64 found something in the answer
	fix_row.add_theme_constant_override("separation", 8)
	fix_row.visible = false
	var finish := func():
		var out := FileAccess.open(Suite.game_path(g).path_join(AiCheck.answer_name(player, turn)), FileAccess.WRITE)
		if out == null:
			say.call(L.t("Die Antwort lässt sich nicht in den Spielordner schreiben.", "The answer cannot be written to the game folder."), C_RED)
			return
		out.store_string(state["text"])
		out.close()
		log_add(L.t("KI-Prüfung: Antwort für Zug %d gespeichert.", "AI check: answer for turn %d saved.") % turn, C_OK)
		var gone := AiCheck.drop_files(state["files"], AiCheck.answer_path(g, turn), state["text"])
		if gone > 0:
			log_add(L.t("KI-Prüfung: %d eingelesene Datei(en) in den Papierkorb gelegt.", "AI check: %d file(s) read, moved to the trash.") % gone, C_DIM)
		var start := go_on.button_pressed
		d.queue_free()
		if start:
			_play_game(g)
		else:
			_open_reader(AiCheck.answer_path(g, turn), "")
	var take := func(text: String):
		if state["busy"] or busy:
			return
		var t := AiCheck.clean(text)
		var err := AiCheck.answer_error(t, player, turn)
		if err != "":
			say.call(err, C_RED)
			return
		state["busy"] = true
		state["text"] = t
		say.call(L.t("Antwort ist da, VPA64 prüft sie …", "The answer is here, VPA64 checks it …"), C_GOLD)
		var chk: Array = await AiCheck.turn_data(g, get_tree(), t, turn)
		state["busy"] = false
		if not is_instance_valid(d) or d.is_queued_for_deletion():
			return
		if chk[1] != "":
			say.call(chk[1], C_RED)
			return
		state["bad"] = AiCheck.check_list(chk[0])
		if state["bad"].is_empty():
			finish.call()
			return
		fix_row.visible = true
		var l: PackedStringArray = state["bad"]
		say.call(L.t("Das kann VPA64 so nicht ausführen (%d):", "VPA64 can not carry this out (%d):") % l.size() + "\n" + "\n".join(l.slice(0, 8)) + ("\n…" if l.size() > 8 else ""), C_GOLD)
	fix_row.add_child(_button(L.t("Korrektur kopieren", "Copy a correction"), func():
		var t := AiCheck.fix_text(state["bad"], turn, player)
		DisplayServer.clipboard_set(t)
		state["clip"] = t
		state["since"] = int(Time.get_unix_time_from_system())
		fix_row.visible = false
		say.call(L.t("Kopiert. Im selben Chat einfügen, ich warte auf die neue Antwort …", "Copied. Paste it into the same chat, I wait for the new answer …"), C_OK), C_ACCENT))
	fix_row.add_child(_button(L.t("Trotzdem übernehmen", "Take it anyway"), func(): finish.call()))
	if order != "":
		var site := OptionButton.new()
		var last: String = Suite.ini.get_value("Global", "AiSite", "Claude")
		for x in AiCheck.SITES:
			site.add_item(x[0] if x[0] != "" else L.t("andere", "another"))
			if x[0] == last or (x[0] == "" and last == "-"):
				site.select(site.item_count - 1)
		add_row.call(L.t("Ein Klick kopiert deinen Zug für die KI, rund %s Token. Dort einfügen, abschicken und die Antwort kopieren oder herunterladen. Sobald sie da ist, geht es hier von selbst weiter. Nachrichten und Namen von Mitspielern sind nicht dabei.", "One click copies your turn for the AI, about %s tokens. Paste it there, send it, and copy or download the answer. As soon as it is there, it goes on here by itself. Messages and names of players are not in it.") % str(roundi(AiCheck.tokens(order) / 1000.0) * 1000), [
			_button(L.t("Text kopieren", "Copy the text"), func():
				DisplayServer.clipboard_set(order)
				state["clip"] = order
				state["since"] = int(Time.get_unix_time_from_system())
				fix_row.visible = false
				var x: Array = AiCheck.SITES[site.selected]
				Suite.ini.put("Global", "AiSite", x[0] if x[0] != "" else "-")
				if go_site.button_pressed and x[1] != "" and not Suite.dry_run:
					OS.shell_open(x[1])
				say.call(L.t("Kopiert. Ich warte auf die Antwort, das Fenster bitte offen lassen …", "Copied. I wait for the answer, please leave this window open …"), C_OK), C_GREEN),
			go_site, site])
		add_row.call(L.t("Von Hand:", "By hand:"), [
			_button(L.t("Antwort einfügen", "Paste the answer"), func(): take.call(DisplayServer.clipboard_get())),
			_button(L.t("Antwort aus Datei …", "Answer from a file …"), func():
				var fd := FileDialog.new()
				fd.theme = theme
				fd.access = FileDialog.ACCESS_FILESYSTEM
				fd.file_mode = FileDialog.FILE_MODE_OPEN_FILE
				fd.title = L.t("Antwort der KI wählen", "Choose the answer of the AI")
				fd.ok_button_text = L.t("Öffnen", "Open")
				fd.cancel_button_text = L.t("Abbrechen", "Cancel")
				var from: String = Suite.ini.get_value("Global", "AiAnswerDir", "")
				if not DirAccess.dir_exists_absolute(from):
					from = _download_dir()
				if DirAccess.dir_exists_absolute(from):
					fd.current_dir = from
				var only := AiCheck.has_turn(from, turn)
				if only:						# first the files of this turn, all others by the list below
					fd.add_filter("*%d*.md" % turn, L.t("Zug %d", "Turn %d") % turn)
				fd.add_filter("*.md", L.t("alle Züge", "all turns"))
				fd.min_size = _fit(Vector2i(820, 560))
				d.add_child(fd)
				fd.canceled.connect(fd.queue_free)
				fd.file_selected.connect(func(p: String):
					fd.queue_free()
					Suite.ini.put("Global", "AiAnswerDir", p.get_base_dir())
					if AiCheck.answer_error(AiCheck.clean(GuideView._decode(FileAccess.get_file_as_bytes(p))), player, turn) == "" and not p in state["files"]:
						state["files"].append(p)
					take.call(GuideView._decode(FileAccess.get_file_as_bytes(p))))
				fd.popup_centered()
				for o in fd.find_children("*", "OptionButton", true, false):
					for i in range(o.item_count - 1, -1, -1):
						if o.get_item_text(i).ends_with("(*.*)"):			# Godot adds "all files"
							o.remove_item(i)
						elif only and i == 1 and o.get_item_text(i).contains("*%d*.md" % turn):		# 0 = both
							o.select(i)
							o.item_selected.emit(i)),
			_button(L.t("Text als Datei", "Text as a file"), func(): OS.shell_show_in_file_manager(win(file))),
			_button(L.t("Zugdaten ansehen", "Look at the turn data"), func(): _text_dialog(L.t("Zugdaten", "Turn data"), res[0]))])
	v.add_child(go_on)
	v.add_child(show)
	v.add_child(note)
	v.add_child(fix_row)
	# waits for the answer, only while the window is open and after the click: a new file, or text with our block in the clipboard
	var tm := Timer.new()
	tm.wait_time = 1.0
	tm.autostart = true
	d.add_child(tm)
	tm.timeout.connect(func():
		if state["since"] == 0 or state["busy"] or busy or fix_row.visible:
			return
		var got := AiCheck.new_file([_download_dir(), Suite.ini.get_value("Global", "AiAnswerDir", "")], state["since"], player, turn)
		if got.size() == 2 and not got[0] in state["files"]:
			state["files"].append(got[0])
			take.call(got[1])
			return
		var focus := DisplayServer.window_is_focused()
		var look: bool = not Suite.mobile() or (focus and not state["focus"])		# a phone reports each look into the clipboard
		state["focus"] = focus
		if look and DisplayServer.clipboard_has():
			var c := AiCheck.plain(DisplayServer.clipboard_get())			# Windows gives the text back with other line ends
			if c != AiCheck.plain(state["clip"]):
				state["clip"] = c
				if AiCheck.maybe_answer(c):
					take.call(c))
	d.popup_centered()


## like the button "Play and upload", for a given game
func _play_game(g: Dictionary) -> void:
	if busy:
		return
	_set_busy(true, "…")
	if await do_play(g):
		await do_upload(g)
	_set_busy(false)
	_fill_list()
	_show_game()


const NU_RACES := ["", "Feds", "Lizards", "Bird Men", "Fury", "Privateers", "Cyborg", "Crystals", "Empire", "Robots", "Rebels", "Colonies", "Horwasp"]

func _nu_race(r: int) -> String:
	return NU_RACES[r] if r >= 1 and r <= 12 else L.t("Rasse ", "Race ") + str(r)


func _int_def(t: String, def: int = 0) -> int:
	t = t.strip_edges()
	return int(t) if t.is_valid_int() else def


## [S]: with which players of the running planets.nu games one has played
## before, and how it ended (Together, T1 .. in VPA64PLAYERS.INI)
func _statistics() -> void:
	if busy:
		return
	var fetch := await _ask_yes(L.t("Statistik", "Statistics"), L.t("Spielerprofile aller planets.nu-Spiele vorher neu holen?", "Fetch the player profiles of all planets.nu games first?"), L.t("Ja", "Yes"), L.t("Nein", "No"))
	if fetch:
		_set_busy(true, "…")
		for g in Suite.games:
			if g["host"] == "NU":
				await do_players(g, true)
		_set_busy(false)
	_text_dialog(L.t("Statistik", "Statistics"), statistics_text())


func statistics_text() -> String:
	var names := {}                       # lower case -> name as first seen
	var now_in := {}                      # lower case -> where he plays now
	var past := {}                        # lower case -> {game number: fields}, in the order found
	var no_info := {}
	var nodata := false
	for g in Suite.games:
		if g["host"] != "NU":
			continue
		var fn: String = Suite.game_path(g).path_join("VPA64PLAYERS.INI")
		if not FileAccess.file_exists(fn):
			nodata = true
			continue
		var doc := IniDoc.new()
		doc.load_file(fn)
		for k in range(1, 31):
			var sec := str(k)
			var name := doc.get_value(sec, "Name", "")
			if name == "" or k == g["player"] or doc.get_value(sec, "Error", "") != "":
				continue
			var low := name.to_lower()
			if not names.has(low):
				names[low] = name
				past[low] = {}
			var t: String = g["dir"] + L.t(" als ", " as ") + _nu_race(doc.get_int(sec, "Race", 0))
			now_in[low] = now_in[low] + ", " + t if now_in.has(low) else t
			if not doc.has_value(sec, "Together"):
				no_info[low] = true
				continue
			for j in range(1, doc.get_int(sec, "Together", 0) + 1):
				var f := doc.get_value(sec, "T%d" % j, "").split(",")
				if f.size() >= 9 and not past[low].has(f[0]):
					past[low][f[0]] = f
	var out := PackedStringArray()
	out.append(L.t("STATISTIK – mit wem aus den laufenden Spielen du schon gespielt hast", "STATISTICS – who in your running games you have played with before"))
	out.append("-".repeat(78))
	if names.is_empty():
		out.append(L.t("Keine Spielerprofile vorhanden – im Spiel „Spielerprofile holen“ oder hier neu holen.", "No player profiles there – fetch them in the game with “Fetch player profiles” or here."))
	var keys := names.keys()
	keys.sort()
	var never := PackedStringArray()
	for low in keys:
		var headline: String = names[low] + L.t("  (jetzt: ", "  (now: ") + now_in[low] + ")"
		if no_info.has(low):
			out.append("")
			out.append(headline)
			out.append(L.t("    keine Daten – Profile neu holen", "    no data – fetch the profiles again"))
			continue
		if past[low].is_empty():
			never.append("%s (%s)" % [names[low], now_in[low]])
			continue
		var better := 0
		var worse := 0
		out.append("")
		out.append(headline)
		for id in past[low]:
			var f: PackedStringArray = past[low][id]
			var my_k := _int_def(f[4])
			var his_k := _int_def(f[6])
			# the places decide when both have one; leaving is only a note
			var st := ""
			if f[2] == "running":
				st = L.t("läuft noch", "still running")
			elif my_k > 0 and his_k > 0:
				if my_k < his_k:
					st = L.t("du vorn", "you ahead")
					better += 1
				elif my_k > his_k:
					st = L.t("er vorn", "he ahead")
					worse += 1
				else:
					st = L.t("gleich (Team)", "equal (team)")
				if f[2] == "idropped":
					st += L.t(" (du ausgestiegen)", " (you dropped)")
				elif f[2] == "hedropped":
					st += L.t(" (er ausgestiegen)", " (he dropped)")
			elif f[2] == "idropped":
				st = L.t("du ausgestiegen", "you dropped")
			elif f[2] == "hedropped":
				st = L.t("er ausgestiegen", "he dropped")
			else:
				st = L.t("beendet", "finished")
			var line := "    " + f[1] + " " + ",".join(f.slice(8)).substr(0, 26) + " (" + str(_int_def(f[7])) + L.t("): du ", "): you ") + _nu_race(_int_def(f[3]))
			if my_k > 0:
				line += " %d." % my_k
			line += L.t(", er ", ", he ") + _nu_race(_int_def(f[5]))
			if his_k > 0:
				line += " %d." % his_k
			out.append(line + " - " + st)
		out.append(L.t("    zusammen %d Spiel(e): du vorn %d, er vorn %d", "    together %d game(s): you ahead %d, he ahead %d") % [past[low].size(), better, worse])
	if never.size() > 0:
		out.append("")
		out.append(L.t("Noch nie zusammen gespielt:", "Never played together:"))
		for n in never:
			out.append("    " + n)
	if nodata:
		out.append("")
		out.append(L.t("Für manche Spiele fehlen die Profile – am Anfang mit „Ja“ neu holen.", "Profiles are missing for some games – answer “Yes” at the start to fetch them."))
	return "\n".join(out)


## [C]: are the programs and folders of the INI there?
func _check_setup() -> void:
	_text_dialog(L.t("Einstellungen prüfen", "Check the settings"), check_setup_text())


func check_setup_text() -> String:
	var out := PackedStringArray([L.t("Prüfung der Einstellungen in ", "Checking the settings in ") + Suite.INI_NAME + ":"])
	var chk := func(what: String, kind: String, p: String, needed: bool) -> void:
		var path := Suite.exe_path(p)
		if kind == "vpa" and Suite.builtin(kind) and GPBuiltin.old_core() != "":
			out.append(L.t("  FEHLER  ", "  ERROR   ") + what + ": " + GPBuiltin.old_core_text().replace("\n\n", " "))
		elif Suite.builtin(kind):
			out.append("  ok      " + what + L.t(": eingebaut", ": built in"))
		elif FileAccess.file_exists(path):
			out.append("  ok      %s: %s" % [what, win(path)])
		elif needed:
			out.append(L.t("  FEHLT   ", "  MISSING ") + what + ": " + win(path))
		else:
			out.append(L.t("  fehlt   ", "  missing ") + what + ": " + win(path) + L.t("  (nur für manche Spiele nötig)", "  (needed for some games only)"))
	chk.call("VPA64", "vpa", Suite.vpa64, true)
	var need_perl := not (Suite.builtin("c2nu") and Suite.builtin("c2connect"))
	if need_perl:
		chk.call("Perl", "", Suite.perl, false)
	chk.call("c2nu.pl (planets.nu)", "c2nu", Suite.c2nu, false)
	chk.call("c2connect.pl (PlanetsCentral)", "c2connect", Suite.c2connect, false)
	var gdir := Suite.abs_path(Suite.games_dir)
	out.append((L.t("  ok      Spieleordner: ", "  ok      games folder: ") if DirAccess.dir_exists_absolute(gdir) else L.t("  FEHLT   Spieleordner: ", "  MISSING games folder: ")) + win(gdir))
	var vdir := Suite.program_dir("vpa")
	var pics := ""
	for p in ["PICTURES.GP", "RESOURCE.PLN"]:		# V1.0.2: PICTURES.GP; the old picture file still works without it
		for d in [vdir, Suite.base_dir.trim_suffix("/")]:
			if pics == "" and d != "" and FileAccess.file_exists(d.path_join(p)):
				pics = d.path_join(p)
	if pics != "":
		out.append(L.t("  ok      Bilder: ", "  ok      pictures: ") + win(pics))
	else:
		out.append(L.t("  FEHLT   PICTURES.GP: ", "  MISSING PICTURES.GP: ") + win(vdir.path_join("PICTURES.GP")) + L.t("  (ohne sie startet VPA64 nicht)", "  (VPA64 does not start without it)"))
	if need_perl and not FileAccess.file_exists(Suite.exe_path(Suite.perl)):
		out.append(L.t("  Hinweis: Perl braucht man für planets.nu und PlanetsCentral. Ein portables Perl\n  nach perl\\ entpacken (siehe perl\\LIESMICH.txt), den Pfad bei \"Perl=\" eintragen\n  oder Perl in den Suchpfad (PATH) aufnehmen.",
			"  Note: Perl is needed for planets.nu and PlanetsCentral. Unpack a portable Perl\n  into perl\\ (see perl\\LIESMICH.txt), enter its path at \"Perl=\"\n  or add Perl to the search path (PATH)."))
	out.append(L.t("  Gemeinsame Dateien (PLANET.NM, RACE.NM, *SPEC.DAT, TRUEHULL.DAT ...) sucht VPA64 im\n  Spielordner, dann in vpa64\\ und dann hier in ", "  VPA64 looks for shared files (PLANET.NM, RACE.NM, *SPEC.DAT, TRUEHULL.DAT ...) in the\n  game folder, then in vpa64\\ and then here in ") + win(Suite.base_dir))
	return "\n".join(out)


## [K]: Kecupo's Planets VCR Sim next to the suite.  It reads the planets.nu
## turn given behind "--" (c2nu keeps exactly that as c2rst.txt); without it
## the simulator starts with its own standard data.  It runs on its own.
func vcr_sim_args(g: Dictionary) -> PackedStringArray:
	var rst: String = Suite.game_path(g).path_join("c2rst.txt")
	if g["host"] == "NU" and FileAccess.file_exists(rst):
		return PackedStringArray(["--", "--turn-file=" + win(rst)])
	return PackedStringArray()


func _start_vcr_sim(g: Dictionary) -> void:
	var exe: String = Suite.vcr_sim()
	if exe == "":
		return
	var a := vcr_sim_args(g)
	log_add("> [%s] %s %s" % [win(Suite.game_path(g)), win(exe), " ".join(a)], C_DIM)
	if a.is_empty():
		log_add(L.t("(noch kein Zug geholt – der Simulator startet ohne die Kämpfe dieses Spiels)", "(no turn fetched yet – the simulator starts without the battles of this game)") if g["host"] == "NU"
			else L.t("(nur bei planets.nu bekommt der Simulator die Kämpfe des Zugs)", "(the simulator gets the battles of the turn only for planets.nu)"), C_DIM)
	if Suite.dry_run:
		return
	if OS.create_process(win(exe), a) > 0:
		log_add(L.t("Kampfsimulator gestartet.", "Combat simulator started."), C_OK)
	else:
		log_add(L.t("FEHLER: %s lässt sich nicht starten.", "ERROR: %s cannot be started.") % win(exe), C_RED)


## the licence texts: folder licenses next to the suite, else in the package
func license_files() -> Dictionary:
	var out := {}
	for dir in ["res://licenses", Suite.base_dir + "licenses"]:
		if DirAccess.dir_exists_absolute(dir):
			for f in DirAccess.get_files_at(dir):
				if f.get_extension().to_lower() in ["txt", "md", ""]:
					out[f] = dir.path_join(f)
	return out


func _about_dialog() -> void:
	var d := _dialog(L.t("Über GodPlanets", "About GodPlanets"))
	var v := VBoxContainer.new()
	v.add_theme_constant_override("separation", 8)
	d.add_child(v)
	v.add_child(_label("GodPlanets V" + app_shown, int(Suite.gui_font * 1.3)))
	var credits := _label("Rewrite (C) 2026 by Steffen Frey (Quapla)\nVPA (c) Alex V. Ivlev, VPA Team\n"
		+ L.t("Hervorgegangen aus VPA64 4.1.85 und c2nu 0.4.45", "Grown out of VPA64 4.1.85 and c2nu 0.4.45"), 0, C_DIM)
	v.add_child(credits)
	var files := license_files()
	var names := files.keys()
	names.sort()
	var opt := OptionButton.new()
	for n in names:
		opt.add_item(n)
	v.add_child(opt)
	var rt := RichTextLabel.new()
	rt.selection_enabled = true
	rt.context_menu_enabled = true
	rt.focus_mode = Control.FOCUS_CLICK
	rt.custom_minimum_size = Vector2(_fit(Vector2i(860, 440)))
	rt.size_flags_vertical = Control.SIZE_EXPAND_FILL
	rt.add_theme_font_override("normal_font", _mono())
	v.add_child(rt)
	var show := func(i: int) -> void:
		rt.clear()
		rt.add_text(IniDoc.decode_bytes(FileAccess.get_file_as_bytes(files[names[i]]))["text"].replace("\r\n", "\n"))
		rt.scroll_to_line(0)
	opt.item_selected.connect(show)
	if names.is_empty():
		opt.visible = false
		rt.add_text(L.t("Der Ordner „licenses“ fehlt.", "The folder “licenses” is missing."))
	else:
		var first := maxi(names.find("MPL-2.0.txt"), 0)
		opt.select(first)
		show.call(first)
	d.confirmed.connect(d.queue_free)
	d.popup_centered()
