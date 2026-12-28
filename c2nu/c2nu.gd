# c2nu.gd - planets.nu interface: options, commands, account commands
#
# Port of c2nu.pl 0.4.46 to GDScript (Godot 4.5) for GodPlanet. Function names are
# those of the original in snake_case, in the original order within each section.
# Behaviour, texts and files are those of the original, including its faults
# (see PORTING.md).
#
# Original:
#  (c) 2011-2012,2016,2017 Stefan Reuther
#      2023 with additions by Quapla for VPA
#  Changes for VPA64 (C) 2026 by Steffen Frey (MIT licence, like this file).
# Port: GodPlanet project, 2026, same MIT licence (licenses/LICENSE-c2nu.txt).
#
# Use (blocking, meant for a Thread):
#   var c := GPC2Nu.new()
#   c.output.connect(func(line): ...)        # runs in the calling thread
#   var exit_code := c.run(["unpack", "12345"], "/path/of/the/game")
#   c.stop()                                 # from another thread: cancel
class_name GPC2Nu
extends "res://c2nu/c2nu_serve.gd"


func _init() -> void:
	program_name = "c2nu.pl"


## Runs one command like "perl c2nu.pl ARGS" in the directory dir. Returns the exit code.
func run(args: PackedStringArray, dir: String) -> int:
	_begin(dir)
	argv = []
	for a in args:
		argv.append(from_bytes(a.to_utf8_buffer()))
	g_upload_failed = false
	g_hull_pic = {}
	g_base11 = {}
	g_hull48 = {}
	opt_root_dir = "/usr/share/planets"
	opt_rst = "c2rst.txt"
	opt_trn = "c2trn.txt"
	opt_anyturn = false
	state_values = {}
	state_changed = {}
	read_limit = 30
	g_net_error = null
	_main()
	return _finish()


func _main() -> void:
	# Initialisation
	state_set("api", "api.planets.nu")
	state_load()

	# Parse arguments
	while not argv.is_empty():
		var r := m(argv[0], "^--?(api|backups?|drop[-_]?mines|root|rst|trn)=(.*)|^--?(anyturn)$")
		if r == null:
			break
		var v := r.get_string(2)
		var num := m(v, "^\\d+")
		match r.get_string(1).replace("-", "").replace("_", ""):
			"":
				opt_anyturn = true         # 0.4.33: take the turn the server sends
			"api":
				state_set("api", v)
			"backup", "backups":
				if num == null:
					break
				state_set("backups", num.get_string())
			"dropmines":
				if num == null:
					break
				state_set("dropmines", num.get_string())
			"root":
				opt_root_dir = v
			"rst":
				opt_rst = v
			"trn":
				opt_trn = v
		argv.pop_front()

	# Command switch
	if argv.is_empty():
		die_("Missing command name. '%s --help' for help.\n" % program_name)
		return
	var cmd := rs(argv.pop_front(), "^--?", "", false)
	var half := ""
	var r2 := m(cmd, "^(rst|unpack|maketurn|dump|vcr)([12]?)$")
	if r2:
		cmd = r2.get_string(1)
		half = r2.get_string(2)
	match cmd:
		"help":
			do_help()
		"status":
			do_status()
		"login":
			do_login()
		"list":
			do_list()
		"info":
			do_info()
		"query":
			do_query()
		"rst", "unpack", "dump", "vcr":
			if half != "2":
				do_download_result()
			if half != "1" and not dead:
				match cmd:
					"rst": do_write_result()
					"unpack": do_unpack()
					"dump": do_dump()
					"vcr": do_write_vcr()
		"maketurn":
			if half != "2":
				do_make_turn()
			if half != "1":
				do_upload_turn()
			if g_upload_failed:          # 0.4.24: tell the caller (VPA64 Suite)
				exit_(1)
			if half != "1" and not dead:
				if file_size("VPA64CHAT.OUT"):     # 0.4.25: messages written in VPA64
					mkt_send_messages(json_parse(read_file(opt_rst)))
				if not dead:                       # 0.4.33: the outbox of VPA64 (F3, MESSn.DAT)
					mkt_send_outbox(json_parse(read_file(opt_rst)))
		"activity":
			do_activity()                       # 0.4.25
		"nuini":
			# 0.4.16: write VPA64NU.INI again from the saved result (c2rst.txt) without
			# unpacking - the game files and the orders in them stay untouched.
			var parsed_reply: Variant = json_parse(read_file(opt_rst))
			if not dead:
				state_check_reply(parsed_reply)
			if not dead:
				make_vpa64_nu_file(parsed_reply)
				make_vpa64_chat_file(parsed_reply)     # 0.4.25
		"players":
			do_players()                        # 0.4.32: VPA64PLAYERS.INI
		"together":
			if argv.size() < 2:
				die_("Usage: together PLAYER PLAYER\n")
			else:
				do_together(argv[0], argv[1])   # GodPlanets 1.0.35: VPA64TURNS.INI
		"runhost":
			do_run_host()
		"ready":
			do_turn_ready()                      # 0.4.27: only mark the turn done (VPA64 Suite)
		"serve":
			do_serve()
		_:
			die_("Invalid command '%s'. '%s --help' for help\n" % [cmd, program_name])
	if not dead:
		state_save()


