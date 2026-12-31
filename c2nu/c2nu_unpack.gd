# c2nu_unpack.gd - command unpack: DAT/DIS files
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
extends "res://c2nu/c2nu_vpa.gd"

######################################################################
#
#  Unpack
#
######################################################################

func do_unpack() -> void:
	# Read state
	var body := read_file(opt_rst)
	out("Parsing result...\n")
	var parsed_reply: Variant = json_parse(body)
	if dead:
		return
	state_check_reply(parsed_reply)
	if dead:
		return
	rst_drop_planets(parsed_reply)

	# Timestamp
	var timestamp := rst_make_time_stamp(parsed_reply)

	# Specs
	make_all_spec_files(parsed_reply)

	# Prepare
	var player: Variant = G3(parsed_reply, "rst", "player", "id")
	var race := S(rst_map_owner_to_race(parsed_reply, player))
	var dis_sig := " ".repeat(10)
	var dat_sig := "!\"#$%&'()*"
	var p_control := replicate(2499, 0)

	# Flow tracking: for each coordinate:
	#   tritaniumUsed, duraniumUsed, molybdenumUsed, cashUsed, suppliesUsed:
	#       Resources used for building. Units that build add to these values.
	#       Units that store these resources have this value added to their
	#       old value.
	#   torpXBuilt, fightersBuilt, cashMade:
	#       Units built. Builders add to these values. Units that store these,
	#       have this value removed from their old value.
	var p_adjust := {}

	# Bases
	var b := unp_pack_bases(parsed_reply, player, p_control, p_adjust)
	unp_write_file("bdata%s.dat" % race, [b[0], dat_sig])
	unp_write_file("bdata%s.dis" % race, [b[1], dis_sig])
	unp_write_base11(race)              # 0.4.14

	# Planets
	var p := unp_pack_planets(parsed_reply, player, p_control, p_adjust)
	unp_write_file("pdata%s.dat" % race, [p[0], dat_sig])
	unp_write_file("pdata%s.dis" % race, [p[1], dis_sig])

	# Ships
	var s := unp_pack_ships(parsed_reply, player, p_control, p_adjust)
	unp_write_file("ship%s.dat" % race, [s[0], dat_sig])
	unp_write_file("ship%s.dis" % race, [s[1], dis_sig])

	# Simple files
	unp_write_file("target%s.dat" % race, [rst_pack_targets(parsed_reply, player), dat_sig])
	unp_write_file("vcr%s.dat" % race, [rst_pack_vcrs(parsed_reply, player), dat_sig])
	unp_write_file("shipxy%s.dat" % race, [rst_pack_ship_xy(parsed_reply, player), dat_sig])

	# Messages
	unp_write_messages("mdata%s.dat" % race,
		rst_pack_messages(parsed_reply, player) + rst_synthesize_messages(parsed_reply, player))
	nu_inbox_player(parsed_reply, race, "unpack")      # 0.4.35: player messages also in the inbox (F3)
	var flg := open_write("VPA64CP437.FLG", true)
	if flg:
		flg.p("c2nu 0.4.36: the game files are in code page 437\r\n")
		flg.close()

	# 0.4.33: an outbox with messages not sent yet stays (they go with the next
	# maketurn); otherwise a new, empty one
	var mo := open_read("mess%s.dat" % race)
	if mo and mo.data.size() >= 2 and mo.data.decode_u16(0) > 0:
		out("Keeping mess%s.dat - messages there are not sent yet.\n" % race)
	else:
		unp_write_file("mess%s.dat" % race, [zeros(2)])

	# GEN
	unp_write_file("gen%s.dat" % race, [unp_pack_gen(parsed_reply, player,
		cat([s[0], dat_sig, s[1], dis_sig]),
		cat([p[0], dat_sig, p[1], dis_sig]),
		cat([b[0], dat_sig, b[1], dis_sig]),
		timestamp)])

	# Control
	unp_write_file("contrl%s.dat" % race, [pack("V*", p_control)])

	# Remove files we don't create
	for f: String in ["control.dat", "kore%s.dat" % race, "skore%s.dat" % race, "mess35%s.dat" % race]:
		if unlink(f):
			out("Removed %s.\n" % f)

	# Update indexes
	unp_update_index(race)

	# Make util.dat with assorted info
	make_util_data(parsed_reply, player, timestamp)

	# Set VPA Files: VPAADDON.INI + MAP.INI
	make_vpa_files(parsed_reply)

	# Log failed flows
	unp_log_failed_flows(p_adjust)


