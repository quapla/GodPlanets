# c2nu_maketurn.gd - command maketurn, runhost, ready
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
extends "res://c2nu/c2nu_unpack.gd"

const PACKAGE_SIZE := 15500        ## characters of orders in one request, as in the planets.nu client
const SAVE_LIMIT := 120            ## seconds to wait for the answer to one package
const BLOCK_LIMIT := 45            ## 1.0.49: seconds to wait for the answer to all orders in one request
const SENT_FILE := "c2sent.txt"

######################################################################
#
#  Maketurn
#
######################################################################

func do_make_turn() -> void:
	# 0.4.43: if anything goes wrong below, no older turn file is left to upload
	unlink(opt_trn)

	# Load old state
	out("Reading result...\n")
	var parsed_reply: Variant = json_parse(read_file(opt_rst))
	if dead:
		return
	state_check_reply(parsed_reply)
	if dead:
		return
	var player: Variant = G3(parsed_reply, "rst", "player", "id")
	var race := S(rst_map_owner_to_race(parsed_reply, player))

	# Load data
	var p_ships := mkt_load_ships(race)
	var p_planets := mkt_load_planets(race)
	var p_bases := mkt_load_bases(race)
	if dead:
		return

	# 1.0.28: like the planets.nu client: only what changed, and in small packages.
	# Everything in one block (as before) grows with the empire; the server gave no
	# answer to it any more in a large game.
	# "Changed" = different from what the fetched turn itself gives, or from what was
	# sent for the same object since then (c2sent.txt).
	var items := mkt_items(parsed_reply, race, p_ships, p_planets, p_bases)
	if dead:
		return
	var known := mkt_base_texts(parsed_reply, race)
	known.merge(mkt_load_sent(), true)
	var p_turn := []
	for part: Array in mkt_packages(items, known):
		p_turn.append({"type": "commands", "data": part})
	# 0.4.24: diplomacy goes to the server apart from the orders, one request
	# for each relation - the way the planets.nu client saves it.  If the
	# server refuses it, the orders are in all the same.
	for x: String in mkt_pack_relations(parsed_reply):
		p_turn.append({"type": "commands", "what": "diplomacy", "data": [x]})
	if dead:
		return

	# Save turn
	out("Making %s...\n" % opt_trn)
	var f := _open_or_die(opt_trn, true)
	if f:
		json_dump(f, p_turn, "")
		f.close()


# 1.0.28: all orders as [{"name": "Ship12", "place": "P45", "text": "Ship12=..."}]; place = own planet, else x-y
func mkt_items(parsed_reply: Variant, base_race: String, p_ships: Array, p_planets: Array, p_bases: Array) -> Array:
	mkt_load_base11(base_race, p_bases, parsed_reply)    # 0.4.14
	mkt_complete_planets(parsed_reply, p_planets)
	mkt_complete_flows(parsed_reply, p_ships, p_planets, p_bases)
	var rst: Variant = G(parsed_reply, "rst")
	var at := {}
	for p: Dictionary in p_planets:
		at["%s-%s" % [S(p["x"]), S(p["y"])]] = "P" + S(p["id"])
	var result := []
	for p: Dictionary in p_planets:
		result.append(_mkt_item("P" + S(p["id"]), mkt_pack_planet(parsed_reply, p)))
	for s: Dictionary in p_ships:
		var xy := "%s-%s" % [S(s["x"]), S(s["y"])]
		result.append(_mkt_item(at.get(xy, xy), mkt_pack_ship(parsed_reply, s)))
	for b: Dictionary in p_bases:
		result.append(_mkt_item("P" + S(b["id"]), mkt_pack_base(parsed_reply, b)))
	var place_of := {}
	for b: Variant in L(G(rst, "starbases")):
		place_of[S(G(b, "id"))] = "P" + S(G(b, "planetid"))
	for t: String in mkt_pack_stocks(parsed_reply, p_bases):
		var r := m(t, "StarbaseId:::(\\d+)")
		result.append(_mkt_item(place_of.get(r.get_string(1) if r else "", "?"), t))
	return result


func _mkt_item(place: String, text: String) -> Dictionary:
	return {"name": text.get_slice("=", 0), "place": place, "text": text}


# 1.0.28: name -> text of every order as the fetched turn itself gives it: the files of
# unpack, made again in memory.  (The .dis files are the beginning of the turn, not this.)
func mkt_base_texts(parsed_reply: Variant, race: String) -> Dictionary:
	var player: Variant = G3(parsed_reply, "rst", "player", "id")
	var old_quiet := quiet
	var b11 := g_base11
	var h48 := g_hull48
	quiet = true
	g_base11 = {}
	var control := replicate(2499, 0)
	var adjust := {}
	var fb: PackedByteArray = unp_pack_bases(parsed_reply, player, control, adjust)[0]
	var fp: PackedByteArray = unp_pack_planets(parsed_reply, player, control, adjust)[0]
	var fs: PackedByteArray = unp_pack_ships(parsed_reply, player, control, adjust)[0]
	var result := {}
	for x: Dictionary in mkt_items(parsed_reply, "", mkt_load_ships(race, fs), mkt_load_planets(race, fp), mkt_load_bases(race, fb)):
		result[x["name"]] = x["text"]
	g_base11 = b11
	g_hull48 = h48
	quiet = old_quiet
	return result


