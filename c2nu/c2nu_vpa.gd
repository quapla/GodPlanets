# c2nu_vpa.gd - VPA files (MAP.INI, VPA64ADDON.INI, VPA64NU.INI), player messages, activity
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
extends "res://c2nu/c2nu_files.gd"

const NL := "\r\n"


# Find a stock
func unp_find_stock(base_id: Variant, parsed_reply: Variant, stock_type: int, stock_id: Variant) -> Dictionary:
	var b: Variant = N(base_id)
	var i: Variant = N(stock_id)
	for x: Variant in L(G2(parsed_reply, "rst", "stock")):
		if N(G(x, "starbaseid")) == b and N(G(x, "stocktype")) == stock_type and N(G(x, "stockid")) == i:
			return x
	return {"amount": 0, "builtamount": 0}


######################################################################
#
#  VPA
#
######################################################################

func make_vpa_files(parsed_reply: Variant) -> void:
	if dead:
		return
	var sett: Variant = G2(parsed_reply, "rst", "settings")
	var yes := func(k: String) -> String: return "Yes" if T(G(sett, k)) else "No"
	var sizew: Variant = N(G(sett, "mapwidth"))
	if sizew == N(G(sett, "mapheight")):						# only square maps supported
		out("Updating MAP.INI...\n")
		state_vpa("MAP", "Size", sizew + 20)  # Need for correct work
	if sizew != N(G(sett, "mapheight")) and T(G(sett, "sphere")):		# GodPlanets 1.0.35: VPA64 has one size for both directions
		out("WARNING: this map is a sphere, but not a square (%s x %s). VPA64 cannot count the way over the edge: switched off.\n" % [S(sizew), S(G(sett, "mapheight"))])
		state_vpa("MAP", "Wrap", "No")
	else:
		state_vpa("MAP", "Wrap", yes.call("sphere")) # Wrap?
	# VPA64 4.0a5: the file is called VPA64ADDON.INI; an existing VPAADDON.INI is taken over once
	if not file_exists("VPA64ADDON.ini") and file_exists("VPAADDON.ini"):
		var i := open_read("VPAADDON.ini")
		var o := open_write("VPA64ADDON.ini") if i else null
		if o:
			o.p(i.data)
			o.close()
	out("Updating VPA64ADDON.INI...\n")
	state_vpa("VPA64ADDON", "NU", "Yes")
	state_vpa("VPA64ADDON", "NU-UnlimitedFuel", yes.call("unlimitedfuel"))
	state_vpa("VPA64ADDON", "NU-UnlimitedAmmo", yes.call("unlimitedammo"))
	state_vpa("VPA64ADDON", "NU-NoSupplies", yes.call("nosupplies"))
	state_vpa("VPA64ADDON", "NU-DirectTransferAmmo", yes.call("directtransferammo"))
	state_vpa("VPA64ADDON", "NU-DirectTransferMC", yes.call("directtransfermc"))
	state_vpa("VPA64ADDON", "NU-NuIonStorms", yes.call("nuionstorms"))
	make_vpa64_nu_file(parsed_reply)
	make_vpa64_chat_file(parsed_reply)     # 0.4.25


# 0.4.10: is advantage adv active for the player?  Same rule as the planets.nu
# client (Advantages.IsActive).
func nu_adv_active(parsed_reply: Variant, adv: Variant) -> bool:
	var player: Variant = G2(parsed_reply, "rst", "player")
	var sett: Variant = G2(parsed_reply, "rst", "settings")
	if not T(player) or not T(G(player, "raceid")):
		return false
	var raceid: Variant = N(player["raceid"])
	var list: Variant
	if not T(G(player, "activeadvantages")) or (not T(G(sett, "campaignmode")) and not T(G(sett, "presetadvantages"))):
		for e: Array in [[57, 8, "starbasefightertransfer"], [36, 4, "fascistdoublebeams"], [62, 3, "superspyadvanced"],
				[63, 3, "cloakandintercept"], [79, 1, "quantumtorpedos"], [77, 8, "galacticpower"], [70, 9, "hardenedmines"]]:
			if N(adv) == e[0]:
				return raceid == e[1] and T(G(sett, e[2]))
		list = G(asearch(G2(parsed_reply, "rst", "races"), "id", raceid), "baseadvantages")
		if list == null:
			return false
	else:
		list = player["activeadvantages"]
	return split_(",", S(list)).has(S(adv))


# 0.4.12: "2/21/2023 10:00:00 PM" -> seconds (as if UTC); null if not a date
# 1.0.49: Home Sector: the bank of turns; a place of it that waits has the time when its turn comes
func _home_sector(o: PerlFile, rst: Variant, server_now: Variant) -> void:
	var h: Variant = G(rst, "homesector")
	if not is_hash(h):
		return
	var shift := int(Time.get_unix_time_from_system()) - int(server_now) if server_now != null else 0      # clock of this computer
	o.p("HomeSector = 1" + NL)
	o.p("TurnsPlayed = %d" % I(O(G(h, "turnsplayed"), 0)) + NL)
	o.p("TurnBankMax = %d" % I(O(G(h, "turnbankmax"), 0)) + NL)
	var times := []
	var raw := []
	for x: Variant in L(G(h, "turnbank")):
		var parts: Array = x.values() if is_hash(x) else [x]
		for v: Variant in parts:
			raw.append(S(v))
			var t: Variant = _any_date(v)
			if t != null:
				times.append(str(int(t) + shift))
				break
	o.p("TurnBank = " + ",".join(times) + NL)
	o.p("TurnBankRaw = " + _one_line(",".join(raw)).left(400) + NL)
	o.p("ColonistCapacity = " + S(O(G(h, "colonistcapacity"), 0)) + NL)


# 12/28/2026 9:59:03 PM or 2026-12-28T21:58:52(.123)(Z), in the time of the server (UTC)
func _any_date(v: Variant) -> Variant:
	var t: Variant = nu_parse_date(v)
	if t != null:
		return t
	var r := m(S(v), "^\\s*(\\d{4}-\\d\\d-\\d\\d)[T ](\\d\\d:\\d\\d:\\d\\d)")
	return int(Time.get_unix_time_from_datetime_string(r.get_string(1) + "T" + r.get_string(2))) if r != null and not r.get_string(1).begins_with("0001") else null


func nu_parse_date(d: Variant) -> Variant:
	if d == null:
		return null
	var r := m(S(d), "(?i)^\\s*(\\d+)/(\\d+)/(\\d+)\\s+(\\d+):(\\d+):(\\d+)\\s*([AP]M)?\\s*$")
	if r == null:
		return null
	var mo := r.get_string(1).to_int()
	var da := r.get_string(2).to_int()
	var ye := r.get_string(3).to_int()
	var h := r.get_string(4).to_int()
	if r.get_string(7) != "":
		if h == 12:
			h = 0
		if r.get_string(7).to_upper() == "PM":
			h += 12
	if ye < 1971 or mo < 1 or mo > 12 or da < 1 or da > 31:
		return null
	# days since 1970-01-01 (civil calendar), no modules needed
	var y := ye
	var mm := mo
	if mm <= 2:
		y -= 1
		mm += 12
	@warning_ignore("integer_division")
	var days := 365 * y + y / 4 - y / 100 + y / 400 + (153 * (mm - 3) + 2) / 5 + da - 719469
	return ((days * 24 + h) * 60 + r.get_string(5).to_int()) * 60 + r.get_string(6).to_int()


