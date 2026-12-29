# c2nu_state.gd - state file, HTTP, JSON, utilities (base of all c2nu modules)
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
extends "res://c2nu/perl_compat.gd"

const VERSION := "0.4.46"
const MAX_HULLSLOTS := 255           # 0.4.41: VPA64 4.1.75 builds up to 255 hulls of the own race
const USE_HULLS := 255               # VPA64 4.0: 232 hull types; 0.4.41: VPA64 4.1.75 has 255
const USE_PLANETS := 2047            # VPA64 4.0: reads as many planets as the file has (was 510)

var g_upload_failed := false         # 0.4.24: the orders were not accepted by the server
var g_hull_pic := {}                 # 0.4.21: planets.nu hull id => picture number in RESOURCE.PLN
var g_base11 := {}                   # 0.4.14: planet id => [launchers, torpedoes, old launchers, old torpedoes] of type 11
var g_hull48 := {}                   # 0.4.40: planet id => [[hulls 21.. now], [hulls 21.. at the beginning of the turn]]
var opt_root_dir := "/usr/share/planets"
var opt_rst := "c2rst.txt"
var opt_trn := "c2trn.txt"
var opt_anyturn := false
var argv := []

######################################################################
#
#  State file
#
######################################################################

var state_values := {}
var state_changed := {}


func state_load() -> void:
	var h := open_read("c2nu.ini", true)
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
	var o := open_write("c2nu.new", true)
	if o == null:
		die_("ERROR: cannot create new state file c2nu.new: %s\n" % strerror())
		return
	var h := open_read("c2nu.ini", true)
	if h:
		while true:
			var l: Variant = h.line()
			if l == null:
				break
			var s := rs(l, "[\\r\\n]*$", "", false)
			if m(s, "^ *#") or m(s, "^ *$"):
				o.p(s + "\n")
				continue
			var r := m(s, "^(.*?)=(.*)")
			if r and state_changed.get(r.get_string(1), false):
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
	unlink("c2nu.bak")
	rename_("c2nu.ini", "c2nu.bak")
	if not rename_("c2nu.new", "c2nu.ini"):
		out("WARNING: cannot rename new state file: %s\n" % strerror())


func state_set(key: Variant, val: Variant) -> void:
	var k := S(key)
	var v := S(val)
	if not state_values.has(k) or state_values[k] != v:
		state_values[k] = v
		state_changed[k] = true


func state_get(key: Variant) -> String:
	return state_values.get(S(key), "")


func state_quote(v: Variant) -> String:
	var x := S(v)
	return x.replace("\\", "\\\\").replace("\n", "\\n").replace("\r", "\\r").replace("\t", "\\t").replace("\"", "\\\"")


func state_cookies() -> String:
	var cookie := []
	for k: String in sorted_keys(state_values):
		var r := m(k, "^cookie_(.*)")
		if r:
			cookie.append(r.get_string(1) + "=" + state_values[k])
	return join_("; ", cookie)


# Check a received reply for consistency, and remember necessary
# items in state file.
func state_check_reply(parsed_reply: Variant) -> void:
	if not has(parsed_reply, "rst"):
		die_("ERROR: no result file received\n")
		return
	var rst: Variant = G(parsed_reply, "rst")
	if not T(G2(rst, "player", "raceid")):
		# 0.4.9: say why. A game that is still waiting for players has a map but no player data.
		var game: Variant = G(rst, "game")
		if is_hash(game) and game.get("statusname") != null and S(game["statusname"]) == "Joining":
			var pl: Array = rst["players"] if is_array(G(rst, "players")) else []
			var open := pl.filter(func(p: Variant) -> bool: return S(O(G(p, "username"), "")) == "open").size()
			die_("ERROR: game '" + S(game.get("name")) + "' has not started yet (status: Joining, "
				+ ("%d of %d slots still open" % [open, pl.size()] if open else "waiting for the host")
				+ ").\n       There is no turn for you to unpack before the first host run.\n")
			return
		die_("ERROR: result does not contain player name\n")
		return
	state_set("savekey", G(parsed_reply, "savekey"))
	state_set("player", G2(rst, "player", "raceid"))      # user-visible player number ("7 = crystal")
	state_set("playerid", G2(rst, "player", "id"))        # internal player Id used for everything
	state_set("turn", G2(rst, "settings", "turn"))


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