# 1.0.28: the changed orders in packages.  As in the planets.nu client: with a ship or
# the stock of a base goes its planet, with a planet its base; what is at one place
# stays in one package.
func mkt_packages(items: Array, known: Dictionary) -> Array:
	var send := {}                 # places where something changed
	for x: Dictionary in items:
		if x["text"] != known.get(x["name"]):
			send[x["place"]] = true
	var groups := {}
	var count := 0
	for x: Dictionary in items:
		var changed: bool = x["text"] != known.get(x["name"])
		count += 1 if changed else 0
		if changed or (send.has(x["place"]) and m(x["name"], "^(Planet|Starbase)\\d")):
			if not groups.has(x["place"]):
				groups[x["place"]] = []
			groups[x["place"]].append(x["text"])
	out("%d of %d orders changed.\n" % [count, items.size()])
	var result := []
	var now := []
	var size := 0
	for k: String in groups:
		var n := 0
		for t: String in groups[k]:
			n += t.length() + 1
		if size > 0 and size + n > PACKAGE_SIZE:
			result.append(now)
			now = []
			size = 0
		now.append_array(groups[k])
		size += n
	if size > 0:
		result.append(now)
	return result


# 1.0.28: c2sent.txt: what was sent since the turn was fetched ("?" = sent, but no answer).  It
# belongs to one c2rst.txt; there are no keys in it.
func mkt_load_sent() -> Dictionary:
	if not file_exists(SENT_FILE):
		return {}
	var d: Variant = json_try(read_file(SENT_FILE))
	return d["items"] if is_hash(d) and S(d.get("rst")) == _rst_sum() and is_hash(d.get("items")) else {}


func mkt_save_sent(items: Dictionary) -> void:
	var f := open_write(SENT_FILE, true)
	if f:
		json_dump(f, {"rst": _rst_sum(), "items": items}, "")
		f.close()


func _rst_sum() -> String:
	return FileAccess.get_md5(path_of(opt_rst))


func do_upload_turn() -> void:
	if dead:
		return
	# Load the turn file
	out("Loading turn file...\n")
	var p_turn: Variant = json_parse(read_file(opt_trn))
	if dead:
		return
	var parts := L(p_turn).filter(func(x: Variant) -> bool: return S(G(x, "type")) == "commands" and S(G(x, "what")) != "diplomacy").size()
	var part := 0
	var told := false
	var whole := parts > 1 and _mkt_upload_block(p_turn)      # 1.0.49

	# Process it
	for cmd: Variant in L(p_turn):
		if dead:
			return
		if whole and S(G(cmd, "type")) == "commands" and S(G(cmd, "what")) != "diplomacy":
			continue
		# 1.0.28: the orders in packages, one line for all when they are in
		if S(G(cmd, "type")) == "commands" and S(G(cmd, "what")) != "diplomacy" and not g_upload_failed:
			part += 1
			mkt_upload_package(cmd, part, parts)
			continue
		if not told and not g_upload_failed:
			told = true
			_mkt_told(parts)
		if S(G(cmd, "type")) == "commands":
			if g_upload_failed:            # 0.4.24: no diplomacy when the orders failed
				break
			mkt_upload_one_command(cmd)
		else:
			die_("ERROR: turn file contains invalid section '%s'\n" % S(G(cmd, "type")))
	if not told and not dead and not g_upload_failed:
		_mkt_told(parts)


# 1.0.49: first all in one request, as up to 1.0.27: much faster than one connection for each package.  If the server does not answer
# or refuses it, the packages go as before.  The orders are states, not steps: to send one twice does no harm.
func _mkt_upload_block(p_turn: Variant) -> bool:
	var data := []
	for cmd: Variant in L(p_turn):
		if S(G(cmd, "type")) == "commands" and S(G(cmd, "what")) != "diplomacy":
			data.append_array(L(cmd.get("data")))
	var names := data.map(func(t: String) -> String: return t.get_slice("=", 0))
	out("All %d orders in one block\n" % data.size())
	var sent := mkt_load_sent()
	for n: String in names:
		sent[n] = "?"
	mkt_save_sent(sent)
	var limit := read_limit
	read_limit = BLOCK_LIMIT
	var reply: Dictionary = http_try("POST /game/save HTTP/1.0\n", _mkt_query(data))
	read_limit = limit
	if dead:
		return false
	if T(G(reply, "success")):
		for i in names.size():
			sent[names[i]] = data[i]
		mkt_save_sent(sent)
		return true
	g_net_error = null
	out("No success with one block (%s), now in packages.\n" % S(G(reply, "error")))
	return false


func _mkt_told(parts: int) -> void:
	out("++ Upload succeeded ++\n" if parts else "++ Nothing changed, nothing to upload ++\n")


# 1.0.28: one package.  What it holds counts as unknown until the server has said yes.
func mkt_upload_package(cmd: Dictionary, part: int, parts: int) -> void:
	var data := L(cmd.get("data"))
	var names := data.map(func(t: String) -> String: return t.get_slice("=", 0))
	out("Package %d of %d: %s\n" % [part, parts, ", ".join(names)])
	var sent := mkt_load_sent()
	for n: String in names:
		sent[n] = "?"
	mkt_save_sent(sent)
	mkt_upload_one_command(cmd)
	if dead or g_upload_failed:
		return
	for i in names.size():
		sent[names[i]] = data[i]
	mkt_save_sent(sent)


func _mkt_query(p_commands: Array) -> String:
	return join_("&", [http_build_query(["gameid", state_get("gameid"),
			"playerid", state_get("playerid"),
			"turn", state_get("turn"),
			"version", "3.02",
			"savekey", state_get("savekey"),
			"apikey", state_get("apikey"),
			"saveindex", "2"])]
		+ p_commands
		+ [http_build_query(["keycount", 8 + p_commands.size()])])