func _strip_tags(x: String, br: String) -> String:
	x = rs(x, "(?i)<br\\s*/?>", br)
	x = rs(x, "<[^>]*>", "")
	return x.replace("&amp;", "&").replace("&lt;", "<").replace("&gt;", ">").replace("&quot;", "\"").replace("&#39;", "'")


func _short_date(v: Variant) -> String:
	var date := rs(S(O(v, "")), "T", " ", false)
	return rs(date, ":\\d\\d(\\.\\d+)?$", "", false)


# $act = $parsedReply->{activity}, possibly one level deeper; always a list
func _activity_list(parsed_reply: Variant) -> Array:
	var act: Variant = G(parsed_reply, "activity")
	if is_hash(act):
		act = act.get("activity")
	return act if is_array(act) else []


# 0.4.25: VPA64CHAT.TXT - the messages between the players, for the diplomacy
# screen of VPA64.  One line each, fields separated by a tab:
#   id, turn, date, direction, race, text
# direction: I = to us, O = from us, P = public (to the whole sector);
# race = the other player (for P: the writer), 0 = the host / nobody.
# Sources: the activity feed (sent with every turn) and "mymessages".
func make_vpa64_chat_file(parsed_reply: Variant) -> void:
	if dead:
		return
	var rst: Variant = G(parsed_reply, "rst")
	var me: Variant = G(rst, "player")
	var race_of_account := {}
	var race_of_user := {}
	for pl: Variant in L(O(G(rst, "players"), [])):
		if not (is_hash(pl) and T(pl.get("id"))):
			continue
		var race: Variant = rst_map_owner_to_race(parsed_reply, pl["id"])
		if T(pl.get("accountid")):
			race_of_account[S(pl["accountid"])] = race
		if S(pl.get("username")) != "":
			race_of_user[S(pl["username"]).to_lower()] = race
	var lines := []
	for x: Variant in _activity_list(parsed_reply):
		_chat_add(lines, x, me, race_of_account, race_of_user)
	var my_id: Variant = N(O(G(me, "id"), -1))
	for x: Variant in L(O(G(rst, "mymessages"), [])):
		if not is_hash(x):
			continue
		# 0.4.33: ownerid = the receiver, target = the writer; written by us
		# (target = us, the copy of the receiver) means "from us to ownerid"
		var dir := "I"
		var race: Variant = O(rst_map_owner_to_race(parsed_reply, O(x.get("target"), 0)), 0)
		if N(x.get("target")) == my_id and N(x.get("ownerid")) != my_id:
			dir = "O"
			race = O(rst_map_owner_to_race(parsed_reply, O(x.get("ownerid"), 0)), 0)
		lines.append(join_("\t", ["m" + S(N(x.get("id"))), N(x.get("turn")), "", dir, race,
			_chat_clean(S(O(x.get("headline"), "")) + ": " + S(O(x.get("body"), "")))]))
	var o := open_write("VPA64CHAT.TXT")
	if o == null:
		out("WARNING: cannot write VPA64CHAT.TXT: %s\n" % strerror())
		return
	var seen := {}
	for l: String in sort_stable(lines, func(a: String, b: String) -> int:
			var c := cmp_num(a.get_slice("\t", 1), b.get_slice("\t", 1))
			return c if c else cmp_str(a, b)):
		if seen.has(l):
			continue
		seen[l] = true
		o.p(l + NL)
	o.close()


func _chat_clean(v: Variant) -> String:
	var x := _strip_tags(S(v), " / ")
	# 0.4.36: the text is code page 437 already (json_parse1)
	x = rs(x, "[\\r\\n\\t]+", " ")
	x = rs(x, " +", " ")
	return x.trim_prefix(" ").trim_suffix(" ")


func _chat_add(lines: Array, it: Variant, me: Variant, race_of_account: Dictionary, race_of_user: Dictionary) -> void:
	if not is_hash(it):
		return
	if N(it.get("sourcetype")) == 1:                 # written by a player
		var from: Variant = O(race_of_account.get(S(it.get("sourceid"))), 0)
		var mine: bool = N(it.get("sourceid")) == N(O(G(me, "accountid"), -1))
		var dir := "P"
		var race: Variant = from
		if N(it.get("scope")) == 3:                  # private
			if mine:
				dir = "O"
				race = O(race_of_user.get(S(O(it.get("targetname"), "")).to_lower()), 0)
			else:
				dir = "I"
		lines.append(join_("\t", [N(it.get("id")), N(it.get("turn")), _short_date(it.get("dateadded")), dir, race, _chat_clean(it.get("message"))]))
	for x: Variant in L(O(it.get("_replies"), [])):
		_chat_add(lines, x, me, race_of_account, race_of_user)


# messages of other players in the activity list, with all replies
func _inbox_walk(items: Array, it: Variant, my_account: Variant) -> void:
	if not is_hash(it):
		return
	if N(it.get("sourcetype")) == 1 and N(it.get("sourceid")) != my_account:
		items.append(it)
	for x: Variant in L(O(it.get("_replies"), [])):
		_inbox_walk(items, x, my_account)


