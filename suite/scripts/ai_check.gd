# GodPlanet (C) 2026 by Steffen Frey.
# This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
# If a copy of the MPL was not distributed with this file, You can obtain one at
# https://mozilla.org/MPL/2.0/.
class_name AiCheck
extends RefCounted
## Analysis of a turn by an AI.  VPA64 (/AI) writes the turn as text; with the instructions (KI-WISSEN.md;
## one in the main folder replaces ours) and the tips it becomes one text that is given to an AI.  Its answer is
## KI_player_turn.md in the folder of the game; VPA64 reads the block [VPA64KI] in it.
## The text for the AI lies in the folder KI, never in that of a game: games are exported and handed on.

const KNOW := "KI-WISSEN.md"
const SKIP := ["c2", "ki_", "vpa64start", "vpa64con"]


static func know_path() -> String:
	return Suite.shared_file(KNOW, "res://suite/guide/" + KNOW)			# one of the player in the main folder goes first


static func answer_name(player: int, turn: int) -> String:
	return "KI_%d_%d.md" % [player, turn]


## the answers for this turn, the newest first
static func answer_path(g: Dictionary, turn: int) -> String:
	var p := Suite.game_path(g).path_join(answer_name(int(g["player"]), turn))
	return p if FileAccess.file_exists(p) else ""


## where the text goes; the site opens in the browser, nothing is sent by GodPlanets
const SITES := [["Claude", "https://claude.ai/new"], ["ChatGPT", "https://chatgpt.com/"], ["Gemini", "https://gemini.google.com/app"], ["Mistral", "https://chat.mistral.ai/chat"], ["", ""]]


## VPA64 writes the turn: on a copy, so nothing in the game can change.  With an answer it tries this, too.  Returns [text, error]
static func turn_data(g: Dictionary, tree: SceneTree, answer: String = "", turn: int = 0) -> Array:
	var core := GPBuiltin.new_core()
	if core == null or GPBuiltin.old_core() != "":
		return ["", GPBuiltin.old_core_text() if core != null else L.t("Der Rechenkern von VPA fehlt.", "The core of VPA is missing.")]
	var vdir := Suite.program_dir("vpa")
	var tmp := vdir.path_join("KI.TMP")
	_clear(tmp)
	if DirAccess.make_dir_recursive_absolute(tmp) != OK:
		return ["", L.t("Der Ordner %s lässt sich nicht anlegen.", "The folder %s cannot be created.") % tmp]
	var src := Suite.game_path(g)
	for f in DirAccess.get_files_at(src):
		var low := f.to_lower()
		if not SKIP.any(func(s): return low.begins_with(s)) and not low.get_extension() in ["md", "zip", "log"]:
			DirAccess.copy_absolute(src.path_join(f), tmp.path_join(f))
	if answer != "":
		var f := FileAccess.open(tmp.path_join(answer_name(int(g["player"]), turn)), FileAccess.WRITE)
		if f != null:
			f.store_string(answer)
			f.close()
	core.set_width(854)
	core.set_scale(1)
	if not core.start("vpa", PackedStringArray([str(g["player"]), "KI.TMP", "/AI"]), vdir, vdir):
		_clear(tmp)
		return ["", L.t("VPA64 lässt sich nicht starten (läuft es noch?).", "VPA64 cannot be started (is it still running?).")]
	var t0 := Time.get_ticks_msec()
	var out := PackedByteArray()
	while core.is_running():
		out.append_array(core.take_output())
		if Time.get_ticks_msec() - t0 > 60000:
			core.stop()
			break
		await tree.process_frame
	out.append_array(core.take_output())
	var text := FileAccess.get_file_as_string(tmp.path_join("VPA64AI.TXT")) if FileAccess.file_exists(tmp.path_join("VPA64AI.TXT")) else ""
	_clear(tmp)
	if not text.contains("\n## END"):
		var last := out.get_string_from_ascii().strip_edges().split("\n")
		return ["", L.t("VPA64 hat den Zug nicht gelesen: ", "VPA64 did not read the turn: ") + last[last.size() - 1].strip_edges()]
	return [text, ""]


## what VPA64 can not carry out of an answer, one line each
static func check_list(data: String) -> PackedStringArray:
	var out := PackedStringArray()
	var at := data.find("\n## CHECK OF THE ANSWER\n")
	if at >= 0:
		for l in data.substr(at + 1).split("\n").slice(1):
			if l.begins_with("## "):
				break
			if l.strip_edges() != "":
				out.append(l)
	return out


## asks the AI for a better answer
static func fix_text(bad: PackedStringArray, turn: int, player: int) -> String:
	return "VPA64 hat deine Antwort zu Zug %d (Spieler %d) geprüft. Das lässt sich so nicht ausführen:\n\n- %s\n\n„changed since“ heißt: Der Wert hinter `alt=` stimmt nicht mit den Zugdaten überein. Berichtige diese Punkte, im Bericht und im Block [VPA64KI], oder lass sie weg. Gib danach die ganze Antwort noch einmal vollständig aus, in derselben Form wie vorher.\n" % [turn, player, "\n- ".join(bad)]