func unp_pack_gen(parsed_reply: Variant, player: Variant, ships: PackedByteArray, planets: PackedByteArray, bases: PackedByteArray, timestamp: String) -> PackedByteArray:
	return cat([timestamp,
		pack("v*", _gen_scores(parsed_reply)),
		pv(rst_map_owner_to_race(parsed_reply, player)),
		"NOPASSWORD          ",
		"?",
		pack("V*", [rst_checksum(ships), rst_checksum(planets), rst_checksum(bases)]),
		zeros(2), "          ",
		pv(G3(parsed_reply, "rst", "settings", "turn")),
		pv(rst_checksum(timestamp))])


# Update init.tmp
func unp_update_index(race: String) -> void:
	# Read
	var index := []
	var h := open_read("init.tmp")
	if h:
		index = unpack("v*", h.read(22))

	# Update
	while index.size() < 11:
		index.append(0)
	aset(index, I(race) - 1, 1)
	unp_write_file("init.tmp", [pack("v*", index)])


# amount and amount at the beginning of the turn of a stock
func _stock_old(stock: Dictionary) -> Variant:
	return N(stock.get("amount")) - N(stock.get("builtamount"))


func unp_pack_bases(parsed_reply: Variant, player: Variant, p_control: Array, p_adjust: Dictionary) -> Array:
	var rst: Variant = G(parsed_reply, "rst")
	var dats := []
	var diss := []
	# 0.4.40: BDATA has 20 hull places; places 21..48 (0.4.41: 21..255) go to VPA64BASEn.INI [HULLNOW]/[HULLOLD]
	var all_hulls: Array = hull_slot_ids(G(rst, "racehulls"))[0]
	var my_hulls := all_hulls.slice(0, 20)
	while my_hulls.size() < 20:
		my_hulls.append(0)
	g_hull48 = {}

	for base: Variant in L(G(rst, "starbases")):
		# Since we're getting allied bases as well, we must filter here
		if N(rst_get_base_owner(base, parsed_reply)) != N(player):
			continue
		var bid: Variant = G(base, "id")
		var planetid := S(G(base, "planetid"))

		# Flow tracking
		var planet: Variant = asearch(G(rst, "planets"), "id", G(base, "planetid"), {"x": 0, "y": 0})
		var adj := _adj(p_adjust, S(G(planet, "x")) + "," + S(G(planet, "y")))

		# Id, Owner
		var dat := pack("v2", [G(base, "planetid"), rst_map_owner_to_race(parsed_reply, player)])
		var dis := dat.duplicate()

		# Defense
		var bdef: Variant = N(G(base, "builtdefense"))
		dat.append_array(pv(G(base, "defense")))
		dis.append_array(pv(N(G(base, "defense")) - bdef))
		hadd(adj, "cashUsed", 10 * bdef)
		hadd(adj, "duraniumUsed", bdef)

		# Damage
		dat.append_array(pv(G(base, "damage")))
		dis.append_array(pv(G(base, "damage")))

		# Tech
		for k: String in ["engine", "hull", "beam", "torp"]:
			var new: Variant = N(G(base, k + "techlevel"))
			var old: Variant = new - N(G(base, k + "techup"))
			dat.append_array(pv(new))
			dis.append_array(pv(old))
			hadd(adj, "cashUsed", 50 * new * (new - 1) - 50 * old * (old - 1))

		# Engines
		for i in range(1, 10):
			_base_stock(dat, dis, bid, parsed_reply, adj, 2, i, "engines", "cost")

		# Hulls
		for h: Variant in my_hulls:
			if T(h):
				_base_stock(dat, dis, bid, parsed_reply, adj, 1, h, "hulls", "cost")
			else:
				dat.append_array(zeros(2))
				dis.append_array(zeros(2))
		if all_hulls.size() > 20:   # 0.4.40: hull places 21..48 (0.4.41: 21..255)
			var now := []
			var olds := []
			for h: Variant in all_hulls.slice(20):
				var stock := unp_find_stock(bid, parsed_reply, 1, h)
				now.append(N(stock.get("amount")))
				olds.append(_stock_old(stock))
				unp_add_cost(adj, stock.get("builtamount"), asearch(G(rst, "hulls"), "id", h), "cost")
			g_hull48[planetid] = [now, olds]

		# Beams
		for i in range(1, 11):
			_base_stock(dat, dis, bid, parsed_reply, adj, 3, i, "beams", "cost")

		# Launchers
		for i in range(1, 11):
			_base_stock(dat, dis, bid, parsed_reply, adj, 4, i, "torpedos", "launchercost")

		# Torps
		for i in range(1, 11):
			var t := _base_torps(bid, parsed_reply, adj, i, asearch(G(rst, "torpedos"), "id", i))
			dat.append_array(pv(t[0]))
			dis.append_array(pv(t[1]))

		# 0.4.14: launchers and torpedoes of type 11 (Quantum). BDATA has no
		# place for them; they go to VPA64BASEn.INI (see unp_write_base11).
		var tube: Variant = asearch(G(rst, "torpedos"), "id", 11)
		if tube != null:
			var ls := unp_find_stock(bid, parsed_reply, 4, 11)
			unp_add_cost(adj, ls.get("builtamount"), tube, "launchercost")
			var t := _base_torps(bid, parsed_reply, adj, 11, tube)
			g_base11[planetid] = [ls.get("amount"), t[0], _stock_old(ls), t[1]]

		# Fighters
		var bf: Variant = N(G(base, "builtfighters"))
		dat.append_array(pv(G(base, "fighters")))
		dis.append_array(pv(unp_adjust_produce(N(G(base, "fighters")) - bf, adj, "fightersBuilt")))
		hadd(adj, "cashUsed", bf * 100)
		hadd(adj, "tritaniumUsed", bf * 3)
		hadd(adj, "molybdenumUsed", bf * 2)

		# Missions
		dat.append_array(pack("v3", [G(base, "targetshipid"), G(base, "shipmission"), G(base, "mission")]))
		dis.append_array(pack("v3", [0, 0, G(base, "mission")]))
		# Build order
		dat.append_array(pack("v7", [_build_slot(base, all_hulls),     # 0.4.40: slot up to 48 (0.4.41: 255)
			G(base, "buildengineid"), G(base, "buildbeamid"), G(base, "buildbeamcount"),
			G(base, "buildtorpedoid"), G(base, "buildtorpcount"), 0]))
		dis.append_array(zeros(14))

		# Remember
		dats.append(dat)
		diss.append(dis)
		aset(p_control, I(G(base, "planetid")) + 999, rst_checksum(dat))

	return [cat([pv(dats.size())] + dats), cat([pv(diss.size())] + diss)]