# 0.4.35: the messages players write (planets.nu "activity") come only through
# the activity list, not with the result's messages - so far they were only in
# VPA64CHAT.TXT (Alt-D).  They go into the inbox mdata<race>.dat as well, so the
# message reader (F3) shows every message.  unpack: the messages of this turn
# and of the turn before (like VGAP, where a message written in turn N arrives
# with turn N+1); activity: new ones of the current turn.  Each one ends with
# "NU message #id", so none is added twice.
func nu_inbox_player(parsed_reply: Variant, race: Variant, mode: String) -> void:
	if dead:
		return
	var rst: Variant = G(parsed_reply, "rst")
	if not is_hash(rst) or not T(race):
		return
	var turn: Variant = N(G2(rst, "settings", "turn"))
	var me: Variant = O(rst.get("player"), {})
	var who := {}
	for pl: Variant in L(O(rst.get("players"), [])):
		if not (is_hash(pl) and T(pl.get("accountid"))):
			continue
		var r: Variant = O(rst_map_owner_to_race(parsed_reply, pl.get("id")), 0)
		var rn := rst_slot_name(parsed_reply, r, "shortname")
		who[S(pl["accountid"])] = [r,
			rs(rn, "^\\s+|\\s+$", ""), S(O(pl.get("username"), ""))]
	var items := []
	for x: Variant in _activity_list(parsed_reply):
		_inbox_walk(items, x, N(O(G(me, "accountid"), -1)))
	var min_turn: Variant = turn - 1 if mode == "unpack" else turn
	items = items.filter(func(x: Dictionary) -> bool:
		var t: Variant = N(x.get("turn"))
		return t >= min_turn and t <= turn)
	if items.is_empty():
		return
	# the inbox as it is
	var fname := "mdata%s.dat" % S(race)
	var raw := []
	var h := open_read(fname)
	if h:
		var d := h.data
		var n := d.decode_u16(0) if d.size() >= 2 else 0
		for i in n:
			var ol := unpack("Vv", substr_b(d, 2 + 6 * i, 6))
			if ol.size() == 2 and ol[0] >= 1 and ol[0] - 1 + ol[1] <= d.size():
				raw.append(d.slice(ol[0] - 1, ol[0] - 1 + ol[1]))
	var have := {}
	for x: PackedByteArray in raw:
		var t := x.duplicate()
		for i in t.size():
			t[i] = (t[i] - 13) & 255
		for r in rx("NU message #(\\d+)").search_all(from_bytes(t)):
			have[r.get_string(1)] = true
	var new := []
	for it: Dictionary in sort_by(items, "id"):
		var id: Variant = N(it.get("id"))
		if id == 0 or have.has(S(id)):
			continue
		have[S(id)] = true
		var w: Array = O(who.get(S(O(it.get("sourceid"), 0))), [0, "?", ""])
		var fr: Variant = N(w[0])
		var date := _short_date(it.get("dateadded"))
		var text := _strip_tags(S(O(it.get("message"), "")), "\n")                 # 0.4.36: code page 437 already
		# 0.4.36: other entities (&#252; &uuml; ...) as code page 437
		var ent := {"auml": 0xE4, "ouml": 0xF6, "uuml": 0xFC, "Auml": 0xC4, "Ouml": 0xD6, "Uuml": 0xDC, "szlig": 0xDF, "nbsp": 0x20}
		text = rf(text, "&(\\w+);", func(r: RegExMatch) -> String:
			return latin1_to_cp437(char(ent[r.get_string(1)])) if ent.has(r.get_string(1)) else r.get_string())
		text = rf(text, "&#(\\d+);", func(r: RegExMatch) -> String:
			var c: Variant = N(r.get_string(1))
			return latin1_to_cp437(chr_(int(c))) if c < 256 else "?")
		# VPA64 shows at most 20 lines of 40 characters per message: a long
		# one is split into parts (1/n), (2/n) ... with the same heading
		var body := []
		for l: String in split_("\n", text):
			for s: String in split_("\n", rst_format_message(l)):
				s = rs(s, "^\\s+|\\s+$", "")
				while s.length() > 40:
					body.append(s.substr(0, 40))
					s = s.substr(40)
				body.append(s)
		while not body.is_empty() and body[0] == "":
			body.pop_front()
		while not body.is_empty() and body[-1] == "":
			body.pop_back()
		var per := 12                       # 20 lines - 6 heading - 2 for the mark
		@warning_ignore("integer_division")
		var parts := maxi((body.size() + per - 1) / per, 1)
		for p in range(1, parts + 1):
			var part := " (%d/%d)" % [p, parts] if parts > 1 else ""
			var l := [sprintf("(-r%X000)<<< Subspace Message >>>", [fr if fr > 0 and fr < 16 else 0]), "",
				"From: " + S(w[1]) + (" (%s)" % w[2] if w[2] != "" else ""),
				"To  : " + ("you" if N(it.get("scope")) == 3 else "all players"),
				"Turn " + S(it.get("turn")) + (", " + date if date != "" else "") + part, ""]
			l.append_array(body.slice((p - 1) * per, p * per))
			l.append_array(["", "NU message #" + S(id) + part])
			new.append(rst_encrypt_message(join_("\n", l.map(func(x: String) -> String: return x.substr(0, 40)))))
	if new.is_empty():
		return
	unp_write_messages(fname, raw + new)
	# VPA64 remembers the number of messages of the turn in VPA64MSG.DAT and
	# writes it back into the inbox when it starts; without that cache it
	# counts again (as at the first start of every turn)
	unlink("VPA64MSG.DAT")
	unlink("vpa64msg.dat")
	out("Inbox: %d player message(s) added to %s\n" % [new.size(), fname])


# 0.4.25: messages written in VPA64 (VPA64CHAT.OUT: turn, race, text - tab
# separated) go to the server after the orders.  Sent lines move to
# VPA64CHAT.SNT, refused ones stay.
# 0.4.38: a line of VPA64CHAT.SNT starts with "D<date time>\t" (local time
# when it was sent) - VPA64 4.1.66 shows it with the own messages (Alt-D)
func snt_stamp() -> String:
	var t := Time.get_datetime_dict_from_system()
	return "D%04d-%02d-%02d %02d:%02d\t" % [t["year"], t["month"], t["day"], t["hour"], t["minute"]]


# POST /game/sendmessage; returns the parsed reply
# 1.0.53: without a receiver it goes to the public board, as in the client of planets.nu (postGameMessage)
func _send_message(to: String, body: String) -> Variant:
	var q := ["gameid", state_get("gameid"), "playerid", state_get("playerid"), "apikey", state_get("apikey")]
	if to != "":
		q.append_array(["to", to + ","])
	return http_try("POST /game/sendmessage HTTP/1.0\n",       # 0.4.43
		http_build_query(q + ["body", cp437_to_utf8(body)]))       # 0.4.36: VPA64 writes code page 437


func mkt_send_messages(parsed_reply: Variant) -> void:
	var h := open_read("VPA64CHAT.OUT", true)
	if h == null:
		return
	var keep := []
	while true:
		var line: Variant = h.line()
		if line == null:
			break
		var f := split_("\\t", rs(line, "[\\r\\n]+$", "", false), 3)
		if f.size() < 3 or f[2] == "":
			continue
		var race: String = f[1]
		var to: Variant = null
		var myid: Variant = O(G3(parsed_reply, "rst", "player", "id"), 0)
		var all: bool = N(race) == N(rst_map_owner_to_race(parsed_reply, myid))     # 0.4.33: own row of VPA64 = to all
		if all:
			to = ""                                                     # 1.0.53: one message on the public board
		else:
			to = rst_map_race_to_owner(parsed_reply, race)              # 0.4.45
		if to == null:
			out("Message to race %s: no such player, not sent.\n" % race)
			keep.append(line)
			continue
		var r: Variant = _send_message(to, f[2])
		if dead:
			return
		if is_hash(r) and T(r.get("success")):
			out("++ Message to %s sent ++\n" % ("all players" if all else "player " + S(to)))
			var snt := open_write("VPA64CHAT.SNT", true, true)
			if snt:
				snt.p(snt_stamp() + line)   # 0.4.38: with the time sent
				snt.close()
		else:
			out("++ Message to %s failed ++ " % ("all players" if all else "player " + S(to)) + (S(r.get("error")) if is_hash(r) else "") + "\n")
			keep.append(line)
	if keep.is_empty():
		unlink("VPA64CHAT.OUT")
	else:
		var o := open_write("VPA64CHAT.OUT", true)
		if o:
			o.p("".join(PackedStringArray(keep)))
			o.close()


# 0.4.34: the 40-character lines of a VGAP message as running text - a full line
# (the next word would not have fit) goes on with the next one, a short line or an
# empty one ends a paragraph
func nu_reflow(sep: String, lines: Array) -> String:
	var o := ""
	var prev: Variant = null
	for l: String in lines:
		if prev == null:
			o = l
		elif l == "":
			if sep != " / ":
				o += sep
		else:
			var r := m(l, "^(\\S+)")
			var w := r.get_string(1).length() if r else 0
			if prev != "" and prev.length() + 1 + w > 40:
				o += " " + l
			else:
				o += sep + l
		prev = l
	return o