func mkt_upload_one_command(cmd: Dictionary) -> void:
	var p_commands := L(cmd.get("data"))

	var query := _mkt_query(p_commands)

	var dip := S(cmd.get("what")) == "diplomacy"
	var what := "Upload"
	if dip:
		var r := m(S(aget(p_commands, 0)), "^(\\w+)=")
		what = "Diplomacy (" + (r.get_string(1) if r else "?") + ")"
	# 0.4.43: when only the diplomacy fails, the orders are in all the same
	var limit := read_limit
	read_limit = maxi(limit, SAVE_LIMIT)
	var parsed_reply: Variant = http_try("POST /game/save HTTP/1.0\n", query) if dip \
			else http_parse(http_call("POST /game/save HTTP/1.0\n", query))
	read_limit = limit
	if dead:
		return
	if T(G(parsed_reply, "success")):
		if dip:
			out("++ " + what + " succeeded ++\n")
		return
	out("++ " + what + " failed ++\n")
	_print_answer(parsed_reply)
	if dip:
		out("The orders are uploaded; only this diplomacy change was refused.\n")
		out("Set it in the planets.nu web client instead.\n")
	else:
		g_upload_failed = true
		err("ERROR: " + http_error_text(parsed_reply) + "\n")       # 0.4.43


func _print_answer(parsed_reply: Variant) -> void:
	out("Server answer:\n")
	if not is_hash(parsed_reply):
		G(parsed_reply, "")
		return
	for k: String in sorted_keys(parsed_reply):
		out(sprintf("%-20s %s\n", [k, parsed_reply[k]]))


# 0.4.23: diplomacy.  VPA64 (Alt-D) writes the levels the player chose into
# VPA64DIP.INI: "Turn = n" and "race = level" (-1 block communications, 0 none,
# 1 ambassador, 2 safe passage, 3 share intel, 4 full alliance).  Like the
# planets.nu client, only relations that differ from the host's are sent.
func mkt_pack_relations(parsed_reply: Variant) -> Array:
	var rst: Variant = G(parsed_reply, "rst")
	var result := []
	if not is_array(G(rst, "relations")):
		return result
	var h := open_read("VPA64DIP.INI", true)
	if h == null:
		return result
	var turn: Variant = -1
	var want := {}
	while true:
		var l: Variant = h.line()
		if l == null:
			break
		var s := rs(l, "[\\r\\n]+$", "", false)
		if m(s, "^\\s*[;\\[]"):
			continue
		var r := m(s, "(?i)^\\s*turn\\s*=\\s*(\\d+)")
		if r:
			turn = r.get_string(1)
			continue
		r = m(s, "^\\s*(\\d+)\\s*=\\s*(-?\\d+)")
		if r:
			want[r.get_string(1)] = r.get_string(2)
	if N(turn) != N(G2(rst, "settings", "turn")):
		if not want.is_empty():
			out("VPA64DIP.INI is from turn %s, not sent.\n" % S(turn))
		return result
	for r: Variant in rst["relations"]:
		if N(G(r, "playertoid")) == N(G2(rst, "player", "id")):
			continue
		var race := S(rst_map_owner_to_race(parsed_reply, G(r, "playertoid")))
		if not want.has(race):
			continue
		var lvl: String = want[race]
		if N(lvl) < -1 or N(lvl) > 4 or N(lvl) == N(G(r, "relationto")):
			continue
		out("Diplomacy: player %s (race %s): level %s -> %s\n" % [S(G(r, "playertoid")), race, S(O(G(r, "relationto"), 0)), lvl])
		result.append(mkt_pack("Relation" + S(G(r, "id")), [
			"Id", G(r, "id"),
			"RelationTo", lvl,
			"Color", S(G(r, "color"))]))
	return result


func mkt_pack_stocks(parsed_reply: Variant, b: Array) -> Array:
	var rst: Variant = G(parsed_reply, "rst")
	var th: Variant = G(rst, "racehulls")

	# Copy stocks
	var stocks := []
	var last_stock_id: Variant = 0
	for x: Variant in L(G(rst, "stock")):
		var c := {}
		for k: String in ["amount", "builtamount", "id", "starbaseid", "stockid", "stocktype"]:
			c[k] = G(x, k)
		stocks.append(c)
		if N(c["id"]) >= N(last_stock_id):
			last_stock_id = c["id"]
	var last := [N(last_stock_id)]      # [0] = the last id (a reference in the original)

	# Populate and update stocks
	for bb: Dictionary in b:
		var oid: Variant = G(asearch(G(rst, "starbases"), "planetid", bb["id"]), "id")

		# Hulls
		for slot in range(1, LR(th).size() + 1):
			if slot > MAX_HULLSLOTS:                 # 0.4.40: VPA64 knows 48 places (0.4.41: 255)
				break
			if bb.get("hull%d" % slot) == null:           # 0.4.40: place not in the files - stock stays
				continue
			mkt_update_stock(oid, 1, th[slot - 1], stocks, last, bb["hull%d" % slot])

		# Engines
		for slot in range(1, 10):
			mkt_update_stock(oid, 2, slot, stocks, last, bb.get("engine%d" % slot))

		# Beams
		for slot in range(1, 11):
			mkt_update_stock(oid, 3, slot, stocks, last, bb.get("beam%d" % slot))

		# Torpedo Launchers
		for slot in range(1, 12):     # 0.4.14: 11 = Quantum
			mkt_update_stock(oid, 4, slot, stocks, last, bb.get("tube%d" % slot))

		# Torpedoes. Since these can be moved, the "built" values have been precomputed
		# in the "flows" step. So we just update the stocks.
		for slot in range(1, 12):     # 0.4.14
			var amount: Variant = bb.get("torp%d" % slot)
			var built: Variant = bb.get("torp%dBuilt" % slot)
			var stock: Variant = mkt_find_stock(oid, 5, slot, stocks)
			if stock != null:
				stock["amount"] = amount
				stock["builtamount"] = built
			elif T(built):
				last[0] += 1
				stocks.append({"amount": amount, "starbaseid": oid, "builtamount": built,
					"id": last[0], "stockid": slot, "stocktype": 5})

	if last[0] != N(last_stock_id):
		out("Created %s stocks.\n" % S(last[0] - N(last_stock_id)))
		out("++ You should fetch your RST anew after uploading this turn. ++\n")

	# Serialize them
	var result := []
	for x: Dictionary in stocks:
		result.append(mkt_pack("Stock" + S(x["id"]), [
			"Id", x["id"],
			"StarbaseId", x["starbaseid"],
			"StockType", x["stocktype"],
			"StockId", x["stockid"],
			"Amount", x["amount"],
			"BuiltAmount", x["builtamount"]]))
	return result