func _adj(p_adjust: Dictionary, key: String) -> Dictionary:
	if not p_adjust.has(key):
		p_adjust[key] = {}
	return p_adjust[key]


# One stock of a base: amounts to dat and dis, cost of the built ones to the flows
func _base_stock(dat: PackedByteArray, dis: PackedByteArray, bid: Variant, parsed_reply: Variant, adj: Dictionary, type: int, id: Variant, specs: String, cost_key: String) -> void:
	var stock := unp_find_stock(bid, parsed_reply, type, id)
	dat.append_array(pv(stock.get("amount")))
	dis.append_array(pv(_stock_old(stock)))
	unp_add_cost(adj, stock.get("builtamount"), asearch(G2(parsed_reply, "rst", specs), "id", id), cost_key)


# Torpedoes of one type: [now, at the beginning of the turn]
func _base_torps(bid: Variant, parsed_reply: Variant, adj: Dictionary, id: int, tube: Variant) -> Array:
	var stock := unp_find_stock(bid, parsed_reply, 5, id)
	var built: Variant = N(stock.get("builtamount"))
	var old: Variant = unp_adjust_produce(_stock_old(stock), adj, "torp%dBuilt" % id)
	hadd(adj, "cashUsed", built * N(G(tube, "torpedocost")))
	hadd(adj, "tritaniumUsed", built)
	hadd(adj, "duraniumUsed", built)
	hadd(adj, "molybdenumUsed", built)
	return [stock.get("amount"), old]