######################################################################
#
#  Help
#
######################################################################
func do_help() -> void:
	out(program_name + " - planets.nu interface - version " + VERSION + ", (c) 2011-2012,2016 Stefan Reuther\n\n")
	out(program_name + """ [options] command [command args]

Options:
  --api=HOST        instead of 'api.planets.nu' (https; http://HOST or HOST:PORT = not encrypted)
  --backups=0/1     disable/enable backup of Nu RST
  --dropmines=0/1   disable/enable removal of minefields from chart DB
  --root=DIR        set root directory containing VGA Planets spec files

Commands:
  help              this help screen
  status            show status
  info              info about a game
  login USER PASS   log in
  list              list games
  rst [GAME]        download Nu RST and convert to VGAP RST
  unpack [GAME]     download Nu RST and create unpacked data
  maketurn          create turn file and upload
  dump [GAME]       download Nu RST and dump JSON
  vcr [GAME]        download Nu RST and create VGAP VCRx.DAT
  runhost           run host for solo game
  ready             mark the turn done (without running the host)
  nuini             write VPA64NU.INI again from the saved result
  together A B      turns that two players of this game had together (VPA64TURNS.INI)
  activity          count the players' messages (for the VPA64 Suite)
  players           fetch the public profiles of the players (VPA64PLAYERS.INI)
  serve RST...      serve results locally

Download commands can be split into the download part ('vcr1') and the
convert part ('vcr2').
Likewise, 'maketurn1' just generates the turn, 'maketurn2' uploads it.
""")


######################################################################
#
#  Log in
#
######################################################################
func do_login() -> void:
	if argv.size() != 2:
		die_("login: need two arguments, user name and password\n")
		return

	var user: String = argv[0]
	var pass_: String = argv[1]

	var reply := http_call("POST /account/login?version=2 HTTP/1.0\n",
		http_build_query(["username", user,
			"password", pass_]))
	if dead:
		return

	var parsed_reply: Variant = http_parse(reply)
	if dead:
		return
	if T(G(parsed_reply, "success")) and not m(S(parsed_reply["success"]), "(?i)false"):
		out("++ Login succeeded ++\n")
		state_set("user", user)
		state_set("apikey", G(parsed_reply, "apikey"))
		for k: String in sorted_keys(reply):
			if k.begins_with("COOKIE-"):
				state_set("cookie_" + k.substr(7), reply[k])
	else:
		out("++ Login failed ++\n")
		_print_answer(parsed_reply)
		# 0.4.43: exit code not 0; the state file with the old access stays
		http_fail("login failed: " + http_error_text(parsed_reply))


######################################################################
#
#  List
#
######################################################################
func do_list() -> void:
	var reply := http_call("POST /account/mygames?version=2 HTTP/1.0\n", http_build_query(["apikey", state_get("apikey")]))
	if dead:
		return
	var parsed_reply: Variant = http_result(reply)       # 0.4.43
	if dead:
		return
	var need_header := true
	if is_array(parsed_reply.get("games")):
		for x: Variant in L(parsed_reply["games"]):
			var game_name: Variant = O(G2(x, "game", "name"), "?")
			var game_nr: Variant = O(G2(x, "game", "id"), 0)
			var gt: Variant = G2(x, "game", "gametype")
			var type := "unknown"
			if gt != null:
				type = {1: "Training", 2: "Normal", 100: "Home Sector"}.get(I(gt), "(" + S(gt) + ")")
				# also in code: 3 (team/league??), 4 (melee?), 5 (blitz?), 6 (championship?), 7, 8 (single-player mobile)
			var race: Variant = O(G2(x, "player", "raceid"), "?")

			# Print
			if need_header:
				out("Game      Name                                      Race  Category\n")
				out("--------  ----------------------------------------  ----  --------------------\n")
			out(sprintf("%8d  %-40s  %4d  %s\n", [game_nr, game_name, race, type]))
			need_header = false
	else:
		out("++ Unable to obtain game list ++\n")
		http_fail("no game list in the answer of the server")       # 0.4.43