func mkt_update_stock(base_id: Variant, stock_type: int, stock_id: Variant, p_stocks: Array, last: Array, amount: Variant) -> void:
	var stock: Variant = mkt_find_stock(base_id, stock_type, stock_id, p_stocks)
	if stock != null:
		# Update existing stock
		hadd(stock, "builtamount", N(amount) - N(stock["amount"]))
		stock["amount"] = amount
	elif T(amount):
		# Make new stock
		last[0] += 1
		p_stocks.append({"amount": amount, "starbaseid": base_id, "builtamount": amount,
			"id": last[0], "stockid": stock_id, "stocktype": stock_type})


func mkt_find_stock(base_id: Variant, stock_type: int, stock_id: Variant, p_stocks: Array) -> Variant:
	var b: Variant = N(base_id)
	var i: Variant = N(stock_id)
	for x: Dictionary in p_stocks:
		if N(x["starbaseid"]) == b and N(x["stocktype"]) == stock_type and N(x["stockid"]) == i:
			return x
	return null


func mkt_pack_base(parsed_reply: Variant, b: Dictionary) -> String:
	if dead:
		return ""
	var ob: Variant = asearch(G2(parsed_reply, "rst", "starbases"), "planetid", b["id"])
	if ob == null:                                       # 0.4.43
		die_("ERROR: starbase %s is not in %s; fetch the turn again. No turn file written.\n" % [S(b["id"]), opt_rst])
		return ""
	var build: Array
	if T(b["buildshiptype"]):
		var th := LR(G2(parsed_reply, "rst", "racehulls"))
		if b["buildshiptype"] <= th.size() and b["buildshiptype"] <= MAX_HULLSLOTS:   # 0.4.40: slots 21..48 too (0.4.41: 21..255)
			build = ["BuildHullId", th[b["buildshiptype"] - 1],
				"BuildEngineId", b["buildengineid"],
				"BuildBeamId", b["buildbeamid"],
				"BuildTorpedoId", b["buildtorpedoid"],
				"BuildBeamCount", b["buildbeamcount"],
				"BuildTorpCount", b["buildtorpcount"],
				"IsBuilding", "true"]
		else:
			die_("ERROR: starbase %s: Attempt to build an impossible ship\n" % S(b["id"]))
			return ""
	else:
		build = ["BuildHullId", 0,
			"BuildEngineId", 0,
			"BuildBeamId", 0,
			"BuildTorpedoId", 0,
			"BuildBeamCount", 0,
			"BuildTorpCount", 0,
			"IsBuilding", "false"]

	# value now - value in the result + what the result says was added already
	var diff := func(k: String, built: String) -> Variant: return b[k] - N(G(ob, k)) + N(G(ob, built))
	return mkt_pack("Starbase" + S(G(ob, "id")), [
		"Id", G(ob, "id"),
		"Fighters", b["fighters"],
		"Defense", b["defense"],
		"BuiltFighters", b.get("fightersBuilt"),
		"BuiltDefense", diff.call("defense", "builtdefense"),
		"HullTechLevel", b["hulltechlevel"],
		"EngineTechLevel", b["enginetechlevel"],
		"BeamTechLevel", b["beamtechlevel"],
		"TorpTechLevel", b["torptechlevel"],
		"HullTechUp", diff.call("hulltechlevel", "hulltechup"),
		"EngineTechUp", diff.call("enginetechlevel", "enginetechup"),
		"BeamTechUp", diff.call("beamtechlevel", "beamtechup"),
		"TorpTechUp", diff.call("torptechlevel", "torptechup"),
		"Mission", b["mission"]]
		# 0.4.44: target of "send fighters" (12); newly set it goes to all receivers, as in the client
		+ mkt_optional(ob, ["Mission1Target", 0 if b["mission"] == 12 and N(G(ob, "mission")) != 12 else G(ob, "mission1target")])
		+ ["ShipMission", b["yardshipaction"],
		"TargetShipId", b["yardshipid"]]
		+ build
		+ ["ReadyStatus", G(ob, "readystatus")])