func unp_pack_planets(parsed_reply: Variant, player: Variant, p_control: Array, p_adjust: Dictionary) -> Array:
	var rst: Variant = G(parsed_reply, "rst")
	var dats := []
	var diss := []
	var nosupplies := T(G2(rst, "settings", "nosupplies"))
	# NoSupplies -> different Structure Costs - Avoiding Flow-Error while unpacking, Quapla 8.2.23
	# Todo: Parse Torpedos made, unlimitedfuel, unlimitedammo, nowarpwells for VPA support, too
	var struct_costs := [5, 4, 11] if nosupplies else [4, 3, 10]

	for planet: Variant in L(G(rst, "planets")):
		if not _planet_known(planet):
			continue
		# Id, owner
		var dat := pack("vvA3", [rst_map_owner_to_race(parsed_reply, G(planet, "ownerid")), G(planet, "id"), G(planet, "friendlycode")])
		var dis := dat.duplicate()

		if N(G(planet, "ownerid")) == N(player):
			# Flow tracking
			var adj := _adj(p_adjust, S(G(planet, "x")) + "," + S(G(planet, "y")))

			# Track base building
			if T(G(planet, "buildingstarbase")):
				hadd(adj, "cashUsed", 900)
				hadd(adj, "tritaniumUsed", 402)
				hadd(adj, "duraniumUsed", 120)
				hadd(adj, "molybdenumUsed", 340)

			# Structures
			for i in 3:
				var built: Variant = N(G(planet, "built" + PLANET_FIELDS[i]))
				var new: Variant = G(planet, PLANET_FIELDS[i])
				dat.append_array(pv(new))
				dis.append_array(pv(N(new) - built))
				hadd(adj, "suppliesUsed", built)
				hadd(adj, "cashUsed", struct_costs[i] * built)

			# Minerals
			for k: String in ["neutronium", "tritanium", "duranium", "molybdenum"]:
				var new: Variant = G(planet, k)
				dat.append_array(pack("V", [new]))
				dis.append_array(pack("V", [unp_adjust_use(new, adj, k + "Used")]))

			# Clans
			dat.append_array(pack("V", [G(planet, "clans")]))
			dis.append_array(pack("V", [G(planet, "clans")]))

			# Supplies and MC Quapla Handle Nosupplies here, done 18.3.23
			var sold: Variant = N(G(planet, "suppliessold"))
			var old_sup: Variant = unp_adjust_use(N(G(planet, "supplies")) + sold, adj, "suppliesUsed")
			var old_mc: Variant = unp_adjust_use(N(G(planet, "megacredits")) - sold, adj, "cashUsed")
			if nosupplies:
				old_mc += old_sup
				old_sup = 0
			if old_mc < 0:
				hadd(adj, "cashMade", -old_mc)
				old_mc = 0

			dat.append_array(pack("VV", [G(planet, "supplies"), G(planet, "megacredits")]))
			dis.append_array(pack("VV", [old_sup, old_mc]))
		else:
			var v := rst_pack_fields(planet, "v3V7", PLANET_FIELDS.slice(0, 10))
			dat.append_array(v)
			dis.append_array(v)

		# Ground, Natives, Taxes
		var env := rst_pack_fields(planet, "V4v9Vv", PLANET_FIELDS.slice(10))
		var temp: Variant = N(G(planet, "temp"))
		env.append_array(pv(100 - temp if temp >= 0 else -1))
		env.append_array(pv(G(planet, "buildingstarbase")))
		dat.append_array(env)
		dis.append_array(env)

		dats.append(dat)
		diss.append(dis)
		aset(p_control, I(G(planet, "id")) + 499, rst_checksum(dat))

	return [cat([pv(dats.size())] + dats), cat([pv(diss.size())] + diss)]