const CONNECT_LIMIT := 15           # 0.4.43: seconds for the connection (with the TLS handshake)
var read_limit := 30                # 0.4.43: seconds without any data from the server
var g_net_error: Variant = null


# 0.4.43: end with one line "ERROR: ..." and an exit code that is not 0
func http_fail(text: String) -> void:
	text = rs(text, "\\s*[\\r\\n]+\\s*", " ")
	text = rs(text, "\\s+$", "")
	errno = 0                               # else die takes the exit code from it
	die_("ERROR: %s\n" % text)


func http_error_text(r: Variant) -> String:
	var e: Variant = r.get("error") if is_hash(r) else null
	var given: bool = e != null and not is_hash(e) and not is_array(e) and S(e) != ""
	return "the server refused the request" + (": " + S(e) if given else " (no reason given)")


# 0.4.43: the JSON object of a reply
func http_parse(reply: Dictionary) -> Variant:
	if dead:
		return null
	var r: Variant = json_try(reply["BODY"])
	if not is_hash(r):
		if N(reply["STATUS"]) != 200:
			http_fail("the server answered with HTTP status %s" % S(reply["STATUS"]))
		else:
			http_fail("the answer of the server is not valid (no JSON data)")
		return null
	return r


func _refused(r: Variant) -> bool:
	return is_hash(r) and r.has("success") and (not T(r["success"]) or m(S(r["success"]), "(?i)^false$") != null)


# 0.4.43: the same for queries: HTTP errors and success=false are errors, too
func http_result(reply: Dictionary, any := false) -> Variant:
	if dead:
		return null
	var r: Variant = json_try(reply["BODY"])
	if N(reply["STATUS"]) != 200:
		http_fail("the server answered with HTTP status %s" % S(reply["STATUS"])
			+ (": " + S(r["error"]) if _refused(r) and T(r.get("error")) else ""))
	elif not (is_hash(r) or (any and is_array(r))):
		http_fail("the answer of the server is not valid (no JSON data)")
	elif _refused(r):
		http_fail(http_error_text(r))
	return null if dead else r


# 0.4.43: for what goes along with the orders (messages, diplomacy): an error is
# returned as success=0, so that the caller can go on and keep what was not sent.
# After a network error the others are not tried any more.
func http_try(head: String, body: String) -> Dictionary:
	if dead:
		return {}
	if g_net_error != null:
		return {"success": 0, "error": g_net_error}
	catching = true
	caught = ""
	var reply := http_call(head, body)
	var failed := dead
	var r: Variant = null if dead else http_parse(reply)
	catching = false
	if _stop:
		dead = false
		die_("Cancelled.\n")
		return {}
	if not dead:
		return r
	dead = false
	if failed:
		g_net_error = rs(rs(caught, "^ERROR: ", "", false), "[\\r\\n]+", " ")
		return {"success": 0, "error": g_net_error}
	return {"success": 0, "error": rs(caught, "^ERROR: |[\\r\\n]+", "")}


# 0.4.43: where to: [tls, host, port].  A host name alone means https, also
# when an older version has stored it (api=api.planets.nu).
func http_target() -> Array:
	var api := state_get("api")
	var r := m(api, "(?i)^(https?)://([^/:\\s]+)(?::(\\d+))?(?:/\\S*)?$")
	if r:
		var tls := r.get_string(1).to_lower() == "https"
		var p := r.get_string(3).to_int()
		return [tls, r.get_string(2), p if p else (443 if tls else 80)]
	r = m(api, "^([^/:\\s]+):(\\d+)/?$")
	if r:
		return [r.get_string(2).to_int() == 443, r.get_string(1), r.get_string(2).to_int()]
	r = m(api, "^([^/:\\s]+)/?$")
	if r:
		return [true, r.get_string(1), 443]
	http_fail("invalid server name '%s' (--api=HOST, --api=http://HOST:PORT)" % api)
	return []