func mkt_pack_planet(parsed_reply: Variant, p: Dictionary) -> String:
	if dead:
		return ""
	var op: Variant = asearch(G2(parsed_reply, "rst", "planets"), "id", p["id"])
	if op == null:                                       # 0.4.43
		die_("ERROR: planet %s is not in %s; fetch the turn again. No turn file written.\n" % [S(p["id"]), opt_rst])
		return ""
	var diff := func(k: String) -> Variant: return p[k] - N(G(op, k)) + N(G(op, "built" + k))
	return mkt_pack("Planet" + S(p["id"]), [
		"Id", p["id"],
		"FriendlyCode", p["fcode"],
		"Mines", p["mines"],
		"Factories", p["factories"],
		"Defense", p["defense"],
		"TargetMines", G(op, "targetmines"),
		"TargetFactories", G(op, "targetfactories"),
		"TargetDefense", G(op, "targetdefense"),
		"BuiltMines", diff.call("mines"),
		"BuiltFactories", diff.call("factories"),
		"BuiltDefense", diff.call("defense"),
		"MegaCredits", p["money"],
		"Supplies", p["supplies"],
		"SuppliesSold", p["suppliesSold"],
		"Neutronium", p["neutronium"],
		"Molybdenum", p["molybdenum"],
		"Duranium", p["duranium"],
		"Tritanium", p["tritanium"],
		"Clans", p["clans"],
		"ColonistTaxRate", p["colonisttaxrate"],
		"NativeTaxRate", p["nativetaxrate"],
		"BuildingStarbase", "true" if T(p["buildbase"]) else "false",
		"NativeHappyChange", G(op, "nativehappychange"),  # let's hope the host calculates this anew.
		"ColHappyChange", G(op, "colhappychange"),
		"ColChange", G(op, "colchange"),
		"ReadyStatus", G(op, "readystatus")]
		# 0.4.44: the planets.nu client sends these with every planet of every race;
		# VPA64 cannot change them, so they go back as they came
		+ mkt_optional(op, ["PodHullId", G(op, "podhullid"),
			"PodCargo", G(op, "podcargo"),
			"PodSpeed", G(op, "podspeed"),
			"NativeClans", G(op, "nativeclans"),
			"TargetX", G(op, "targetx"),
			"TargetY", G(op, "targety"),
			"DevelopmentLevel", G(op, "developmentlevel")]))


# 0.4.44: fields of the planets.nu client which VPA64 does not know (name, value).
# One that is missing (or null) in the loaded turn is left out, as before 0.4.44.
func mkt_optional(orig: Variant, kv: Array) -> Array:
	var result := []
	for i in range(0, kv.size(), 2):
		if G(orig, S(kv[i]).to_lower()) != null and kv[i + 1] != null:
			result.append_array([kv[i], kv[i + 1]])
	return result


# VPA64NAM<player>.INI: "turn = n", then "ship = whole name"
func mkt_own_name(parsed_reply: Variant, id: String) -> String:
	var f := "VPA64NAM%s.INI" % S(rst_map_owner_to_race(parsed_reply, G3(parsed_reply, "rst", "player", "id")))
	var e: int = errno
	var there := file_exists(f)
	errno = e
	if not there:
		return ""
	var turn := -1
	for l: String in read_file(f).split("\n"):
		var q := l.find(" = ")
		if q < 0:
			continue
		var value := l.substr(q + 3).trim_suffix("\r")
		if l.substr(0, q) == "turn":
			turn = value.to_int()
		elif l.substr(0, q) == id and turn == I(G3(parsed_reply, "rst", "settings", "turn")):
			return value
	return ""