# 1.0.53: the texts in the outbox that go to all: marked "Universal Message", with a copy for every other player who is
# still in the game (if one copy was deleted, the rest go one by one).  The header names all receivers, so the copies are equal
func _outbox_public(parsed_reply: Variant, data: PackedByteArray, n: int, own: Variant) -> Dictionary:
	var to_of := {}
	for i in n:
		if 12 + i * 10 > data.size():
			break
		var e := unpack("Vvvv", data.slice(2 + i * 10, 12 + i * 10))
		var s: Variant = substr_b(data, e[0] - 1, e[1])
		if s == null:
			continue
		var raw: PackedByteArray = s
		var dec := raw.duplicate()
		for j in dec.size():
			dec[j] = 10 if dec[j] == 26 else (dec[j] - 13) & 255
		if not from_bytes(dec).contains("<<< Universal Message >>>"):
			continue
		if not to_of.has(raw):
			to_of[raw] = {}
		to_of[raw][int(e[3])] = true
	var need := []
	for pl: Variant in L(O(G2(parsed_reply, "rst", "players"), [])):
		if is_hash(pl) and T(pl.get("id")) and (pl.get("status") == null or N(pl["status"]) == 1 or N(pl["status"]) == 7):
			var r: Variant = N(rst_map_owner_to_race(parsed_reply, pl["id"]))
			if r >= 1 and r <= 11 and r != own:
				need.append(int(r))
	var res := {}
	for raw: PackedByteArray in to_of:
		if not need.is_empty() and need.all(func(r: int) -> bool: return to_of[raw].has(r)):
			res[raw] = true
	return res


# 0.4.33: the outbox of VPA64 / VGA Planets (MESSn.DAT: word count, then per
# message long offset (1-based), word length, word from, word to; text +13,
# line end chr(26)).  Each message goes to its player as an in-game message;
# sent ones also go to VPA64CHAT.SNT (the diplomacy screen), the outbox keeps
# only those that failed.  Messages to the host (12) are not sent.
func mkt_send_outbox(parsed_reply: Variant) -> void:
	if dead:
		return
	var myid: Variant = O(G3(parsed_reply, "rst", "player", "id"), 0)
	var race := S(rst_map_owner_to_race(parsed_reply, myid))
	var fn := "mess%s.dat" % race
	var h := open_read(fn)
	if h == null or h.data.size() < 2:
		return
	var data := h.data
	var n := data.decode_u16(0)
	if n == 0:
		return
	var turn: Variant = O(G3(parsed_reply, "rst", "settings", "turn"), 0)
	var keep := []
	var sent := 0
	var pub := _outbox_public(parsed_reply, data, n, N(race))             # 1.0.53
	var pub_ok := {}
	for i in n:
		var hp := 2 + i * 10
		if hp + 10 > data.size():
			break
		var e := unpack("Vvvv", data.slice(hp, hp + 10))
		var to: int = e[3]
		var s: Variant = substr_b(data, e[0] - 1, e[1])
		var raw: PackedByteArray = s if s != null else PackedByteArray()
		var dec := raw.duplicate()
		for j in dec.size():
			dec[j] = 10 if dec[j] == 26 else (dec[j] - 13) & 255
		var lines := split_("\n", from_bytes(dec))
		# the header the message writer puts on top
		while not lines.is_empty() and m(lines[0], "(?i)^\\s*$|^\\s*<<|^\\s*(FROM|TO)\\s*:|^\\s*\\(-[a-z0-9]+\\)"):
			lines.pop_front()
		lines = lines.map(func(x: String) -> String: return rs(x, "\\s+$", "", false))
		while not lines.is_empty() and lines[-1] == "":
			lines.pop_back()
		if lines.is_empty():
			continue
		if to < 1 or to > 11:
			out("Outbox message %d to the host: not sent.\n" % i)
			continue
		# 1.0.53: a "Universal Message" to every player goes once to the public board
		var text := nu_reflow("<br/>", lines)
		if pub.has(raw):
			if not pub_ok.has(raw):
				var ans: Variant = _send_message("", text)
				if dead:
					return
				pub_ok[raw] = is_hash(ans) and T(ans.get("success"))
				if pub_ok[raw]:
					out("++ Outbox message to all players sent ++\n")
					sent += 1
					var all_snt := open_write("VPA64CHAT.SNT", true, true)
					if all_snt:                                 # own race = to all
						all_snt.p(snt_stamp() + S(turn) + "\t" + race + "\t" + nu_reflow(" / ", lines) + "\r\n")
						all_snt.close()
				else:
					out("++ Outbox message to all players failed ++ " + (S(ans.get("error")) if is_hash(ans) else "") + "\n")
			if not pub_ok[raw]:
				keep.append([raw, e[2], to])
			continue
		var pid: Variant = null
		for pl: Variant in L(O(G2(parsed_reply, "rst", "players"), [])):
			if is_hash(pl) and T(pl.get("id")) and N(rst_map_owner_to_race(parsed_reply, pl["id"])) == to:
				pid = pl["id"]
		if pid == null:
			out("Outbox message to race %d: no such player, kept.\n" % to)
			keep.append([raw, e[2], to])
			continue
		var res: Variant = _send_message(S(pid), nu_reflow("<br/>", lines))   # 0.4.36
		if dead:
			return
		if is_hash(res) and T(res.get("success")):
			out("++ Outbox message to player %s sent ++\n" % S(pid))
			sent += 1
			var snt := open_write("VPA64CHAT.SNT", true, true)
			if snt:
				snt.p(snt_stamp() + S(turn) + "\t" + str(to) + "\t" + nu_reflow(" / ", lines) + "\r\n")   # 0.4.38
				snt.close()
		else:
			out("++ Outbox message to player %s failed ++ " % S(pid) + (S(res.get("error")) if is_hash(res) else "") + "\n")
			keep.append([raw, e[2], to])
	# the outbox keeps the ones that failed
	var body := PackedByteArray()
	var head := pv(keep.size())
	var pos := 2 + 10 * keep.size() + 1
	for k: Array in keep:
		head.append_array(pack("Vvvv", [pos, k[0].size(), k[1], k[2]]))
		body.append_array(k[0])
		pos += k[0].size()
	var o := open_write(fn)
	if o:
		o.p(head)
		o.p(body)
		o.close()
	if sent or not keep.is_empty():
		out("Outbox: %d message(s) sent" % sent + (", %d kept" % keep.size() if not keep.is_empty() else "") + ".\n")