# 0.4.43: open the connection.  https with check of certificate and host name;
# there is no way back to http by itself.
func http_connect(tls: bool, host: String, port: int) -> Sock:
	var end := Time.get_ticks_msec() + CONNECT_LIMIT * 1000
	var ip := inet_aton(host)
	if ip == "":
		http_fail("unable to resolve host '%s'" % host)
		return null
	errno = 0
	var s := connect_(ip, port, CONNECT_LIMIT)
	if _stop:
		return null
	if s == null:
		http_fail("unable to connect to '%s' port %d (limit %d s): %s" % [host, port, CONNECT_LIMIT, "timeout" if errno == 110 else strerror()])
		return null
	if tls:
		@warning_ignore("integer_division")
		var e := start_tls(s, host, maxi((end - Time.get_ticks_msec()) / 1000, 1))
		if e != "":
			http_fail("no secure connection (https) to '%s' (limit %d s): %s. Nothing was sent." % [host, CONNECT_LIMIT, e])
			return null
	s.limit = read_limit
	return s


func _http_send(s: Sock, host: String, data: PackedByteArray) -> bool:
	var pos := 0
	var end := Time.get_ticks_msec() + read_limit * 1000
	while pos < data.size() and not _stop:
		if not s._alive():
			http_fail("connection to '%s' lost while sending" % host)
			return false
		var r: Array = s.peer.put_partial_data(data.slice(pos, pos + 16384))
		if r[0] != OK and r[0] != ERR_BUSY:
			http_fail("connection to '%s' lost while sending" % host)
			return false
		if r[1] > 0:
			pos += r[1]
			end = Time.get_ticks_msec() + read_limit * 1000
			continue
		if Time.get_ticks_msec() > end:
			http_fail("the server '%s' did not take the request (limit %d s)" % [host, read_limit])
			return false
		OS.delay_msec(2)
	return not _stop


func http_call(head: String, body: String, silent := false) -> Dictionary:
	# Prepare
	if dead:
		return {}
	var target := http_target()
	if dead:
		return {}
	var host: String = target[1]
	var is_post := head.begins_with("POST")
	var keks := state_cookies()
	head += "Host: " + host + "\n"
	head += "Content-Length: " + str(body.length()) + "\n"
	head += "Connection: close\n"
	if keks != "":
		head += "Cookie: " + keks + "\n"
	if body != "":
		head += "Content-Type: application/x-www-form-urlencoded; charset=UTF-8\n"
	head = head.replace("\n", "\r\n") + "\r\n"      # 0.4.43: every line

	# Socket cruft
	if not silent:
		out("Calling server...\n")
	var s := http_connect(target[0], host, target[2])
	if s != null and _http_send(s, host, to_bytes(head + body)):
		var reply := _http_read(s, host, is_post)
		s.close()
		if not dead and not _stop:
			# Body might be compressed; decompress it
			if S(reply.get("content-encoding")).to_lower() == "gzip":
				if not silent:
					out("Decompressing result...\n")
				reply["BODY"] = _gunzip_reply(reply["BODY"])
			reply["BODY"] = from_bytes(reply["BODY"])
			return {} if dead else reply
	if _stop:
		die_("Cancelled.\n")
	return {}