func mkt_pack_ship(parsed_reply: Variant, s: Dictionary) -> String:
	if dead:
		return ""
	var os: Variant = asearch(G2(parsed_reply, "rst", "ships"), "id", s["id"])
	var id := S(s["id"])
	if os == null:                                       # 0.4.43
		die_("ERROR: ship %s is not in %s; fetch the turn again. No turn file written.\n" % [id, opt_rst])
		return ""

	# Name: Nu allows names >20 chars, so try to keep the original name
	var name: Variant = s["name"]
	if (S(name) + " ".repeat(20)).substr(0, 20) == S(G(os, "name")).substr(0, 20):
		name = G(os, "name")
	# 1.0.32: renamed in VPA64 with N, up to 30 letters
	var own := mkt_own_name(parsed_reply, id)
	if own != "" and own.substr(0, 20).strip_edges(false, true) == S(s["name"]).strip_edges(false, true):
		name = own
	if S(name).strip_edges() == "":                      # 1.0.52: no name (ShipNames = Clear)
		name = ""

	# Mission: undo remapping
	# Adddition for new VPA V3.81 client (30th Anniversary)
	# Mission 6=tow No Cash Transfer in VPA uses Original!
	var tmc: Variant = 0
	var mis: int = s["mission"] - 1
	var hack900 := mis >= 900
	var towid_orig: Variant = s["towid"]
	if hack900:
		mis -= 900
		if mis == 6:
			tmc = G(os, "transfermegacredits") #get cash original transfer fom NU-rst
			out("WARNING VPA 3.81 feature: Ship: %s transfer megacredits: %s from NU-rst (Tow Mission)\n" % [id, S(tmc)])
		else:
			tmc = s["towid"] #get cash from Extended Mission
			s["towid"] = 0    #nescessary?
			out("VPA 3.81 feature: Ship: %s MC: %s unload MC: %s to %s by extended mission %d\n" % [id, S(s["money"]), S(tmc), "ship " + S(s["transferid"]) if not T(s["unloadid"]) and T(s["transferid"]) else S(s["unloadid"]), mis])

	var t1: Variant = s["intid"] if mis == 7 else (s["towid"] if mis == 6 else 0)
	var t2: Variant = 0
	# VPA64 4.0a8: missions from 15 up carry both targets (I -> Mission1Target, T -> Mission2Target).
	# With the megacredit transfer (+900) the T slot holds the amount; then the
	# second target of an unchanged mission is taken from the Nu data.
	if mis >= 15:
		t1 = s["intid"]
		if not hack900:
			t2 = towid_orig
		elif mis == N(G(os, "mission")):
			t2 = O(G(os, "mission2target"), 0)

	# Transfer
	var x: Array
	var tma: Variant = G(os, "transferammo")   # Restore original Transfer-Ammo

	# 0.4.43: a transfer to another ship.  VPA64 has no megacredits in it; those
	# set in the planets.nu client come as mission+900 with the amount in towid
	# (see unp_pack_ships) and the target ship in transferid.  They go back as what
	# they were, a transfer to that ship - before, they were jettisoned.
	var to_ship: Variant = 0               # target ship, 0 = no transfer to a ship
	var ship_mc: Variant = 0
	var dtmc := T(G3(parsed_reply, "rst", "settings", "directtransfermc"))
	if not mkt_ship_has_transfer(s, "unload") and not T(s["unloadid"]):
		var orig_to_ship: Variant = G(os, "transfertargetid") if N(G(os, "transfertargettype")) == 2 else 0
		var orig_mc: Variant = O(G(os, "transfermegacredits"), 0)
		if hack900 and N(tmc) > 0:
			if T(s["transferid"]):
				to_ship = s["transferid"]
			elif T(orig_to_ship) and N(tmc) == N(orig_mc):
				to_ship = orig_to_ship     # the other cargo was taken back in VPA64, the megacredits not
			if T(to_ship):
				ship_mc = tmc
		else:
			if mkt_ship_has_transfer(s, "transfer"):
				to_ship = s["transferid"]
			if T(orig_to_ship) and s["transferid"] == N(orig_to_ship):
				# Not visible in VPA64: the original value.  But if it was visible
				# (+900) and is not there any more, it was taken back on board.
				var visible: bool = dtmc and N(G(os, "mission")) != 6      # 0.4.46: without and mis != 6 (VPA64 allows Tow only with the megacredits back on board)
				if not visible:
					ship_mc = orig_mc
				if N(ship_mc) > 0 or N(tma) > 0:
					to_ship = orig_to_ship

	# 0.4.44: megacredits for a planet (or jettisoned) set in the planets.nu client
	# which VPA64 cannot show: with a tow mission the T slot holds the towed ship, so
	# there is no mission+900 (see unp_pack_ships).  The ship's money is already without
	# them.  They stay in the order, or go back on board if the order went elsewhere -
	# before, they went out as 0.
	var unload_id: Variant = s["unloadid"]
	var back_mc: Variant = 0
	var orig_type: Variant = N(G(os, "transfertargettype"))
	if (orig_type == 1 or orig_type == 3) and N(G(os, "transfermegacredits")) > 0 \
			and (N(G(os, "mission")) == 6 or not dtmc) and not (hack900 and mis == 6):
		var orig_mc: Variant = G(os, "transfermegacredits")
		var orig_id: Variant = G(os, "transfertargetid") if orig_type == 1 else 0
		var unload: bool = mkt_ship_has_transfer(s, "unload") or N(tmc) > 0
		# new transfer to a ship made in VPA64, nothing else for the planet: it replaces the old order
		if not unload and mkt_ship_has_transfer(s, "transfer"):
			to_ship = s["transferid"]
		if T(to_ship) or (unload and N(unload_id) != N(orig_id)):
			back_mc = orig_mc
			out("WARNING: Ship %s: %s megacredits set for transfer in the web client stay on board, the transfer has a new target\n" % [id, S(orig_mc)])
		else:
			tmc = N(tmc) + N(orig_mc)
			unload_id = orig_id
			out("Ship %s: %s megacredits set for transfer in the web client are kept\n" % [id, S(orig_mc)])

	if not T(to_ship) and (mkt_ship_has_transfer(s, "unload") or N(tmc) > 0):
		if mkt_ship_has_transfer(s, "transfer"):
			out("WARNING: ship %s has unload and transfer order at the same time, transfer was ignored\n" % id)
		x = ["TransferNeutronium", s["unloadneutronium"],
			"TransferDuranium", s["unloadduranium"],
			"TransferTritanium", s["unloadtritanium"],
			"TransferMolybdenum", s["unloadmolybdenum"],
			"TransferMegaCredits", tmc,
			"TransferSupplies", s["unloadsupplies"],
			"TransferClans", s["unloadclans"],
			"TransferAmmo", tma,
			"TransferTargetId", unload_id,
			"TransferTargetType", 3 if N(unload_id) == 0 else 1]
	elif T(to_ship):
		x = ["TransferNeutronium", s["transferneutronium"],
			"TransferDuranium", s["transferduranium"],
			"TransferTritanium", s["transfertritanium"],
			"TransferMolybdenum", s["transfermolybdenum"],
			"TransferMegaCredits", ship_mc,
			"TransferSupplies", s["transfersupplies"],
			"TransferClans", s["transferclans"],
			"TransferAmmo", tma,
			"TransferTargetId", to_ship,
			"TransferTargetType", 2]
	else:
		x = ["TransferNeutronium", 0,
			"TransferDuranium", 0,
			"TransferTritanium", 0,
			"TransferMolybdenum", 0,
			"TransferMegaCredits", 0,
			"TransferSupplies", 0,
			"TransferClans", 0,
			"TransferAmmo", 0,
			"TransferTargetId", 0,
			"TransferTargetType", 0]

	var enemy: Variant = 0
	if T(s["enemy"]):
		var enemy_id: Variant = rst_map_race_to_owner(parsed_reply, s["enemy"])         # 0.4.45
		if enemy_id == null:
			out("WARNING: ship %s has a Primary Enemy which is not in the game; ignored.\n" % id)
		else:
			enemy = enemy_id

	# Money adjustment
	if N(G(os, "megacredits")) >= 65536:
		out("WARNING VPA handles max 65K cash: Ship: %s has %s megacredits. Uses NU ammount.\n" % [id, S(G(os, "megacredits"))])
		s["money"] = G(os, "megacredits")
	s["money"] = N(s["money"]) + N(back_mc)              # 0.4.44

	return mkt_pack("Ship" + id, [
		"Id", s["id"],
		"Name", name,
		"Neutronium", s["neutronium"],
		"Duranium", s["duranium"],
		"Tritanium", s["tritanium"],
		"Molybdenum", s["molybdenum"],
		"MegaCredits", s["money"],
		"Supplies", s["supplies"],
		"Clans", s["clans"],
		"Ammo", s["ammo"]]
		+ x
		+ ["TargetX", (s["x"] + s["dx"]) & 65535,
		"TargetY", (s["y"] + s["dy"]) & 65535,
		"FriendlyCode", s["fcode"],
		"Warp", s["warp"],
		"Mission", mis,
		"Mission1Target", t1,
		"Mission2Target", t2]
		# 0.4.44: PodHullId is also the full id of a chunnel target above 999; the
		# server uses it only if its last 3 digits are the friendly code
		+ mkt_optional(os, ["PodHullId", G(os, "podhullid"), "PodCargo", G(os, "podcargo")])
		+ ["Enemy", enemy,
		"Waypoints", "",
		"ReadyStatus", G(os, "readystatus")])