######################################################################
#
#  Info about a game
#
######################################################################
func do_info() -> void:
	var game: Variant = null
	var dumper := info_show_players
	for a: String in argv:
		if m(a, "^\\d+$"):
			game = a
		elif m(a, "^--?raw$"):
			dumper = info_show_raw
		elif m(a, "^--?brief$"):
			dumper = info_show_brief     # 0.4.18: for the VPA64 Suite
		elif m(a, "^--?help$"):
			out("Usage:\n")
			out("  %s info [GAME] [--raw|--brief]\n" % program_name)
			exit_(0)
			return
		else:
			die_("info: invalid parameter '%s'\n" % a)
			return
	if not T(game):
		game = state_get("gameid")
	if not T(game):
		die_("info: need one parameter, game id\n")
		return

	var brief := dumper == info_show_brief
	if not brief:
		out("Getting info...\n")
	var reply := http_call("POST /game/loadinfo HTTP/1.0\n",
		http_build_query(["gameid", game,
			"apikey", state_get("apikey")]),
		brief)
	if dead:
		return
	var parsed_reply: Variant = http_result(reply)       # 0.4.43
	if dead:
		return
	if not is_hash(parsed_reply.get("game")):
		http_fail("did not get a valid result (no game data in the answer of the server)")
	else:
		dumper.call(parsed_reply)


# 0.4.18: the few values the VPA64 Suite needs to see whether a new turn is
# there: one "info.NAME=VALUE" line each.
func info_show_brief(p: Variant) -> void:
	var g: Variant = G(p, "game")
	out("info.turn=" + S(N(G(g, "turn"))) + "\n")
	out("info.status=" + _one_line(G(g, "statusname")) + "\n")
	out("info.timetohost=" + _one_line(G(g, "timetohostshort")) + "\n")
	for x: Variant in L(O(G(p, "players"), [])):
		if is_hash(x) and T(x.get("id")):
			out("info.ready." + S(x["id"]) + "=" + ("1" if T(x.get("turnready")) else "0") + "\n")


func info_show_players(p: Variant) -> void:
	out("Nr User                           Race Reg  Score Military PBPs\n")
	out("-- ------------------------------ ---- ---  ----- -------- ----\n")
	for x: Variant in L(G(p, "players")):
		var sc: Variant = G(x, "score")
		out(sprintf("%2d %-30s %4d %-3s  %5d %8d %4d\n", [
			G(x, "id"), G(x, "username"), G(x, "raceid"), "YES" if T(G(x, "isregistered")) else "no",
			N(G(sc, "capitalships")) * 10 + N(G(sc, "freighters")) + N(G(sc, "planets")) * 10 + N(G(sc, "starbases")) * 120,
			G(sc, "militaryscore"), G(sc, "prioritypoints")]))


func info_show_raw(p: Variant) -> void:
	json_dump(null, p, "")


######################################################################
#
#  General Query
#
######################################################################

func do_query() -> void:
	if argv.is_empty():
		die_("query: need endpoint name\n")
		return
	var endpoint: String = argv.pop_front()
	if not endpoint.begins_with("/"):
		die_("query: endpoint must start with '/'\n")
		return
	if argv.size() % 2:
		die_("query: must have an even number of parameters (key, value)\n")
		return

	var reply := http_call("POST " + endpoint + " HTTP/1.0\n",
		http_build_query(["apikey", state_get("apikey")] + argv),
		true)
	if dead:
		return
	out(reply["BODY"])
	# 0.4.43: the answer is shown as it came; the exit code tells if it is good
	catching = true
	http_result(reply, true)
	catching = false
	if dead:
		dead = false
		if not S(reply["BODY"]).ends_with("\n"):
			out("\n")
		http_fail(rs(caught, "^ERROR: ", "", false))
