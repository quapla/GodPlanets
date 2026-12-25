# c2nu_serve.gd - command serve: local server for result files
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
extends "res://c2nu/c2nu_players.gd"

######################################################################
#
#  Serving
#
######################################################################

# Runs until stop() is called (the original: until it is killed)
func do_serve() -> void:
	# Parse args
	var port := 8080
	var files := []
	for a: String in argv:
		var r := m(a, "^--?port=(\\d+)$")
		if r:
			port = r.get_string(1).to_int()
		elif m(a, "^--?help$"):
			out("Usage:\n")
			out("  %s serve [--port=PORT] RST...\n\n" % program_name)
			out("Serves the given result files on a simple web server.\n")
			exit_(0)
			return
		elif a.begins_with("-"):
			die_("serve: unknown option '%s'\n" % a)
			return
		else:
			files.append(a)

	# Check
	if files.is_empty():
		die_("serve: need some result files\n")
		return

	# Load
	var rsts := {}
	var account := {}
	for f: String in files:
		var data := read_file(f)
		if dead:
			return
		out("Parsing %s...\n" % f)

		# Remove manually added headers: comments, whitespace, variable declaration
		var again := true
		while again:
			again = false
			for pat: String in ["\\A\\s*//[^\\n]*\\n", "\\A\\s*\\n", "\\Avar\\s+\\S+\\s*=\\s*"]:
				var r := m(data, pat)
				if r:
					data = data.substr(r.get_end())
					again = true
					break

		# Some of my test RSTs have "success":"true" instead of "success":true which confuses c2ng
		data = data.replace("\"true\"", "true")

		var rst: Variant = json_parse(data)
		# Perl creates the missing parts by looking at them, and /account/load shows them
		if is_hash(rst) and rst.get("rst") == null:
			rst["rst"] = {}
		if is_hash(G(rst, "rst")) and rst["rst"].get("game") == null:
			rst["rst"]["game"] = {}
		var game: Variant = G2(rst, "rst", "game")
		var id := S(G(game, "id"))
		var turn := S(G(game, "turn"))
		if dead:
			return
		if T(id) and T(turn):
			if not rsts.has(id):
				rsts[id] = {}
			if rsts[id].has(turn):
				die_("%s: duplicate result file; cannot serve these files in one go\n" % f)
				return
			rsts[id][turn] = rst
			out("\tGame %s: %s, turn %s\n" % [id, S(G(game, "name")), turn])
		elif T(G(rst, "account")):
			account = rst
		else:
			die_("%s: not a result or account file\n" % f)
			return

	# Serve
	var srv := TCPServer.new()
	if srv.listen(port) != OK:
		errno = 98
		die_at("Died", 3056)
		return
	out("Serving...\n")
	while not _stop:
		if not srv.is_connection_available():
			OS.delay_msec(5)
			continue
		var client := Sock.new()
		client.c = self
		client.tcp = srv.take_connection()
		client.peer = client.tcp
		_serve_client(client, rsts, account)
		client.close()
	srv.stop()
	_stop = false
	exit_(0)


func _add_params(params: Dictionary, s: String) -> void:
	for x: String in split_("&", s):
		var r := m(x, "^(.*?)=(.*)")
		if r:
			params[r.get_string(1)] = r.get_string(2)


func _serve_client(client: Sock, rsts: Dictionary, account: Dictionary) -> void:
	# Read request
	var line: Variant = client.line()
	var r := m(S(line), "^(\\S+)\\s*(\\S+)")
	if r == null:
		# Unexpected connection close or syntax error
		return
	var method := r.get_string(1).to_upper()
	var url := r.get_string(2)

	# Parse url
	var params := {}
	r = m(url, "\\?(.*)")
	if r:
		url = url.substr(0, r.get_start())
		_add_params(params, r.get_string(1))
	out(method + " " + url + "\n")

	# Read headers
	var headers := {"connection": ""}
	while true:
		line = client.line()
		if line == null:
			break
		var s := rs(line, "[\\r\\n]+", "", false)
		if s == "":
			break
		r = m(s, "^(.*?):\\s*(.*)")
		if r:
			headers[r.get_string(1).to_lower()] = r.get_string(2)

	# POST content?
	if T(headers.get("content-length")):
		_add_params(params, from_bytes(client.read(I(headers["content-length"]))))

	# Handle request
	var response: Variant = srv_handle_request(rsts, account, url, params)
	if response == null:
		response = "HTTP/1.0 404 Not found\r\n" + "Content-Type: text/plain\r\n\r\n" + "Not found: " + url + "\r\n"
	client.tcp.put_data(to_bytes(response))
	# persistent connections are disabled as in the original (single-threaded)


func srv_handle_request(rsts: Dictionary, account: Dictionary, url: String, param: Dictionary) -> Variant:
	# Handle a single request. Returns the whole response message (or null).
	if url == "/":
		return srv_wrap_text("\"c2nu server\"")
	if url == "/account/login":
		return srv_wrap_text("{\"success\":true,\"apikey\":\"1234\"}")
	if url == "/account/load":
		return srv_wrap_text(json_format(account))
	if url == "/account/mygames":
		var list := []
		for id: String in sorted_keys(rsts):
			var k: Variant = get_newest(rsts[id])
			list.append({"game": G2(k, "rst", "game"), "player": G2(k, "rst", "player")})
		return srv_wrap_text(json_format({"games": list}))
	if url == "/game/loadturn" and rsts.has(S(param.get("gameid"))):
		var k: Dictionary = rsts[param["gameid"]]
		if param.has("turn"):
			return srv_wrap_text(json_format(k[param["turn"]])) if k.has(param["turn"]) else null
		return srv_wrap_text(json_format(get_newest(k)))
	return null


func srv_wrap_text(text: String) -> String:
	# Wrap text in HTTP response
	return "HTTP/1.0 200 OK\r\n" \
		+ "Content-Type: application/json\r\n" \
		+ "Connection: close\r\n" \
		+ "Content-Length: %d\r\n\r\n" % text.length() \
		+ text


######################################################################
#
#  Dumping
#
######################################################################

func do_dump() -> void:
	# Read state
	var tree: Variant = json_parse(read_file(opt_rst))
	if not dead:
		json_dump(null, tree, "")