# 0.4.25: "activity --brief" for the VPA64 Suite: is there a new message?
func do_activity() -> void:
	var reply := http_call("POST /account/ingameactivity HTTP/1.0\n",
		http_build_query(["gameid", state_get("gameid"),
			"playerid", state_get("playerid"),
			"apikey", state_get("apikey")]), true)
	if dead:
		return
	var r: Variant = http_result(reply)                  # 0.4.43
	if dead:
		return
	var list: Variant = r.get("activity")
	if is_hash(list):
		list = list.get("activity")
	if not is_array(list):
		http_fail("did not get a valid result (no messages in the answer of the server)")
		return
	# 0.4.33: one's own messages are not new ones - they do not count
	var saved: Variant = json_try(read_file(opt_rst)) if file_size(opt_rst) else null
	var ok: bool = is_hash(saved) and is_hash(saved.get("rst"))
	var myacc: Variant = N(O(G3(saved, "rst", "player", "accountid"), -1)) if ok else -1
	var items := []
	for x: Variant in list:
		_inbox_walk(items, x, myacc)
	var mx: Variant = 0
	var priv := 0
	for it: Dictionary in items:
		if N(it.get("scope")) == 3:
			priv += 1
		if N(it.get("id")) > N(mx):
			mx = it["id"]
	# refresh VPA64CHAT.TXT from the saved result plus the fresh messages; the
	# game files and the orders in them stay untouched
	if ok:
		saved["activity"] = list
		make_vpa64_chat_file(saved)
		nu_inbox_player(saved, rst_map_owner_to_race(saved, G3(saved, "rst", "player", "id")), "activity")   # 0.4.35
	out("activity.count=%d\n" % items.size())
	out("activity.private=%d\n" % priv)
	out("activity.maxid=%s\n" % S(mx))


func _one_line(v: Variant) -> String:
	return rs(S(v), "[\\r\\n]", " ")


func _num(v: Variant) -> int:
	return I(v) if v != null and m(S(v), "^-?\\d+(\\.\\d+)?$") else 0


func _clean20(v: Variant) -> String:
	var t := rs(S(v), "[\\r\\n,;=]", " ")
	return rs(t, "[^\\x20-\\x7e]", "?").substr(0, 20)


# the place of a hull in HULLSPEC.DAT; "" = none
func _hull_place(id: Variant) -> String:
	return S(id) if N(id) <= 105 else state_get(id)


func _print_slots(o: PerlFile, h: Dictionary) -> void:
	for k: String in sorted_num_keys(h):
		o.p(k + " = " + S(h[k]) + NL)


# "id = number,number,...,name" for every element, sorted by id
func _print_map_objects(o: PerlFile, list: Variant, fields: Array) -> void:
	if not is_array(list):
		return
	for x: Variant in sort_by(list, "id"):
		o.p(S(G(x, "id")) + " = " + join_(",", fields.map(func(f: String) -> int: return _num(G(x, f)))) + "," + _clean20(G(x, "name")) + NL)