# 0.4.43: read the reply; an incomplete one is an error
func _http_read(s: Sock, host: String, is_post: bool) -> Dictionary:
	var reply := {}
	var head_end := 0                       # length of the header with its empty line
	while not _stop:
		if not head_end:
			var e := _head_end(s.buf)
			if e:
				head_end = e
				for t: String in split_("\\r?\\n", from_bytes(s.buf.slice(0, e))):
					var r := m(t, "^HTTP/\\d+\\.\\d+ (\\d+)")
					if r:
						reply["STATUS"] = r.get_string(1)
						continue
					r = m(t, "(?i)^set-cookie:\\s*(.*?)=(.*?);")
					if r:
						reply["COOKIE-" + r.get_string(1)] = r.get_string(2)
						continue
					r = m(t, "^(.*?):\\s*(.*)")
					if r:
						reply[r.get_string(1).to_lower()] = r.get_string(2)
					elif t != "":
						err("Unable to parse reply line '%s'\n" % t)
		if head_end and reply.has("content-length") and s.buf.size() >= head_end + I(reply["content-length"]):
			break
		if not s.fill():
			if s.timed_out:
				http_fail("no answer from '%s' for %d s" % [host, read_limit]
					+ (" (the request was sent; the server may have carried it out)" if is_post else ""))
				return {}
			break
	if _stop:
		return {}
	if not head_end or not reply.has("STATUS"):
		http_fail("no valid HTTP answer from '%s'" % host)
		return {}
	var body := s.buf.slice(head_end)
	if reply.has("content-length"):
		if body.size() < I(reply["content-length"]):
			http_fail("connection to '%s' lost: %d of %s bytes received" % [host, body.size(), S(reply["content-length"])])
			return {}
		body = body.slice(0, I(reply["content-length"]))
	reply["BODY"] = body
	if N(reply["STATUS"]) != 200:
		err("WARNING: HTTP status is %s.\n" % S(reply["STATUS"]))
	return reply


# place behind the first empty line, 0 = not there yet
func _head_end(b: PackedByteArray) -> int:
	var q := b.find(10)
	while q >= 0:
		if q + 1 < b.size() and b[q + 1] == 10:
			return q + 2
		if q + 2 < b.size() and b[q + 1] == 13 and b[q + 2] == 10:
			return q + 3
		q = b.find(10, q + 1)
	return 0


# 0.4.43: like encodeURIComponent in JavaScript
func http_encode(v: Variant) -> String:
	return rf(S(v), "[^A-Za-z0-9\\-_.!~*'()]", func(r: RegExMatch) -> String: return "%%%02X" % ord_(r.get_string()))


######################################################################
#
#  JSON
#
######################################################################