# Complete flows: create suppliesSold (planet), torpXBuilt, fightersBuilt (base)
func mkt_complete_flows(parsed_reply: Variant, p_ships: Array, p_planets: Array, p_bases: Array) -> void:
	var rst: Variant = G(parsed_reply, "rst")
	for p: Dictionary in p_planets:
		# No Supplies Changes....
		# Planet: supplies
		var op: Variant = asearch(G(rst, "planets"), "id", p["id"])
		var sold: Variant = N(G(op, "supplies")) - p["supplies"] + N(G(op, "suppliessold"))

		# Structures - No Change with NOSUPPLIES
		if not T(G2(rst, "settings", "nosupplies")):
			for k: String in ["mines", "factories", "defense"]:
				sold -= p[k] - N(G(op, k))

		# Ship supplies
		var orbit := p_ships.filter(func(s: Dictionary) -> bool: return s["x"] == N(p["x"]) and s["y"] == N(p["y"]))
		for s: Dictionary in orbit:
			sold += N(G(asearch(G(rst, "ships"), "id", s["id"]), "supplies")) - s["supplies"]
		p["suppliesSold"] = sold

		# Base and orbits: ammo
		var b: Variant = asearch(p_bases, "id", p["id"])
		if b == null:
			continue
		var ob: Variant = asearch(G(rst, "starbases"), "planetid", p["id"])

		# Fighters
		b["fightersBuilt"] = b["fighters"] - N(G(ob, "fighters")) + N(G(ob, "builtfighters"))

		# Torps
		for i in range(1, 12):          # 0.4.14
			var stock := unp_find_stock(G(ob, "id"), parsed_reply, 5, i)
			b["torp%dBuilt" % i] = N(b.get("torp%d" % i)) - N(stock.get("amount")) + N(stock.get("builtamount"))

		# Ships
		for s: Dictionary in orbit:
			var os: Variant = asearch(G(rst, "ships"), "id", s["id"])
			if N(G(os, "bays")) > 0:
				hadd(b, "fightersBuilt", s["ammo"] - N(G(os, "ammo")))
			elif N(G(os, "torps")) > 0:
				hadd(b, "torp" + S(G(os, "torpedoid")) + "Built", s["ammo"] - N(G(os, "ammo")))


# Complete planets: fill in x,y data
func mkt_complete_planets(parsed_reply: Variant, p_planets: Array) -> void:
	for p: Dictionary in p_planets:
		var op: Variant = asearch(G2(parsed_reply, "rst", "planets"), "id", p["id"])
		p["x"] = G(op, "x")
		p["y"] = G(op, "y")


func mkt_load_ships(race: String, data: Variant = null) -> Array:
	return mkt_load_file("ship%s.dat" % race, race, 107, "v2A3v19A20v21",
		["id", "player", "fcode", "warp", "dx", "dy", "x", "y", "engine", "hull", "beam", "nbeams", "nbays", "torp", "ammo", "ntubes", "mission", "enemy", "towid",
		"damage", "crew", "clans", "name", "neutronium", "tritanium", "duranium", "molybdenum", "supplies",
		"unloadneutronium", "unloadtritanium", "unloadduranium", "unloadmolybdenum", "unloadclans", "unloadsupplies", "unloadid",
		"transferneutronium", "transfertritanium", "transferduranium", "transfermolybdenum", "transferclans", "transfersupplies", "transferid",
		"intid", "money"], data)