# 0.4.10: VPA64NU.INI - everything VPA64 needs to know about a planets.nu game
# beyond the VGAP3 files: advantages, all game settings, hull numbers.
# Rewritten completely on every unpack.
func make_vpa64_nu_file(parsed_reply: Variant) -> void:
	if dead:
		return
	var rst: Variant = G(parsed_reply, "rst")
	var sett: Variant = G(rst, "settings")
	var g: Variant = G(rst, "game")
	out("Writing VPA64NU.INI...\n")
	var o := open_write("VPA64NU.INI")
	if o == null:
		out("WARNING: cannot write VPA64NU.INI: %s\n" % strerror())
		return
	var race_of := func(id: Variant) -> String: return S(rst_map_owner_to_race(parsed_reply, id))
	o.p("; planets.nu game data for VPA64 - written by c2nu.pl %s on every unpack, do not edit" % VERSION + NL)
	o.p("[GAME]" + NL)
	o.p("Id = " + S(G(g, "id")) + NL)
	o.p("Turn = " + S(G(sett, "turn")) + NL)
	o.p("Player = " + S(G2(rst, "player", "id")) + NL)
	o.p("Race = " + S(G2(rst, "player", "raceid")) + NL)
	o.p("NuIniFormat = 34" + NL)        # 0.4.31: the VPA64 Suite writes the file again when this is missing or older; GodPlanets 1.0.21: 34
	o.p("RaceHulls = " + S(G(asearch(G(rst, "races"), "id", G2(rst, "player", "raceid")), "hulls")) + NL)
	# 0.4.40: buildable hulls (rst.racehulls) - how many, how many cut off at 48 (0.4.41: 255)
	var hs := hull_slot_ids(G(rst, "racehulls"))
	o.p("HullSlots = %d" % hs[0].size() + NL)
	o.p("HullsCut = %d" % hs[1] + NL)
	o.p("Artifacts = " + str(rst["artifacts"].size() if is_array(G(rst, "artifacts")) else 0) + NL)
	o.p("Wormholes = " + str(rst["wormholes"].size() if is_array(G(rst, "wormholes")) else 0) + NL)
	# 0.4.22: 1 diplomatic planets, 2 total planets, 3 military score, 4 fixed turn,
	# 5 all planets, 6 no winner, 7 last players standing, 8 victory score
	o.p("WinCondition = " + S(N(G(g, "wincondition"))) + NL)
	o.p("MyPP = " + S(N(G2(rst, "player", "prioritypoints"))) + NL)      # 0.4.25: own priority points
	# 0.4.39: the game is over - VPA64 shows the final standings
	o.p("Status = " + S(N(G(g, "status"))) + NL)           # 3 = finished
	o.p("StatusName = " + S(G(g, "statusname")) + NL)
	if S(G(g, "winners")) != "":
		var w := split_("\\s*,\\s*", S(g["winners"])).filter(func(x: String) -> bool: return m(x, "^\\d+$") != null)
		o.p("Winners = " + join_(",", w.map(race_of)) + NL)                         # as races, like every owner VPA64 sees
	# 0.4.33: the game list of the server and the turn delivered disagree
	o.p("ServerTurn = " + S(N(G(g, "turn"))) + NL)
	if T(G(g, "turn")) and T(G(sett, "turn")) and N(g["turn"]) != N(sett["turn"]):
		out("WARNING: planets.nu delivered turn %s, but lists the game at turn %s.\n" % [S(sett["turn"]), S(g["turn"])])
		out("         The turn may be incomplete (e.g. own ships missing) - load it again later.\n")
	# 0.4.12: next host run.  planets.nu sends 'nexthost' and 'lastloadeddate'
	# (= the server's clock at the moment of this download) in server time.
	# Their difference is the time left; added to this computer's clock it
	# gives the next host run independent of time zones (NextHostUnix, seconds
	# since 1970 UTC; 0 = no fixed time, e.g. "turns when you are ready").
	var nhu := 0
	var t1: Variant = nu_parse_date(G(g, "nexthost"))
	var t0: Variant = nu_parse_date(G(g, "lastloadeddate"))
	if t1 != null and t0 != null and t1 > 946684800 and t1 < 7226582400:
		nhu = int(Time.get_unix_time_from_system()) + (t1 - t0)
	o.p("HostDays = " + _one_line(G(g, "hostdays")) + NL)
	o.p("HostTime = " + _one_line(G(g, "hosttime")) + NL)
	o.p("NextHost = " + _one_line(G(g, "nexthost")) + NL)
	o.p("LastHost = " + _one_line(G(g, "lasthostdate")) + NL)
	o.p("TimeToHost = " + _one_line(G(g, "timetohost")) + NL)
	o.p("TimeToHostShort = " + _one_line(G(g, "timetohostshort")) + NL)
	o.p("NextHostUnix = %d" % nhu + NL)
	_home_sector(o, rst, t0)

	# 0.4.25: the score board of this turn
	o.p(NL + "; race = planets, starbases, war ships, freighters, military score, its change, priority points, their change," + NL)
	o.p(";        score (inventory), its change, technological accumulator, widest reach, greatest warrior, happy beings, victory score" + NL)
	o.p("[SCORES]" + NL)
	var scores: Variant = G(rst, "scores")
	if is_array(scores):
		for sc: Variant in sort_by(scores, "ownerid"):
			if not T(G(sc, "ownerid")):
				continue
			o.p(race_of.call(sc["ownerid"]) + " = " + join_(",", ["planets", "starbases", "capitalships", "freighters",
				"militaryscore", "militarychange", "prioritypoints", "prioritypointchange",
				"inventoryscore", "inventorychange", "technologicalaccumulator", "widestreach", "greatestwarrior",
				"happybeings", "victoryscore"].map(func(k: String) -> Variant: return N(G(sc, k)))) + NL)

	# 0.4.26: who holds which victory bonus: 1 technological accumulator,
	# 2 biggest stockpile (priority points), 3 widest reach, 4 greatest warrior,
	# 5 happy beings; 0 = victory points for each bonus
	o.p(NL + "; bonus = race that holds it ; 0 = victory points for each bonus" + NL)
	o.p("[BONUSES]" + NL)
	o.p("0 = %d" % I(G(sett, "victoryscorepointsperbonus")) + NL)
	if is_array(scores):
		for sc: Variant in scores:
			if not T(G(sc, "ownerid")) or G(sc, "victorybonuses") == null:
				continue
			for b: String in split_(",", S(sc["victorybonuses"])):
				if m(b, "^\\d+$") and N(b) >= 1 and N(b) <= 5:
					o.p(str(I(b)) + " = " + race_of.call(sc["ownerid"]) + NL)

	# 0.4.26: the advantages each race can have, and what they are
	o.p(NL + "; race = numbers of the advantages this race can have" + NL)
	o.p("[RACEADV]" + NL)
	for ra: Variant in L(O(G(rst, "races"), [])):
		if is_hash(ra) and T(ra.get("id")) and S(ra.get("advantages")) != "":
			o.p(S(ra["id"]) + " = " + S(ra["advantages"]) + NL)
	o.p(NL + "; number = points|B (part of the race) or -|description" + NL)
	o.p("[ADVINFO]" + NL)
	for ad: Variant in sort_by(L(O(G(rst, "advantages"), [])), "id"):
		if not (is_hash(ad) and T(ad.get("id"))):
			continue
		var d := utf8_to_latin1(ad.get("description"))
		d = rs(d, "<[^>]*>", "")
		d = rs(d, "[\\r\\n\\t;|]+", " ")
		d = rs(d, " +", " ").trim_suffix(" ")
		o.p(S(ad["id"]) + " = " + str(I(ad.get("value"))) + "|" + ("B" if T(ad.get("isbase")) else "-") + "|" + d + NL)

	# 0.4.26: the goal ("badge") the player can reach next: the first one not
	# yet earned whose turn has not passed
	o.p(NL + "[GOAL]" + NL)
	var goal: Variant = null
	for b: Variant in L(O(G(rst, "activebadges"), [])):
		if not is_hash(b):
			continue
		if T(b.get("completed")) or N(b.get("badgetype")) != 1 or N(b.get("endturn")) < N(G(sett, "turn")):
			continue
		if goal == null or N(b.get("endturn")) < N(goal.get("endturn")) \
				or (N(b.get("endturn")) == N(goal.get("endturn")) and N(b.get("badgelevel")) < N(goal.get("badgelevel"))):
			goal = b
	if goal != null:
		o.p("Name = " + rs(utf8_to_latin1(O(goal.get("name"), "")), "[\\r\\n;]", " ") + NL)
		for k: String in ["badgelevel", "endturn", "achievement", "planets", "ships", "starbases", "military", "battleswon"]:
			var t := "level" if k == "badgelevel" else k
			o.p(t.left(1).to_upper() + t.substr(1) + " = " + str(I(goal.get(k))) + NL)

	# 0.4.22: diplomacy, as planets.nu sends it.  Levels: -1 block communications,
	# 0 none, 1 ambassador, 2 safe passage, 3 share intel, 4 full alliance.
	# 0.4.45: a race that plays more than once
	if not rst_slots(parsed_reply).is_empty():
		var nth: Dictionary = parsed_reply["_slotRace"]
		var dup := nth.keys().filter(func(k: String) -> bool: return N(nth[k][0]) != N(k))
		dup.sort_custom(func(a: String, b: String) -> bool: return N(a) < N(b))
		if not dup.is_empty():
			o.p(NL + "; number of the player in VPA64 = his race ; player id at planets.nu (only numbers that differ from the race)" + NL)
			o.p("[SLOTS]" + NL)
			for k: String in dup:
				var id := S(rst_map_race_to_owner(parsed_reply, k))
				o.p("%s = %s ; player %s" % [k, S(nth[k][0]), id] + NL)
				out("Race %s plays more than once: player %s is number %s in VPA64 (%s).\n" % [S(nth[k][0]), id, k,
					rs(rst_slot_name(parsed_reply, k, "shortname"), "^\\s+|\\s+$", "")])
		var lost: Array = parsed_reply["_slotLost"]
		if not lost.is_empty():
			out("WARNING: VPA64 has room for 11 players, %d more (id %s) cannot be told apart.\n" % [lost.size(), join_(", ", lost)])

	o.p(NL + "; race = player id, level we offer, level they offer, conflict level, relation id ; user name" + NL)
	o.p("; levels: -1 block communications, 0 none, 1 ambassador, 2 safe passage, 3 share intel, 4 full alliance" + NL)
	o.p("[RELATIONS]" + NL)
	if is_array(G(rst, "relations")):
		for r: Variant in sort_by(rst["relations"], "playertoid"):
			var to: Variant = G(r, "playertoid")
			if N(to) == N(G2(rst, "player", "id")):
				continue
			var pl: Variant = asearch(G(rst, "players"), "id", to)
			if pl == null:
				continue
			o.p(race_of.call(to) + " = " + join_(",", [S(to), N(G(r, "relationto")), N(G(r, "relationfrom")),
				N(G(r, "conflictlevel")), N(G(r, "id"))]) + " ; " + rs(S(G(pl, "username")), "[\\r\\n;]", " ") + NL)

	o.p(NL + "; number = Yes (active for you) / No ; name" + NL)
	o.p("[ADVANTAGES]" + NL)
	if is_array(G(rst, "advantages")):
		for a: Variant in sort_by(rst["advantages"], "id"):
			o.p(S(G(a, "id")) + " = " + ("Yes" if nu_adv_active(parsed_reply, G(a, "id")) else "No")
				+ " ; " + rs(S(G(a, "name")), "[\\r\\n;]", " ") + NL)

	o.p(NL + "; all game settings as planets.nu sends them (1 = yes, 0 = no)" + NL)
	o.p("[SETTINGS]" + NL)
	for k: String in sorted_keys(sett if sett != null else {}):
		var v: Variant = sett[k]
		if is_array(v) or is_hash(v) or m(k, "(?i)password"):
			continue
		o.p(k + " = " + _one_line(v) + NL)

	o.p(NL + "; hull number in VPA64 (place in HULLSPEC.DAT) = hull number at planets.nu" + NL)
	o.p("[HULLS]" + NL)
	if is_array(G(rst, "hulls")):
		_nu_file_hulls(o, rst)

	# 0.4.30: the user names of the players
	o.p(NL + "; player = user name" + NL)
	o.p("[PLAYERS]" + NL)
	if is_array(G(rst, "players")):
		for p: Variant in sort_by(rst["players"], "id"):
			var n := rs(S(G(p, "username")), "[\\r\\n;=]", " ")
			o.p(S(pl_key(parsed_reply, G(p, "id"))) + " = " + rs(n, "[^\\x20-\\x7e]", "?").substr(0, 20) + NL)

	# 0.4.15: stellar cartography for the map of VPA64 4.1.1
	o.p(NL + "; star clusters: id = x,y,radius of the core,mass,temperature,name   (radiation reaches to sqrt(mass))" + NL)
	o.p("[STARS]" + NL)
	_print_map_objects(o, G(rst, "stars"), ["x", "y", "radius", "mass", "temp"])
	o.p(NL + "; nebula circles: id = x,y,radius,intensity,gas,name" + NL)
	o.p("[NEBULAS]" + NL)
	_print_map_objects(o, G(rst, "nebulas"), ["x", "y", "radius", "intensity", "gas"])
	o.p(NL + "; black holes: id = x,y,radius of the core,width of one of the 9 bands,name" + NL)
	o.p("[BLACKHOLES]" + NL)
	_print_map_objects(o, G(rst, "blackholes"), ["x", "y", "coreradius", "bandradius"])
	o.p(NL + "; planetoids in debris disks: planet = value of 'debrisdisk' (above 1: radius of the disk around this planetoid)" + NL)
	o.p("[DEBRIS]" + NL)
	if is_array(G(rst, "planets")):
		for x: Variant in sort_by(rst["planets"].filter(func(p: Variant) -> bool: return N(G(p, "debrisdisk")) > 0), "id"):
			o.p(S(G(x, "id")) + " = " + str(_num(x["debrisdisk"])) + NL)

	# 0.4.17: wormholes and the kind of each starbase for VPA64 4.1.14
	o.p(NL + "; wormholes: id = x,y,target x,target y,stability,turn of the last scan,name   (target 0,0 = other end not known)" + NL)
	o.p("[WORMHOLES]" + NL)
	if is_array(G(rst, "wormholes")):
		_print_map_objects(o, rst["wormholes"].filter(func(x: Variant) -> bool: return is_hash(x) and x.get("id") != null),
			["x", "y", "targetx", "targety", "stability", "turn"])
	# 0.4.19: what planets.nu gives with every recorded fight, for the replay in VPA64 4.1.15
	o.p(NL + "; recorded fights, in the order of VCRx.DAT: number = left, then right:" + NL)
	o.p(";   beam kill bonus, beam charge rate, torpedo charge rate, torpedo miss percent, crew defense percent" + NL)
	o.p("[VCRS]" + NL)
	if is_array(G(rst, "vcrs")):
		var n := 0
		for vcr: Variant in rst["vcrs"]:
			n += 1
			if not is_hash(vcr):
				continue
			var v := []
			for side: String in ["left", "right"]:
				var x: Dictionary = vcr[side] if is_hash(vcr.get(side)) else {}
				v.append(_num(x["beamkillbonus"]) if x.get("beamkillbonus") != null else (3 if N(x.get("raceid")) == 5 else 1))
				v.append(O(_num(x.get("beamchargerate")), 1))
				v.append(O(_num(x.get("torpchargerate")), 1))
				v.append(_num(x["torpmisspercent"]) if S(x.get("torpmisspercent")) != "" else 35)
				v.append(_num(x.get("crewdefensepercent")))
			o.p(str(n) + " = " + join_(",", v) + NL)
	# 0.4.46: for abilities of the enemy's hull (Disruption Field)
	o.p(NL + "; recorded fights: number = planets.nu hull number left,right (0 = planet)" + NL)
	o.p("[VCRHULLS]" + NL)
	if is_array(G(rst, "vcrs")):
		var n := 0
		for vcr: Variant in rst["vcrs"]:
			n += 1
			if not is_hash(vcr):
				continue
			var h := []
			for side: String in ["left", "right"]:
				h.append(_num(vcr[side].get("hullid")) if is_hash(vcr.get(side)) else 0)
			if N(O(vcr.get("battletype"), 0)) == 1:
				h[1] = 0
			o.p(str(n) + " = " + join_(",", h) + NL)
	# 0.4.46: codes of foreign minefields, see nu_mine_codes
	o.p(NL + "; minefield = ship,its friendly code as three numbers ; code   (planets.nu granted the ship safe passage)" + NL)
	o.p("[MINECODES]" + NL)
	for x: Array in nu_mine_codes(parsed_reply):
		o.p("%s = %s," % [S(x[0]), S(x[1])] + join_(",", Array(to_bytes(x[2]))) + NL)

	# GodPlanets 1.0.4: the ship files have only 20 letters
	o.p(NL + "; ship = whole name, if it is longer than 20 letters" + NL)
	o.p("[SHIPNAMES]" + NL)
	if is_array(G(rst, "ships")):
		for x: Variant in sort_by(rst["ships"], "id"):
			var t := rs(S(G(x, "name")), "[^ -:<>-~]", "?")
			if t.length() > 20:
				o.p(S(G(x, "id")) + " = " + t.substr(0, 40) + NL)

	# GodPlanets 1.0.32: experience, it counts against ion storms; only if there is any
	var exps := ""
	for x: Variant in sort_by(L(O(G(rst, "ships"), [])), "id"):
		if is_hash(x) and I(O(x.get("experience"), 0)) > 0:
			exps += S(x["id"]) + " = " + str(I(x["experience"])) + NL
	if exps != "":
		o.p(NL + "; ship = experience" + NL + "[SHIPEXP]" + NL + exps)

	# GodPlanets 1.0.20: educator ships raise the tax value of the natives by 5 each turn, the government has steps of 20
	o.p(NL + "; planet = tax value of the natives in percent (between two levels of government, too)" + NL)
	o.p("[NATIVETAX]" + NL)
	for x: Variant in sort_by(L(O(G(rst, "planets"), [])), "id"):
		if is_hash(x) and N(O(x.get("nativetype"), 0)) > 0 and N(O(x.get("nativetaxvalue"), 0)) > 0:
			o.p(S(x["id"]) + " = " + str(I(x["nativetaxvalue"])) + NL)

	# GodPlanets 1.0.21: how old the known code of a foreign planet is (Covert Data Link)
	o.p(NL + "; foreign planet with a known friendly code = turn of this information" + NL)
	o.p("[INFOTURN]" + NL)
	for x: Variant in sort_by(L(O(G(rst, "planets"), [])), "id"):
		if is_hash(x) and N(O(x.get("ownerid"), 0)) > 0 and N(x["ownerid"]) != N(G2(rst, "player", "id")) and N(O(x.get("infoturn"), 0)) > 0 and not S(x.get("friendlycode")) in ["", "???"]:
			o.p(S(x["id"]) + " = " + str(I(x["infoturn"])) + NL)

	o.p(NL + "; starbases: planet = kind (0 normal, 1 radiation shielded, 2 mining station, 3 command center)" + NL)
	o.p("[BASETYPES]" + NL)
	if is_array(G(rst, "starbases")):
		for x: Dictionary in sort_by(rst["starbases"].filter(func(b: Variant) -> bool: return is_hash(b) and T(b.get("planetid"))), "planetid"):
			o.p(S(x["planetid"]) + " = " + str(_num(x.get("starbasetype"))) + NL)

	# 0.4.13: combat range of the torpedo types (300 unless planets.nu says otherwise)
	if is_array(G(rst, "torpedos")):
		o.p(NL + "; torpedo type = combat range" + NL)
		o.p("[TORPS]" + NL)
		for t: Variant in sort_by(rst["torpedos"], "id"):
			if N(G(t, "id")) < 1 or N(G(t, "id")) > 11:
				continue
			var r: Variant = G(t, "combatrange")
			if r == null or not m(S(r), "^\\d+$") or N(r) == 0:
				r = 300
			o.p(S(t["id"]) + " = " + S(r) + NL)
	o.close()