func unp_pack_ships(parsed_reply: Variant, player: Variant, p_control: Array, p_adjust: Dictionary) -> Array:
	var rst: Variant = G(parsed_reply, "rst")
	var dats := []
	var diss := []

	for ship: Variant in L(G(rst, "ships")):
		var id: Variant = G(ship, "id")
		if N(G(ship, "hullid")) > 105:
			out("unpPackShips:  Ship %s mit hull %s patched to" % [S(id), S(ship["hullid"])])  #Patch ship's hullid
			ship["hullid"] = state_get(ship["hullid"])
			out(" hull %s\n" % S(ship["hullid"]))
		if N(G(ship, "ownerid")) != N(player):
			continue
		# Flow tracking
		var adj := _adj(p_adjust, S(G(ship, "x")) + "," + S(G(ship, "y")) + " Ship ID " + S(G(ship, "ownerid")))

		# Id, owner, fcode, warp, location, most specs
		var dat := rst_pack_fields(ship, "v", ["id"])
		dat.append_array(pv(rst_map_owner_to_race(parsed_reply, G(ship, "ownerid"))))
		dat.append_array(rst_pack_fields(ship, "A3v", ["friendlycode", "warp"]))
		dat.append_array(pack("vv", [N(G(ship, "targetx")) - N(G(ship, "x")), N(G(ship, "targety")) - N(G(ship, "y"))]))
		dat.append_array(rst_pack_fields(ship, "v8",
			["x", "y", "engineid", "hullid", "beamid", "beams", "bays", "torpedoid"]))
		var dis := dat.duplicate()

		# Ammo
		var old_ammo: Variant = G(ship, "ammo")
		if N(G(ship, "torps")) > 0:
			old_ammo = unp_adjust_consume(old_ammo, adj, "torp" + S(G(ship, "torpedoid")) + "Built")
		if N(G(ship, "bays")) > 0:
			old_ammo = unp_adjust_consume(old_ammo, adj, "fightersBuilt")
		dat.append_array(pv(G(ship, "ammo")))
		dis.append_array(pv(old_ammo))

		# Torp launcher count
		dat.append_array(pv(G(ship, "torps")))
		dis.append_array(pv(G(ship, "torps")))

		# Mission
		# Quapla Check Unload Money here
		# Plan: If Unload mission += 900 - mission1target += tranfermc - Not for Tow Mission!
		var mission: Variant = N(G(ship, "mission"))
		var addmission := 0
		var addtarget: Variant = 0
		if mission > 20:
			out("unpPackShips:  Ship %s mit hull %s Mission: %s Target: %s \n" % [S(id), S(ship.get("hullid")), S(G(ship, "mission")), S(G(ship, "mission1target"))])
		if N(G(ship, "transfermegacredits")) > 0 and mission != 6 and T(G2(rst, "settings", "directtransfermc")):
			addmission = 900
			addtarget = G(ship, "transfermegacredits")
			out("WARNING VPA 3.81 feature: Ship: %s mission %s transfered megacredits: %s\n" % [S(id), S(G(ship, "mission")), S(addtarget)])

		# Missions are off-by-one!
		var msn := pv(mission + 1 + addmission if mission >= 0 else mission)
		msn.append_array(pv(rst_map_owner_to_race(parsed_reply, G(ship, "enemy"))))
		# VPA64 4.0a8: missions from 15 up (VPA number 16 up) keep both targets:
		# mission1target in the intercept slot ("I"), mission2target in the tow slot ("T")
		msn.append_array(pv(G(ship, "mission1target") if mission == 6 else
			(G(ship, "mission2target") if mission >= 15 and not addmission else addtarget)))
		dat.append_array(msn)
		dis.append_array(msn)

		# Damage, Crew, Clans, Name
		var v := rst_pack_fields(ship, "v3A20", ["damage", "crew", "clans", "name"])
		dat.append_array(v)
		dis.append_array(v)

		# Minerals
		for k: String in ["neutronium", "tritanium", "duranium", "molybdenum", "supplies"]:
			var new: Variant = G(ship, k)
			dat.append_array(pv(new))
			dis.append_array(pv(unp_adjust_use(new, adj, k + "Used")))

		# Transfers
		# FIXME: jettison?
		var ttype: Variant = N(G(ship, "transfertargettype"))
		if ttype == 1:
			# Unload
			#Adddition for new VPA V3.80 client (30th Anniversary)
			dat.append_array(rst_pack_fields(ship, "v7", TRANSFER_FIELDS + ["transfertargetid"]))
		elif ttype == 3:
			# Jettison
			dat.append_array(rst_pack_fields_jet(ship, "v7", TRANSFER_FIELDS))
			out("WARNING: Jettison experimantal\n")
		else:
			dat.append_array(zeros(14))
		dis.append_array(zeros(14))
		if ttype == 2:
			# Transfer
			dat.append_array(rst_pack_fields(ship, "v7", TRANSFER_FIELDS + ["transfertargetid"]))
		else:
			dat.append_array(zeros(14))
		dis.append_array(zeros(14))

		# Remainder of mission
		msn = pv(G(ship, "mission1target") if mission == 7 or mission >= 15 else 0)
		dat.append_array(msn)
		dis.append_array(msn)

		# Cash
		var new_mc: Variant = G(ship, "megacredits")
		if N(new_mc) >= 65536:
			out("WARNING VPA handles max 65K cash: Ship: %s has %s megacredits. Do not alter.\n" % [S(id), S(new_mc)])
		var old_mc: Variant = unp_adjust_use(new_mc, adj, "cashUsed")
		old_mc = unp_adjust_consume(old_mc, adj, "cashMade")
		dat.append_array(pv(new_mc))
		dis.append_array(pv(old_mc))

		# Remember
		dats.append(dat)
		diss.append(dis)
		aset(p_control, I(id) - 1 if N(id) <= 500 else I(id) + 1499, rst_checksum(dat))

	return [cat([pv(dats.size())] + dats), cat([pv(diss.size())] + diss)]