# 0.4.36: VPA64 works in the DOS code page 437 (its keyboard gives it, its fonts
# show it); planets.nu in UTF-8.  Every string of the server is turned into
# code page 437 when the JSON is read; what goes back (orders, names, messages,
# profile names) is turned into UTF-8 again.
const NU_L2C := {0xA0: " ", 0xA1: "\u00ad", 0xA2: "\u009b", 0xA3: "\u009c", 0xA4: "?", 0xA5: "\u009d", 0xA6: "|", 0xA7: "?", 0xA8: "\"", 0xA9: "(c)", 0xAA: "\u00a6", 0xAB: "\u00ae", 0xAC: "\u00aa", 0xAD: "-", 0xAE: "(R)", 0xAF: "-", 0xB0: "\u00f8", 0xB1: "\u00f1", 0xB2: "\u00fd", 0xB3: "3", 0xB4: "'", 0xB5: "\u00e6", 0xB6: "?", 0xB7: "\u00fa", 0xB8: ",", 0xB9: "1", 0xBA: "\u00a7", 0xBB: "\u00af", 0xBC: "\u00ac", 0xBD: "\u00ab", 0xBE: "3/4", 0xBF: "\u00a8", 0xC0: "A", 0xC1: "A", 0xC2: "A", 0xC3: "A", 0xC4: "\u008e", 0xC5: "\u008f", 0xC6: "\u0092", 0xC7: "\u0080", 0xC8: "E", 0xC9: "\u0090", 0xCA: "E", 0xCB: "E", 0xCC: "I", 0xCD: "I", 0xCE: "I", 0xCF: "I", 0xD0: "D", 0xD1: "\u00a5", 0xD2: "O", 0xD3: "O", 0xD4: "O", 0xD5: "O", 0xD6: "\u0099", 0xD7: "x", 0xD8: "O", 0xD9: "U", 0xDA: "U", 0xDB: "U", 0xDC: "\u009a", 0xDD: "Y", 0xDE: "?", 0xDF: "\u00e1", 0xE0: "\u0085", 0xE1: "\u00a0", 0xE2: "\u0083", 0xE3: "a", 0xE4: "\u0084", 0xE5: "\u0086", 0xE6: "\u0091", 0xE7: "\u0087", 0xE8: "\u008a", 0xE9: "\u0082", 0xEA: "\u0088", 0xEB: "\u0089", 0xEC: "\u008d", 0xED: "\u00a1", 0xEE: "\u008c", 0xEF: "\u008b", 0xF0: "d", 0xF1: "\u00a4", 0xF2: "\u0095", 0xF3: "\u00a2", 0xF4: "\u0093", 0xF5: "o", 0xF6: "\u0094", 0xF7: "\u00f6", 0xF8: "o", 0xF9: "\u0097", 0xFA: "\u00a3", 0xFB: "\u0096", 0xFC: "\u0081", 0xFD: "y", 0xFE: "?", 0xFF: "\u0098"}
# code points of the characters 0x80..0xFF
const NU_C2U := [0x00C7, 0x00FC, 0x00E9, 0x00E2, 0x00E4, 0x00E0, 0x00E5, 0x00E7, 0x00EA, 0x00EB, 0x00E8, 0x00EF, 0x00EE, 0x00EC, 0x00C4, 0x00C5, 0x00C9, 0x00E6, 0x00C6, 0x00F4, 0x00F6, 0x00F2, 0x00FB, 0x00F9, 0x00FF, 0x00D6, 0x00DC, 0x00A2, 0x00A3, 0x00A5, 0x20A7, 0x0192, 0x00E1, 0x00ED, 0x00F3, 0x00FA, 0x00F1, 0x00D1, 0x00AA, 0x00BA, 0x00BF, 0x2310, 0x00AC, 0x00BD, 0x00BC, 0x00A1, 0x00AB, 0x00BB, 0x2591, 0x2592, 0x2593, 0x2502, 0x2524, 0x2561, 0x2562, 0x2556, 0x2555, 0x2563, 0x2551, 0x2557, 0x255D, 0x255C, 0x255B, 0x2510, 0x2514, 0x2534, 0x252C, 0x251C, 0x2500, 0x253C, 0x255E, 0x255F, 0x255A, 0x2554, 0x2569, 0x2566, 0x2560, 0x2550, 0x256C, 0x2567, 0x2568, 0x2564, 0x2565, 0x2559, 0x2558, 0x2552, 0x2553, 0x256B, 0x256A, 0x2518, 0x250C, 0x2588, 0x2584, 0x258C, 0x2590, 0x2580, 0x03B1, 0x00DF, 0x0393, 0x03C0, 0x03A3, 0x03C3, 0x00B5, 0x03C4, 0x03A6, 0x0398, 0x03A9, 0x03B4, 0x221E, 0x03C6, 0x03B5, 0x2229, 0x2261, 0x00B1, 0x2265, 0x2264, 0x2320, 0x2321, 0x00F7, 0x2248, 0x00B0, 0x2219, 0x00B7, 0x221A, 0x207F, 0x00B2, 0x25A0, 0x00A0]


func latin1_to_cp437(v: Variant) -> String:
	return rf(S(v), "[\\x80-\\xFF]", func(r: RegExMatch) -> String: return NU_L2C.get(r.get_string().unicode_at(0), "?"))


func cp437_to_utf8(v: Variant) -> String:
	return rf(S(v), "[\\x80-\\xFF]", func(r: RegExMatch) -> String: return nu_uni_to_utf8(NU_C2U[r.get_string().unicode_at(0) - 128]))


# 0.4.36: one code point (from \uXXXX or &#NNN;) as UTF-8 bytes
func nu_uni_to_utf8(c: int) -> String:
	if c < 0x80:
		return chr_(c)
	if c < 0x800:
		return char(0xC0 | (c >> 6)) + char(0x80 | (c & 63))
	return char(0xE0 | (c >> 12)) + char(0x80 | ((c >> 6) & 63)) + char(0x80 | (c & 63))