static func _clear(dir: String) -> void:
	if not dir.ends_with("KI.TMP") or not DirAccess.dir_exists_absolute(dir):
		return
	for f in DirAccess.get_files_at(dir):
		DirAccess.remove_absolute(dir.path_join(f))
	DirAccess.remove_absolute(dir)


## turn and player as they stand in the data: {"turn": n, "player": n}
static func data_head(text: String) -> Dictionary:
	var m := RegEx.create_from_string("turn (\\d+), we are player (\\d+)").search(text)
	return {"turn": int(m.get_string(1)), "player": int(m.get_string(2))} if m != null else {}


## the races whose tips matter: ours, and those we see ships or planets of or whom we are at war with.  Numbers 1 .. 12
static func races(data: String) -> Array:
	var kind := {}				# player -> race
	var out := []
	var part := ""
	for l in data.split("\n"):
		if l.begins_with("## "):
			part = l
			continue
		var c := l.split("|")
		if part == "## GAME" and c.size() >= 8 and c[0].get_slice(" ", 0).is_valid_int():
			var p := int(c[0])
			kind[p] = int(c[1])
			if c[7] == "we":
				out.push_front(kind[p])
		elif part in ["## FOREIGN SHIPS", "## OTHER PLANETS NEAR US"]:
			for x in c:
				var n := x.get_slice(" ", 0)
				if n.is_valid_int() and x.contains(" ") and kind.has(int(n)) and not kind[int(n)] in out:
					out.append(kind[int(n)])
	return out


static func host_of(data: String) -> String:
	var m := RegEx.create_from_string("we are player .*, host (THost|PHost|planets\\.nu)( \\(Campaign\\))?").search(data)
	return "" if m == null else m.get_string(1) + m.get_string(2)


## the tips and codes that fit the host and the races, shorter for the AI.  host "" = all
static func fitting(md: String, host: String, race: Array) -> String:
	const TIPS := ["Federation", "Lizards", "Birds", "Fury", "Privateers", "Cyborg", "Crystals", "Empire", "Robots", "Rebels", "Colonies", "Horwasp"]
	if host == "":
		return md
	var nu := host.begins_with("planets.nu")
	var out := PackedStringArray()
	var skip := false				# a whole chapter
	var list := false				# what belongs to a line that went
	for l in md.replace("\r", "").split("\n"):
		if l.begins_with("## "):
			var t := l.substr(3)
			skip = (t in TIPS and not TIPS.find(t) + 1 in race) or (t.begins_with("Nur ") and not host.begins_with(t.substr(4)))
		if l.begins_with("#"):
			list = false
		if skip:
			continue
		if l.begins_with("| **") and l.get_slice("**", 1) in TIPS and not TIPS.find(l.get_slice("**", 1)) + 1 in race:		# 1.0.49: a line about another enemy
			continue
		var item := l.begins_with("- ") or l.begins_with("|") or l.begins_with("  ")
		if list and (item or l.strip_edges() == "" or (l.length() > 1 and l[0].is_valid_int())):
			continue
		list = false
		if (not nu and l.contains("(nur planets.nu)")) or (not host.ends_with("(Campaign)") and l.contains("(nur Campaign)")):
			list = l.strip_edges().ends_with(":")
			continue
		out.append(l)
	return "\n".join(out)


## 1.0.49: what follows from the host order, without the lists
static func host_tips(md: String) -> String:
	var a := md.find("## Die Folgen in Kürze")
	var b := md.find("## planets.nu")
	return "" if a < 0 or b < a else "\n" + md.substr(a, b - a).replace("\r", "").replace("## Die Folgen in Kürze", "## Host Order: die Folgen in Kürze")


## 1.0.49: the page of the races without its menu, the matrix, the sources and their numbers
static func race_tips(md: String) -> String:
	md = md.replace("\r", "")
	var a := md.find("## Federation")
	var b := md.find("## Wer gegen wen")
	if a < 0 or b < a:
		return ""
	var out := PackedStringArray()
	for l in RegEx.create_from_string(" ?\\[(\\d+|E)\\]| ↔").sub(md.substr(a, b - a), "", true).split("\n"):
		if not l.begins_with("[Nach oben]"):
			out.append(l.replace("| Gegner | Do | Don’t | Quelle |", "| Gegner | Do | Don’t |").replace("|---|---|---|---|", "|---|---|---|").trim_suffix("|  |") + ("|" if l.ends_with("|  |") else ""))
	return "\n".join(out)


## the whole text for the AI
static func order_text(know: String, tips: String, codes: String, data: String) -> String:
	var host := host_of(data)
	var race := races(data)
	tips = fitting(tips, host, race)
	codes = fitting(codes, host, race)
	if L.t("de", "en") == "en":			# the instructions are German, the answer need not be
		know = know.replace("Schreibe auf Deutsch", "Schreibe auf Englisch").strip_edges() + "\n\n**Write the whole answer in English:** the report with its headings, and Marker, Notiz and Grund in the block. Keep the keys of the block as shown."
	return know.strip_edges() + "\n\n---\n\n# Tipps zum Nachschlagen\n\n" + _under(tips) + "\n\n---\n\n# Friendly Codes zum Nachschlagen\n\n" + _under(codes) + "\n\n---\n\n# Die Zugdaten\n\n" + data.trim_prefix("# VPA64 turn data, format 1\n").strip_edges() + "\n"