# 0.4.14: VPA64BASEn.INI - launchers and torpedoes of type 11 on the own
# starbases.  [NOW] is what VPA64 changes, [OLD] the beginning of the turn.
func unp_write_base11(race: String) -> void:
	var fn := "VPA64BASE%s.INI" % race
	out("Writing %s...\n" % fn)
	var o := open_write(fn)
	if o == null:
		out("WARNING: cannot write %s: %s\n" % [fn, strerror()])
		return
	o.p("; launchers and torpedoes of type 11 (Quantum) on the own starbases" + NL)
	o.p("; planet=launchers,torpedoes   [NOW] as ordered, [OLD] at the beginning of the turn" + NL)
	var keys := sorted_num_keys(g_base11)
	o.p("[NOW]" + NL)
	for k: String in keys:
		o.p(k + "=" + S(g_base11[k][0]) + "," + S(g_base11[k][1]) + NL)
	o.p("[OLD]" + NL)
	for k: String in keys:
		o.p(k + "=" + S(g_base11[k][2]) + "," + S(g_base11[k][3]) + NL)
	if not g_hull48.is_empty():    # 0.4.40: hulls of the places 21..48 (0.4.41: 21..255) in store
		keys = sorted_num_keys(g_hull48)
		o.p("; planet=hulls of the places 21,22,... in store   [HULLNOW] as ordered, [HULLOLD] at the beginning of the turn" + NL)
		o.p("[HULLNOW]" + NL)
		for k: String in keys:
			o.p(k + "=" + join_(",", g_hull48[k][0]) + NL)
		o.p("[HULLOLD]" + NL)
		for k: String in keys:
			o.p(k + "=" + join_(",", g_hull48[k][1]) + NL)
	o.close()