# 0.4.36: game files written before 0.4.36 hold Latin-1 (their names must be
# read that way once); unpack leaves VPA64CP437.FLG
func nu_files_cp437() -> bool:
	return file_exists("VPA64CP437.FLG")


# The string part of jsonParse1
func _json_string(s: String, esc: bool) -> String:
	if esc:
		s = rf(s, "\\\\u([0-9A-Fa-f]{4})", func(r: RegExMatch) -> String: return nu_uni_to_utf8(r.get_string(1).hex_to_int()))   # 0.4.36: \u00fc -> UTF-8
		s = rf(s, "\\\\(.)", func(r: RegExMatch) -> String: return state_unquote(r.get_string(1)))
	# Nu data is in UTF-8. Translate what we can to latin-1 and on into code page 437
	# (see latin1_to_cp437). Doing it here conveniently handles all places with
	# possible UTF-8, including ship names, messages, and notes.
	if not m(s, "[\\x80-\\xFF]"):
		return s
	s = utf8_to_latin1(nu_typo(s))
	s = rs(s, "[\\xC4-\\xF4][\\x80-\\xBF]+", "?")          # what is left of UTF-8: no such letter
	return latin1_to_cp437(s)


# 0.4.35: typographic quotes, dashes and the ellipsis (UTF-8) as plain
# characters - Latin-1 has none of them, so far they became '?'
func nu_typo(x: String) -> String:
	x = rs(x, "\\xE2\\x80[\\x98\\x99\\xB2]", "'")
	x = rs(x, "\\xE2\\x80[\\x9C\\x9D\\x9E\\xB3]", "\"")
	x = rs(x, "\\xE2\\x80[\\x90-\\x95]", "-")
	x = rs(x, "\\xE2\\x80\\xA6", "...")
	return rs(x, "\\xC2\\xA0", " ")


# fd: null = STDOUT, otherwise a PerlFile
func json_dump(fd: PerlFile, tree: Variant, prefix: String) -> void:
	var parts := PackedStringArray()
	_json_dump(parts, tree, prefix)
	if fd:
		fd.p("".join(parts))
	else:
		out("".join(parts))


func _json_dump(o: PackedStringArray, tree: Variant, prefix: String) -> void:
	var indent := prefix + "    "
	if is_array(tree):
		# Array.
		if tree.is_empty():
			# Empty
			o.append("[]")
		elif tree.any(func(x: Variant) -> bool: return is_hash(x) or is_array(x) or m(S(x), "\\D") != null):
			# Full form
			o.append("[\n" + indent)
			var i := false
			for x: Variant in tree:
				if i:
					o.append(",\n" + indent)
				i = true
				_json_dump(o, x, indent)
			o.append("\n" + prefix + "]")
		else:
			# Short form
			o.append("[")
			var i := 0
			for x: Variant in tree:
				if i > 20:
					o.append(",\n" + indent)
					i = 0
				else:
					if i:
						o.append(",")
					i += 1
				_json_dump(o, x, indent)
			o.append("]")
	elif is_hash(tree):
		# Hash
		o.append("{")
		var i := false
		for k: String in sorted_keys(tree):
			if i:
				o.append(",")
			i = true
			o.append("\n" + indent + "\"" + state_quote(k) + "\": ")
			_json_dump(o, tree[k], indent)
		if i:
			o.append("\n" + prefix)
		o.append("}")
	else:
		o.append(_json_scalar(tree))


func _json_scalar(v: Variant) -> String:
	if v == null:
		return "null"
	var s := S(v)
	if m(s, "^-?\\d+$"):
		return s
	return "\"" + state_quote(s) + "\""