## without the menus at the top, and one level lower
static func _under(md: String) -> String:
	var out := PackedStringArray()
	for l in md.split("\n"):
		if l.begins_with("# ") or l.begins_with("**Themen:**") or l.begins_with("**Rassen:**") or l.begins_with("Zum Springen"):
			continue
		out.append("#" + l if l.begins_with("#") else l)
	return "\n".join(out).strip_edges()


## a rough number of tokens
static func tokens(text: String) -> int:
	return int(text.length() / 3.0)


## what is wrong with an answer: "" = nothing
static func answer_error(text: String, player: int, turn: int) -> String:
	if is_order(text):
		return L.t("Das ist noch der Text für die KI, nicht ihre Antwort. Bitte zuerst die Antwort kopieren.", "This is still the text for the AI, not its answer. Please copy the answer first.")
	var lines := text.replace("\r", "").split("\n")
	var at := -1
	for i in lines.size():
		if lines[i].strip_edges() == "[VPA64KI]":
			at = i
			break
	if at < 0:
		return L.t("Der Block [VPA64KI] am Ende fehlt. Vermutlich ist nicht die ganze Antwort kopiert, oder die KI ist mittendrin stehen geblieben.", "The block [VPA64KI] at the end is missing. Probably not the whole answer was copied, or the AI stopped in the middle.")
	var t := -1
	var p := -1
	var objects := 0
	for i in range(at + 1, lines.size()):
		var l := lines[i].strip_edges()
		if l.begins_with("```"):
			break
		var k := l.get_slice("=", 0).strip_edges().to_lower()
		var v := l.get_slice("=", 1).strip_edges()
		if k in ["zug", "turn"]:
			t = int(v)
		elif k in ["spieler", "player"]:
			p = int(v)
		elif k in ["objekt", "object"]:
			objects += 1
	if t != turn or p != player:
		return L.t("Die Antwort gehört zu Zug %d, Spieler %d. Gebraucht wird Zug %d, Spieler %d.", "The answer belongs to turn %d, player %d. Needed is turn %d, player %d.") % [t, p, turn, player]
	if objects == 0:
		return L.t("Der Block [VPA64KI] ist leer.", "The block [VPA64KI] is empty.")
	return ""


## a new answer for this turn in one of the folders since a moment (seconds, Unix): [path, text], else []
static func new_file(dirs: Array, since: int, player: int, turn: int) -> Array:
	var best := []
	var t := since - 1
	for dir in dirs:
		if not DirAccess.dir_exists_absolute(dir):
			continue
		for f in DirAccess.get_files_at(dir):
			var p: String = str(dir).path_join(f)
			if f.get_extension().to_lower() != "md":
				continue
			var m := int(FileAccess.get_modified_time(p))
			if m > t:
				var text := clean(GuideView._decode(FileAccess.get_file_as_bytes(p)))
				if answer_error(text, player, turn) == "":
					t = m
					best = [p, text]
	return best


static func plain(text: String) -> String:
	return text.replace("\r", "").strip_edges()


## text from the clipboard: does it look like an answer, and not like our own text for the AI (its example has "Zug=<Zugnummer>")?
static func maybe_answer(text: String) -> bool:
	return ("\n" + plain(text) + "\n").contains("\n[VPA64KI]\n") and not is_order(text)


static func is_order(text: String) -> bool:
	return text.contains("Zug=<Zugnummer>")


## the answers that were read go from the download folder, once the game has the answer.  Into the trash; deleted only where there
## is none.  Never the file in the game itself
static func drop_files(files: Array, kept: String, text: String) -> int:
	if kept == "" or FileAccess.get_file_as_string(kept) != text:
		return 0
	var n := 0
	for p in files:
		if not FileAccess.file_exists(p) or str(p).simplify_path().to_lower() == kept.simplify_path().to_lower():
			continue
		if OS.move_to_trash(ProjectSettings.globalize_path(p)) == OK or DirAccess.remove_absolute(p) == OK:
			n += 1
	return n


## some AIs put the whole answer into one code block
static func clean(text: String) -> String:
	var s := text.replace("\r", "").strip_edges()
	for head in ["```markdown\n", "```md\n", "````markdown\n", "````md\n", "````\n"]:
		if s.begins_with(head):
			var fence: String = head.substr(0, head.find("\n")).rstrip("abcdefghijklmnopqrstuvwxyz")
			s = s.substr(head.length())
			if s.ends_with("\n" + fence):
				s = s.left(-fence.length()).strip_edges()
	return s + "\n"


## is there an answer with the number of the turn in its name?
static func has_turn(dir: String, turn: int) -> bool:
	if not DirAccess.dir_exists_absolute(dir):
		return false
	for f in DirAccess.get_files_at(dir):
		if f.get_extension().to_lower() == "md" and f.contains(str(turn)):
			return true
	return false