# The sections of VPA64NU.INI about the hulls (after the heading [HULLS])
func _nu_file_hulls(o: PerlFile, rst: Dictionary) -> void:
	var line := {}
	var flag := {}
	var spec := {}
	var stxt := {}
	for h: Variant in rst["hulls"]:
		var slot := _hull_place(G(h, "id"))
		if slot == "":
			continue
		line[slot] = G(h, "id")
		var special := S(G(h, "special"))
		var cloak := T(G(h, "cancloak"))

		# 0.4.13: hull abilities that change combat (taken from the 'special' text)
		#   G gravitonic   E elusive   S squadron   P planet immunity   I interdictor (0.4.28)
		var f := ""
		for e: Array in [["G", "(?i)\\bGravitonic\\b"], ["E", "(?i)\\bElusive\\b"], ["S", "(?i)\\bSquadron\\b"],
				["P", "(?i)\\bPlanet Immunity\\b"], ["I", "(?i)\\bInterdict"]]:        # 0.4.28: Aggregator Class Interdictor
			if m(special, e[1]):
				f += e[0]
		if f != "":
			flag[slot] = f

		# 0.4.29: the names of the abilities as a short note (VPA64 4.1.30 shows it
		# under the hull in blue): the part of 'special' before " - "
		var sp := rs(special, "[\\r\\n;=]", " ")
		sp = rs(sp, "[^\\x20-\\x7e]", "")
		var s1 := rs(sp, "^\\s+|\\s+$", "")
		if s1 != "" or cloak:
			var r := m(s1, "^(.{1,60}?)\\s+-\\s")
			var t := r.get_string(1) if r else s1
			# 0.4.31: cloaking is no 'special' text at planets.nu but a flag
			if cloak and not m(t, "\\bCloak\\b"):
				t = "Cloak" if t == "" else "Cloak, " + t
			spec[slot] = t.substr(0, 40)

		# 0.4.37: planets.nu's whole text of the abilities of each hull (VPA64 4.1.52
		# shows it with the white letter of an ability in the build screen)
		var s2 := rs(rs(sp, "\\s+", " "), "^\\s+|\\s+$", "")
		if s2 != "":
			stxt[slot] = s2.substr(0, 250)
	_print_slots(o, line)
	o.p(NL + "; hull number in VPA64 = abilities: G gravitonic, E elusive, S squadron, P planet immunity, I interdictor" + NL)
	o.p("[HULLFLAGS]" + NL)
	_print_slots(o, flag)
	o.p(NL + "; hull number in VPA64 = names of the special abilities" + NL)
	o.p("[HULLSPECIAL]" + NL)
	_print_slots(o, spec)
	o.p(NL + "; hull number in VPA64 = planets.nu's text of the special abilities" + NL)
	o.p("[HULLSPECIALTEXT]" + NL)
	_print_slots(o, stxt)

	# 0.4.40: the hulls the own race can build now (rst.racehulls, as in
	# truehull.dat, but up to 48; 0.4.41: 255) as places in HULLSPEC.DAT; the place in this
	# list is the hull slot of BDATA (build order) and maketurn
	o.p(NL + "; race = hulls the race can build now, slot 1..%d (places in HULLSPEC.DAT)" % MAX_HULLSLOTS + NL)   # 0.4.41: was 1..48
	o.p("[TRUEHULL]" + NL)
	var places: Array = hull_slot_places(rst.get("racehulls"))[0]
	if not places.is_empty():
		o.p(S(G2(rst, "player", "raceid")) + " = " + join_(",", places) + NL)

	# 0.4.30: the hulls of each race as places in HULLSPEC.DAT - VPA64 shows them with
	# Alt-B (only to look at) and, since 4.1.78, in the combat simulator (F5).
	# 0.4.42: only the hulls that can be built in this game (was: 'hulls' of the race,
	# all hulls it may have in any game); where that is not known still 'hulls'
	o.p(NL + "; race = hulls the race can build in this game (places in HULLSPEC.DAT)" + NL)
	o.p("[RACEHULLS]" + NL)
	if is_array(rst.get("races")):
		for r: Variant in sort_by(rst["races"], "id"):
			if not T(G(r, "id")) or N(r["id"]) > 12:
				continue
			var ids := race_game_hulls(rst, r)
			if ids.is_empty():
				ids = split_("\\s*,\\s*", S(G(r, "hulls")))
			var l := []
			for id: Variant in ids:
				if not m(S(id), "^\\d+$"):
					continue
				var slot := _hull_place(id)
				if slot != "" and not l.has(slot):
					l.append(slot)
			if not l.is_empty():
				o.p(S(r["id"]) + " = " + join_(",", l) + NL)