func json_format(tree: Variant) -> String:
	if is_array(tree):
		return "[" + ",".join(PackedStringArray(tree.map(json_format))) + "]"
	if is_hash(tree):
		return "{" + ",".join(PackedStringArray(sorted_keys(tree).map(
			func(k: String) -> String: return "\"" + state_quote(k) + "\":" + json_format(tree[k])))) + "}"
	return _json_scalar(tree)


######################################################################
#
#  Utilities
#
######################################################################

func get_newest(k: Dictionary) -> Variant:
	var keys := sorted_num_keys(k)
	return k[keys[-1]] if not keys.is_empty() else null


func replicate(n: int, x: Variant) -> Array:
	var r := []
	r.resize(n)
	r.fill(x)
	return r


func sequence(a: int, b: int) -> Array:
	return range(a, a + b)


# Array search: given an array, returns the element which has {key} = value
func asearch(p_array: Variant, key: String, value: Variant, default: Variant = null) -> Variant:
	var v: Variant = N(value)
	for x: Variant in L(p_array):
		if N(G(x, key)) == v:
			return x
	return default


func utf8_to_latin1(v: Variant) -> String:
	return rf(S(v), "([\\xC0-\\xC3])([\\x80-\\xBF])", func(r: RegExMatch) -> String:
		return chr_(((r.get_string(1).unicode_at(0) & 3) << 6) + (r.get_string(2).unicode_at(0) & 63)))


func latin1_to_utf8(v: Variant) -> String:
	return rf(S(v), "[\\x80-\\xFF]", func(r: RegExMatch) -> String:
		var c := r.get_string().unicode_at(0)
		return char(0xC0 + (c >> 6)) + char(0x80 + (c & 63)))


# For the screen: names are code page 437, but texts sent straight from the
# server (query) are UTF-8
func display_text(s: String) -> String:
	if not m(s, "[\\x80-\\xFF]"):
		return s.replace(NUL, " ")
	if not m(s, "^(?:[^\\x80-\\xFF]|[\\xC2-\\xDF][\\x80-\\xBF]|[\\xE0-\\xEF][\\x80-\\xBF]{2}|[\\xF0-\\xF4][\\x80-\\xBF]{3})*$"):
		s = cp437_to_utf8(s)
	return to_bytes(s).get_string_from_utf8()


# 1.0.49: which times and turns planets.nu sends (Home Sector: "Turn added 19 minutes from now"): VPA64NUT.TXT, names of fields with
# their numbers and times; no keys, names or messages
func note_times(label: String, reply: Variant) -> void:
	if dead or not is_hash(reply):
		return
	var keep: int = errno
	var all := []
	if file_exists("VPA64NUT.TXT"):
		var skip := false
		for l: String in read_file("VPA64NUT.TXT").replace("\r", "").split("\n"):
			if l.begins_with("["):
				skip = l == "[" + label + "]"
			if not skip and l != "":
				all.append(l)
	all.append("[" + label + "]")
	all.append("clock = " + Time.get_datetime_string_from_system(true))
	_note_fields(all, reply, "", 0, label != "loadturn")
	var h := open_write("VPA64NUT.TXT", true)
	if h != null:
		h.p("\n".join(all) + "\n")
		h.close()
	errno = keep


func _note_fields(all: Array, d: Dictionary, path: String, depth: int, every: bool) -> void:
	var names := []
	for k: Variant in d:
		var key := S(k)
		var v: Variant = d[k]
		if m(key, "(?i)key|pass|mail|token|user|name|desc|account|created"):
			continue
		if is_hash(v):
			if depth < 3 and key != "settings":
				_note_fields(all, v, path + key + ".", depth + 1, every)
		elif v is Array:
			names.append("%s[%d]" % [key, v.size()])
			if m(key, "(?i)turn|bank|time") and v.size() <= 20:
				all.append(path + key + " = " + S(JSON.stringify(v)).left(600))
		elif m(key, "(?i)turn|time|date|next|last|wait|minute|hour|host|add|avail|bank|left") or every:
			all.append(path + key + " = " + S(v).left(80).replace("\n", " "))
		else:
			names.append(key)
	all.append(path + "(other) = " + ",".join(names))