# 0.4.14: maketurn - take tube11/torp11 of every base from VPA64BASEn.INI [NOW];
# without the file (or without a line for the base) the stock stays as it was.
func mkt_load_base11(race: String, p_bases: Array, parsed_reply: Variant) -> void:
	var now := {}
	var hnow := {}   # 0.4.40: planet => [hulls of the places 21..48] (0.4.41: 21..255)
	var h := open_read("VPA64BASE%s.INI" % race, true)
	if h:
		var sec := ""
		while true:
			var l: Variant = h.line()
			if l == null:
				break
			var s := rs(l, "[\\r\\n]+$", "", false)
			var r := m(s, "^\\[(\\w+)\\]")
			if r:
				sec = r.get_string(1).to_upper()
				continue
			r = m(s, "^\\s*(\\d+)\\s*=\\s*(-?\\d+)\\s*,\\s*(-?\\d+)")
			if sec == "NOW" and r:
				now[r.get_string(1)] = [r.get_string(2), r.get_string(3)]
			r = m(s, "^\\s*(\\d+)\\s*=\\s*([-\\d,\\s]*)$")
			if sec == "HULLNOW" and r:
				hnow[r.get_string(1)] = split_("\\s*,\\s*", r.get_string(2)).filter(
					func(x: String) -> bool: return m(x, "^-?\\d+$") != null).map(N)
	var th: Variant = G2(parsed_reply, "rst", "racehulls")
	var nth: int = mini(th.size(), MAX_HULLSLOTS) if is_array(th) else 0
	for bb: Dictionary in p_bases:
		var orig_base: Variant = asearch(G2(parsed_reply, "rst", "starbases"), "planetid", bb["id"])
		if orig_base == null:
			continue
		var id := S(bb["id"])
		var oid: Variant = G(orig_base, "id")
		if now.has(id):
			bb["tube11"] = now[id][0]
			bb["torp11"] = now[id][1]
		else:
			bb["tube11"] = unp_find_stock(oid, parsed_reply, 4, 11).get("amount")
			bb["torp11"] = unp_find_stock(oid, parsed_reply, 5, 11).get("amount")
		# 0.4.40: hull places 21..48 (0.4.41: 21..255) - as VPA64 ordered them, else as they were
		for slot in range(21, nth + 1):
			var v: Variant = aget(hnow[id], slot - 21) if hnow.has(id) else null
			if v == null:
				v = unp_find_stock(oid, parsed_reply, 1, th[slot - 1]).get("amount")
			bb["hull%d" % slot] = v


func unp_add_cost(adj: Dictionary, built: Variant, item: Variant, cost_key: String) -> void:
	var n: Variant = N(built)
	hadd(adj, "cashUsed", n * N(G(item, cost_key)))
	hadd(adj, "tritaniumUsed", n * N(G(item, "tritanium")))
	hadd(adj, "duraniumUsed", n * N(G(item, "duranium")))
	hadd(adj, "molybdenumUsed", n * N(G(item, "molybdenum")))


# returns the new "old" value (a reference argument in the original)
func unp_adjust_produce(old: Variant, adj: Dictionary, item: String) -> Variant:
	if N(old) < 0:
		# Remember that we built something but cannot store that flow
		hadd(adj, item, -N(old))
		return 0
	return old


func unp_adjust_consume(new: Variant, adj: Dictionary, item: String) -> Variant:
	if not adj.has(item):
		return new
	var old: Variant = N(new) - N(adj[item])
	if old < 0:
		adj[item] = -old
		return 0
	adj[item] = 0
	return old


func unp_adjust_use(new: Variant, adj: Dictionary, item: String) -> Variant:
	if adj.has(item):
		new = N(new) + N(adj[item])
		adj[item] = 0
	return new


func unp_log_failed_flows(p_adjust: Dictionary) -> void:
	var log_ := []
	for xy: String in sorted_keys(p_adjust):
		var item := "Location " + xy + ":\n"
		var did := false
		for k: String in sorted_keys(p_adjust[xy]):
			if T(p_adjust[xy][k]):
				item += "  " + k + " = " + S(p_adjust[xy][k]) + "\n"
				did = true
		if did:
			log_.append(item + "\n")

	if log_.is_empty():
		unlink("c2flow.txt")
		return
	# the original prints only the first entry (format with one %s)
	out(sprintf("WARNING: %d flows not resolved, see c2flow.txt.\n\n%s\n", [log_.size(), log_[0]]))
	var f := _open_or_die("c2flow.txt", true)
	if f:
		f.p("".join(PackedStringArray(log_)))
		f.close()