### Open VPA-Inifile
func state_vpa(file: String, key: String, val: Variant) -> void:
	var found := false
	var host := false

	# Copy existing file, updating it
	var o := open_write(file + ".new", true)
	if o == null:
		die_("ERROR: cannot create new state file %s.c2u: %s\n" % [file, strerror()])
		return
	var h := open_read(file + ".ini", true)
	if h:
		while true:
			var l: Variant = h.line()
			if l == null:
				break
			var s := rs(l, "[\\r\\n]*$", "", false)
			var r := m(s, "^(.*?)\\s+=\\s+(.*)")
			if m(s, "^ *#") or m(s, "^ *$"):						# Kommentar oder Leerzeile
				o.p(s + "\n")
			elif r and key == r.get_string(1):
				o.p(key + " = " + state_quote(val) + "\n")
				found = true
			else:
				o.p(s + "\n")
			if s == "[HOST]":
				host = true

	# Print missing keys
	if not host and file == "VPA64ADDON":
		o.p("[HOST]\n")
	if not found:
		o.p(key + " = " + state_quote(val) + "\n")
	o.close()

	# Rename files
	unlink(file + ".bak")
	rename_(file + ".ini", file + ".bak")
	if not rename_(file + ".new", file + ".ini"):
		out("WARNING: cannot rename new state file: %s\n" % strerror())