func mkt_load_planets(race: String, data: Variant = null) -> Array:
	return mkt_load_file("pdata%s.dat" % race, race, 85, "v2A3v3V11v9Vv3",
		["player", "id", "fcode", "mines", "factories", "defense",
		"neutronium", "tritanium", "duranium", "molybdenum",
		"clans", "supplies", "money",
		"groundneutronium", "groundtritanium", "groundduranium", "groundmolybdenum",
		"densityneutronium", "densitytritanium", "densityduranium", "densitymolybdenum",
		"colonisttaxrate", "nativetaxrate", "colonisthappypoints", "nativehappypoints",
		"nativegovernment",
		"nativeclans",
		"nativeracename", "temperature", "buildbase"], data)


func mkt_load_bases(race: String, data: Variant = null) -> Array:
	var names := ["id", "player", "defense", "damage",
		"enginetechlevel", "hulltechlevel", "beamtechlevel", "torptechlevel"]
	for e: Array in [["engine", 9], ["hull", 20], ["beam", 10], ["tube", 10], ["torp", 10]]:
		for i in range(1, e[1] + 1):
			names.append(e[0] + str(i))
	names.append_array(["fighters",
		"yardshipid",
		"yardshipaction",
		"mission",
		"buildshiptype",
		"buildengineid",
		"buildbeamid", "buildbeamcount",
		"buildtorpedoid", "buildtorpcount",
		"zero"])
	return mkt_load_file("bdata%s.dat" % race, race, 156, "v78", names, data)


# Load a file
func mkt_load_file(f: String, race: String, size: int, pattern: String, names: Array, data: Variant = null) -> Array:
	var result := []
	if dead:
		return result

	# Open file, read count
	var h: PerlFile
	if data == null:
		h = open_read(f)
	else:                          # 1.0.28: not from the disk
		h = PerlFile.new()
		h.data = data
	if h == null:
		die_("%s: %s\n" % [f, strerror()])
		return result
	var skip := 0
	var c := h.read(2)
	if c.size() != 2:
		die_(f + ": read error\n")
		return result
	var n := c.decode_u16(0)
	for i in n:
		# Read one item
		var item := h.read(size)
		if item.size() != size:
			die_(f + ": read error\n")
			return result

		# Parse item into hash
		var values := unpack(pattern, item)
		if values.size() != names.size():
			die_at("Died", 4715)
			return result
		var this_result := {}
		for j in names.size():
			this_result[names[j]] = values[j]

		# Remember item only if it belongs to our race
		if this_result["player"] == N(race):
			result.append(this_result)
		else:
			skip += 1

	# Validate
	var rest := h.read(11).size()
	if rest != 0 and rest != 10:
		die_(f + ": invalid file size\n")
		return result

	out("Loaded %s (%d entries, %d skipped).\n" % [f, n, skip])
	return result


# Pack data (kv: keys and values alternating)
func mkt_pack(name: String, kv: Array) -> String:
	var result := name + "="
	var first := true
	for i in range(0, kv.size(), 2):
		var key: String = kv[i]
		if kv[i + 1] == null:
			# 0.4.43: never send a part of the orders (was: a warning, the rest was missing)
			die_("ERROR: internal error, %s/%s is undefined. No turn file written, nothing sent.\n" % [name, key])
			return ""
		var value := S(kv[i + 1])
		# 0.4.43: names with '=' and '&' the way the planets.nu client sends them
		if key == "Name":
			value = value.replace("=", "^^^").replace("&", "~~~")
		if m(value, "[|&]"):
			value = rs(value, "[|&]", "_")
			out("WARNING: '|' or '&' are not allowed with fragile web apps, replaced with '_' on %s/%s\n" % [name, key])
		if not first:
			result += "|||"
		result += key + ":::"
		# 0.4.43: URL-encoded like encodeURIComponent of the planets.nu client
		result += http_encode(cp437_to_utf8(value if nu_files_cp437() else latin1_to_cp437(value)))   # 0.4.36
		first = false
	return result


func mkt_ship_has_transfer(s: Dictionary, what: String) -> bool:
	return s[what + "neutronium"] > 0 or s[what + "tritanium"] > 0 or s[what + "duranium"] > 0 \
		or s[what + "molybdenum"] > 0 or s[what + "clans"] > 0 or s[what + "supplies"] > 0


######################################################################
#
#  Run Host
#
######################################################################

func do_run_host() -> void:
	if not _mark_turn_done():
		return

	# Run host
	out("Running host...\n")
	read_limit = 180               # the server answers when the host run is over
	var reply := http_call("POST /game/runhost HTTP/1.0\n",
		http_build_query(["gameid", state_get("gameid"),
			"apikey", state_get("apikey")]))
	if dead:
		return
	var done: Variant = http_parse(reply)
	note_times("runhost", done)
	rh_check_failure(done)
	out("++ Success ++\n")


# 0.4.27: mark the turn done without starting the host
func do_turn_ready() -> void:
	if _mark_turn_done():
		out("++ Success ++\n")


func _mark_turn_done() -> bool:
	# Initialized?
	if state_get("gameid") == "":
		die_("ERROR: please download a game first to initialize the directory.\n")
		return false
	out("Marking turn done...\n")
	var reply := http_call("POST /game/turnready HTTP/1.0\n",
		http_build_query(["gameid", state_get("gameid"),
			"playerid", state_get("playerid"),
			"ready", "true",
			"apikey", state_get("apikey")]))
	if dead:
		return false
	var done: Variant = http_parse(reply)
	note_times("turnready", done)
	rh_check_failure(done)
	return not dead


func rh_check_failure(reply: Variant) -> void:
	if dead or T(G(reply, "success")):
		return
	out("++ Failure ++\n")
	_print_answer(reply)
	http_fail(http_error_text(reply))                    # 0.4.43
