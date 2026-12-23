# c2connect.gd - PlanetsCentral interface
#
# Port of c2connect.pl 0.3.7-vpa64.3 to GDScript (Godot 4.5) for GodPlanet.
# Function names are those of the original in snake_case.
#
# Original:
#  (c) 2023 Stefan Reuther; changes for VPA64 (MIT licence)
# Port: GodPlanet project, 2026, same MIT licence (licenses/LICENSE-c2nu.txt).
#
# Use as GPC2Nu: run(args, dir) blocks and returns the exit code.
class_name GPC2Connect
extends "res://c2nu/perl_compat.gd"

const VERSION := "0.3.7-vpa64.3"

var argv := []


func _init() -> void:
	program_name = "c2connect.pl"


## Runs one command like "perl c2connect.pl ARGS" in the directory dir. Returns the exit code.
func run(args: PackedStringArray, dir: String) -> int:
	_begin(dir)
	argv = []
	for a in args:
		argv.append(from_bytes(a.to_utf8_buffer()))
	state_values = {}
	state_changed = {}
	_main()
	return _finish()


func _main() -> void:
	# Initialisation
	state_set("api", "https://planetscentral.com")
	state_load()

	# Parse arguments
	while not argv.is_empty():
		var r := m(argv[0], "^--?api=(.*)")
		if r == null:
			break
		state_set("api", r.get_string(1))
		argv.pop_front()

	# Command switch
	if argv.is_empty():
		die_("Missing command name. '%s --help' for help.\n" % program_name)
		return
	var cmd := rs(argv.pop_front(), "^--?", "", false)
	match cmd:
		"help":
			do_help()
		"status":
			do_status()
		"login":
			do_login()
		"list":
			do_list()
		"rst":
			do_download_result()
		"trn":
			do_upload_turn()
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
	out(program_name + " - planetscentral.com interface - version " + VERSION + ", (c) 2023 Stefan Reuther\n\n")
	out(program_name + """ [options] command [command args]

Options:
  --api=HOST        instead of 'planetscentral.com'
Commands:
  help              this help screen
  status            show status
  login USER PASS   log in
  list              list games
  rst [PATH USER]   download RST
  trn [USER]        upload TRN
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

	var reply := http_call("POST /api/user.cgi HTTP/1.0\n",
		http_build_query(["action", "whoami",
			"api_user", user,
			"api_password", pass_]))
	if dead:
		return

	var parsed_reply: Variant = json_parse(from_bytes(reply["BODY"]))
	if dead:
		return
	if T(G(parsed_reply, "result")) and T(G(parsed_reply, "loggedin")):
		out("++ Login succeeded ++\n")
		state_set("user", user)
		state_set("apikey", G(parsed_reply, "api_token"))
	else:
		out("++ Login failed ++\n")
		_print_answer(parsed_reply)
		# VPA64: a failed login ends with exit code 1 and leaves the state
		# file alone (an older access key stays usable), so that a caller
		# like the VPA64 Suite can tell success from failure.
		exit_(1)


func _print_answer(parsed_reply: Variant) -> void:
	out("Server answer:\n")
	if not is_hash(parsed_reply):
		G(parsed_reply, "")
		return
	for k: String in sorted_keys(parsed_reply):
		out(sprintf("%-20s %s\n", [k, parsed_reply[k]]))


######################################################################
#
#  List
#
######################################################################
func do_list() -> void:
	var reply := http_call("POST /api/file.cgi HTTP/1.0\n",
		http_build_query(["api_token", state_get("apikey"),
			"action", "lsgame",
			"dir", "u/" + state_get("user")]))
	if dead:
		return
	var parsed_reply: Variant = json_parse(from_bytes(reply["BODY"]))
	if dead:
		return
	var need_header := true
	var list: Variant = G(parsed_reply, "reply")
	if T(G(parsed_reply, "result")) and (is_array(list) or is_hash(list)):
		for x: Variant in L(list):
			var races: Array = sorted_num_keys(G(x, "races")) if T(G(x, "races")) else []

			# Print
			if need_header:
				out("Game      Path                                      Name                  Races            Category\n")
				out("--------  ----------------------------------------  --------------------  ---------------  --------------------\n")
			out(sprintf("%8s  %-40s  %-20s  %-15s  %s\n", [O(G(x, "game"), ""), O(G(x, "path"), "?"), O(G(x, "name"), "?"),
				join_(" ", races), "Hosted" if T(G(x, "game")) else "Uploaded"]))
			need_header = false
	else:
		out("++ Unable to obtain game list ++\n")


######################################################################
#
#  Result file
#
######################################################################
func do_download_result() -> void:
	var game_path: Variant = null
	var player: Variant = null
	for a: String in argv:
		if a.begins_with("-"):
			die_("rst: unknown option '%s'\n" % a)
			return
		elif game_path == null:
			game_path = a
		elif player == null:
			player = a
		else:
			die_("rst: need zero or two parameters, game path + player number\n")
			return
	if game_path == null:
		game_path = state_get("gamepath")
	if player == null:
		player = state_get("player")
	if not T(game_path) or not T(player):
		die_("rst1: need two parameters, game path + player number\n")
		return
	state_set("gamepath", game_path)
	state_set("player", player)

	# For now, there is no "get file" API, but the regular file download entrypoint can be "abused".
	# However, it does not expect the leading 'u/'.
	game_path = game_path.trim_prefix("u/")

	out("Getting result...\n")
	var rst_name: String = "player" + player + ".rst"
	var params := http_build_query(["api_token", state_get("apikey")])
	var reply := http_call("GET /file.cgi/" + game_path + "/" + rst_name + "?" + params + " HTTP/1.0\n", "")
	if dead:
		return

	var status: Variant = N(reply.get("STATUS"))
	if status == 200:
		var f := open_write(rst_name)
		if f == null:
			die_("%s: %s\n" % [rst_name, strerror()])
			return
		f.p(reply["BODY"])
		f.close()
		out("Result downloaded successfully.\n")
	else:
		out("++ Result download failed. ++\n")
		# VPA64: tell why and end with exit code 1, so that the suite does not report "fetched"
		if status == 302 or status == 403 or status == 404:
			out("The server does not have " + rst_name + " under '" + game_path + "' for this login.\n")
			out("Check the game path ('list' shows it, e.g. u/USER/GAME) and the login.\n")
		state_save()
		exit_(1)


######################################################################
#
#  Turn Upload
#
######################################################################
func do_upload_turn() -> void:
	var player: Variant = null
	for a: String in argv:
		if a.begins_with("-"):
			die_("trn: unknown option '%s'\n" % a)
			return
		elif player == null:
			player = a
		else:
			die_("trn: one parameter, player number\n")
			return
	if player == null:
		player = state_get("player")
	if not T(player):
		die_("trn: one parameter, player number\n")
		return

	# Load the turn file
	var file := read_file("player" + player + ".trn")

	# Upload
	out("Submitting turn file...\n")
	var reply := http_call("POST /api/host.cgi HTTP/1.0\n",
		http_build_query(["api_token", state_get("apikey"),
			"action", "trn",
			"data", file]))
	if dead:
		return

	var parsed_reply: Variant = json_parse(from_bytes(reply["BODY"]))
	if dead:
		return
	if T(G(parsed_reply, "result")):
		out(sprintf("Turn accepted for game %d, \"%s\".\n", [O(G(parsed_reply, "game"), 0), O(G(parsed_reply, "name"), "?")]))
		if T(G(parsed_reply, "output")):
			out("Turn checker output:\n---------------\n" + S(parsed_reply["output"]) + "\n---------------\n")
	else:
		out("++ Turn not accepted ++\n")
		_print_answer(parsed_reply)


######################################################################
#
#  State file
#
######################################################################

var state_values := {}
var state_changed := {}


func state_load() -> void:
	var h := open_read("c2connect.ini", true)
	if h == null:
		return
	var n := 0
	while true:
		var l: Variant = h.line()
		if l == null:
			break
		n += 1
		var s := rs(l, "[\\r\\n]*$", "", false)
		if m(s, "^ *#") or m(s, "^ *$"):
			continue
		var r := m(s, "^(.*?)=(.*)")
		if r:
			var key := r.get_string(1)
			state_values[key] = rf(r.get_string(2), "\\\\(.)", func(x: RegExMatch) -> String: return state_unquote(x.get_string(1)))
			state_changed[key] = false
		else:
			out("WARNING: state file line %d cannot be parsed\n" % n)


func state_save() -> void:
	# Needed?
	if not state_values.keys().any(func(k: String) -> bool: return state_changed.get(k, false)):
		return
	out("Updating state file...\n")

	# Copy existing file, updating it
	var o := open_write("c2connect.new", true)
	if o == null:
		die_("ERROR: cannot create new state file c2connect.new: %s\n" % strerror())
		return
	var h := open_read("c2connect.ini", true)
	if h:
		while true:
			var l: Variant = h.line()
			if l == null:
				break
			var s := rs(l, "[\\r\\n]*$", "", false)
			var r := m(s, "^(.*?)=(.*)")
			if not m(s, "^ *#") and not m(s, "^ *$") and r and state_changed.get(r.get_string(1), false):
				var key := r.get_string(1)
				o.p(key + "=" + state_quote(state_values[key]) + "\n")
				state_changed[key] = false
			else:
				o.p(s + "\n")

	# Print missing keys
	for k: String in sorted_keys(state_values):
		if state_changed.get(k, false):
			o.p(k + "=" + state_quote(state_values[k]) + "\n")
			state_changed[k] = false
	o.close()

	# Rename files
	unlink("c2connect.bak")
	rename_("c2connect.ini", "c2connect.bak")
	if not rename_("c2connect.new", "c2connect.ini"):
		out("WARNING: cannot rename new state file: %s\n" % strerror())


func state_set(key: String, val: Variant) -> void:
	var v := S(val)
	if not state_values.has(key) or state_values[key] != v:
		state_values[key] = v
		state_changed[key] = true


func state_get(key: String) -> String:
	return state_values.get(key, "")


func state_quote(x: String) -> String:
	return x.replace("\\", "\\\\").replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t").replace("\"", "\\\"").replace("'", "\\'")


func do_status() -> void:
	for k: String in sorted_keys(state_values):
		var v := state_quote(state_values[k])
		out(k + " =\n")
		if v.length() > 70:
			out("   " + v.substr(0, 67) + "...\n")
		else:
			out("   " + v + "\n")


######################################################################
#
#  HTTP
#
######################################################################

func http_call(head: String, body: String) -> Dictionary:
	# Prepare
	if dead:
		return {}
	var host := state_get("api")
	var port := 80
	var ssl := false

	# Check http/https
	if host.begins_with("https://"):
		host = host.substr(8)
		port = 443
		ssl = true
	host = host.trim_prefix("http://")

	# Check path
	var path := ""
	var r := m(host, "/(.*)$")
	if r:
		path = r.get_string(1)
		host = host.substr(0, r.get_start())
	r = m(host, ":(\\d+)")
	if r:
		port = r.get_string(1).to_int()
		host = host.substr(0, r.get_start()) + host.substr(r.get_end())
	var sl := head.find("/")
	head = head.substr(0, sl) + "/" + path + head.substr(sl + 1)      # only the first slash

	head += "Host: " + host + "\n"
	head += "Content-Length: " + str(body.length()) + "\n"
	head += "Connection: close\n"
	if body != "":
		head += "Content-Type: application/x-www-form-urlencoded; charset=UTF-8\n"
	head = head.replace("\n", "\r\n")
	head += "\r\n"

	# Socket cruft
	out("Calling server...\n")
	var ip := inet_aton(host)
	var s := connect_(ip, port) if ip != "" else null
	if s == null:
		die_("ERROR: unable to connect to '%s': %s\n" % [host, strerror()])
		return {}
	if ssl:
		var e := start_tls(s, host)
		if e != "":
			die_("ERROR: unable to connect SSL: %s\n" % e)
			return {}

	# Send request
	s.peer.put_data(to_bytes(head + body))

	# Read reply header and body, check status
	var reply := _http_read_reply(s, false)
	if _stop:
		die_("Cancelled.\n")
		return {}

	# Body might be compressed; decompress it [as of 2023, not relevant for PCc, but eventually planned for large replies]
	if S(reply.get("content-encoding")).to_lower() == "gzip":
		out("Decompressing result...\n")
		reply["BODY"] = _gunzip_reply(reply["BODY"])
	return reply
