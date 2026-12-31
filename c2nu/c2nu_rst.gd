# c2nu_rst.gd - RST creation, hull pictures and hull slots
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
extends "res://c2nu/c2nu_state.gd"

const HULL_PICS := [9, 10, 13, 14, 16, 18, 6, 29, 7, 20, 11, 15, 17, 12, 31, 32, 19, 33, 11, 5,
	45, 46, 47, 49, 50, 55, 54, 58, 60, 59, 57, 56, 61, 66, 68, 62, 63, 65, 64, 67,
	69, 72, 73, 74, 74, 76, 77, 78, 47, 79, 86, 84, 84, 85, 87, 88, 89, 90, 97, 98,
	99, 100, 101, 102, 104, 104, 103, 105, 106, 107, 108, 109, 110, 112, 113, 114, 86, 117, 118, 122,
	120, 119, 121, 123, 124, 128, 129, 131, 132, 133, 134, 135, 136, 137, 140, 141, 142, 143, 144, 146,
	148, 147, 149, 33, 33]

# This field list is dually-used for packing and filtering.
# A planet is included in the result if it has at least one
# of those fields with a sensible value.
const PLANET_FIELDS := ["mines", "factories", "defense",
	"neutronium", "tritanium", "duranium", "molybdenum",
	"clans", "supplies", "megacredits",
	"groundneutronium", "groundtritanium", "groundduranium", "groundmolybdenum",
	"densityneutronium", "densitytritanium", "densityduranium", "densitymolybdenum",
	"colonisttaxrate", "nativetaxrate",
	"colonisthappypoints", "nativehappypoints",
	"nativegovernment",
	"nativeclans",
	"nativetype"]

const TRANSFER_FIELDS := ["transferneutronium", "transfertritanium",
	"transferduranium", "transfermolybdenum",
	"transferclans", "transfersupplies"]


# 0.4.21: picture number (RESOURCE.PLN) for every hull of the game.
# Hulls 1..105 have the numbers of the standard ship list. A planets.nu hull
# above 105 takes the picture of the hull it is derived from (parentid); a
# hull without a parent takes the picture of the standard hull of the same
# kind (carrier, torpedo ship, beam ship, freighter) with the nearest mass.
func hull_pictures(hulls: Variant) -> Dictionary:
	var pic := {}
	for i in range(1, 106):
		pic[str(i)] = HULL_PICS[i - 1]
	if not is_array(hulls):
		return pic
	var by_id := {}
	for x: Variant in hulls:
		if is_hash(x) and x.get("id") != null:
			by_id[S(x["id"])] = x
	var kind := func(h: Dictionary) -> int:
		if N(h.get("fighterbays")) > 0:
			return 3
		if N(h.get("launchers")) > 0:
			return 2
		if N(h.get("beams")) > 0:
			return 1
		return 0
	for h: Variant in hulls:
		if not (is_hash(h) and N(h.get("id")) > 105):
			continue
		# derived hull: follow the parents down to a standard hull
		var id: Variant = h["id"]
		var n := 0
		while N(id) > 105 and n < 10 and by_id.has(S(id)) and N(by_id[S(id)].get("parentid")) > 0:
			n += 1
			id = by_id[S(id)]["parentid"]
		if N(id) >= 1 and N(id) <= 105:
			pic[S(h["id"])] = pic.get(S(id))
			continue
		# no parent: nearest standard hull of the same kind
		var best: Variant = null
		var best_diff: Variant = null
		for b: Variant in hulls:
			if not (is_hash(b) and N(b.get("id")) >= 1 and N(b.get("id")) <= 105):
				continue
			if kind.call(b) != kind.call(h):
				continue
			var d: Variant = absf(float(N(b.get("mass")) - N(h.get("mass"))))
			if best_diff == null or d < best_diff:
				best = b["id"]
				best_diff = d
		pic[S(h["id"])] = pic.get(S(best)) if best != null else 111
	return pic


# 0.4.40: the hulls the own race can build (rst.racehulls, planets.nu ids), cut
# at MAX_HULLSLOTS; returns [ids, number cut off]
func hull_slot_ids(p_racehulls: Variant) -> Array:
	var l: Array = p_racehulls.duplicate() if is_array(p_racehulls) else []
	var cut := 0
	if l.size() > MAX_HULLSLOTS:
		cut = l.size() - MAX_HULLSLOTS
		l.resize(MAX_HULLSLOTS)
	return [l, cut]


# 0.4.40: the same as places in HULLSPEC.DAT (as in truehull.dat)
func hull_slot_places(p_racehulls: Variant) -> Array:
	var x := hull_slot_ids(p_racehulls)
	var p := []
	for id: Variant in x[0]:
		var slot: Variant = state_get(id) if N(id) > 105 else id
		p.append(N(slot) if slot != null and S(slot) != "" else 0)
	return [p, x[1]]


# 0.4.42: the planets.nu hull ids a race can really build in this game, by the rule
# of the planets.nu client (Race.GetGameHulls): the basic list of the race, two
# extra hulls, and the hulls that replace another one, each by its game setting.
# The own race: the list planets.nu sends (rst.racehulls).  Empty: not known.
func race_game_hulls(rst: Variant, race: Variant) -> Array:
	var sett: Variant = O(G(rst, "settings"), {})
	var id: Variant = N(O(G(race, "id"), 0))
	if T(G(rst, "player")) and N(O(G2(rst, "player", "raceid"), 0)) == id \
			and is_array(G(rst, "racehulls")) and not G(rst, "racehulls").is_empty():
		return G(rst, "racehulls")
	# campaign and preset hull lists: the lists of the other players are not known
	if T(G(sett, "campaignmode")) or T(G(sett, "presethulls")):
		return []
	var ids := split_("\\s*,\\s*", S(G(race, "basehulls"))).filter(func(x: String) -> bool: return m(x, "^\\d+$") != null)
	if ids.is_empty():
		return []
	var add := func(h: int) -> void:
		if not ids.any(func(x: Variant) -> bool: return N(x) == h):
			ids.append(h)
	if T(G(sett, "birdshaveenlighten")) and id == 3:
		add.call(106)
	if T(G(sett, "empirehasaggregator")) and id == 8:
		add.call(123)
	for e: Array in [["repairshipreplacessagefrigate", 90, 1090],
			["saurianlightfrigatereplacessaurian", 25, 3025],
			["migtransportreplacesmigscout", 73, 1073],
			["scorpiuscarrierreplacesscorpiuslight", 102, 1102],
			["sscruiseriireplacessscruiser", 74, 1074],
			["sscarrierplusreplacessscarrier", 76, 2076],
			["skyfireplusreplacesskyfire", 48, 2048],
			["d7creplacesd7a", 34, 2034],
			["quietusplusreplacesquietus", 58, 1058],
			["cybernautlightreplacescybernaut", 83, 2083],
			["ironslavescoutreplacesironslave", 85, 2085]]:
		var from: int = e[1]
		if not T(G(sett, e[0])) or not ids.any(func(x: Variant) -> bool: return N(x) == from):
			continue
		ids.assign(ids.filter(func(x: Variant) -> bool: return N(x) != from))
		add.call(e[2])
	return ids


######################################################################
#
#  RST creation
#
######################################################################

func rst_make_time_stamp(parsed_reply: Variant) -> String:
	# Find timestamp. It has the format
	#  8/12/2011 9:00:13 PM
	#  8/7/2011 1:33:42 PM
	var time := split_("[/: ]+", S(G3(parsed_reply, "rst", "settings", "hoststart")))
	if time.size() != 7:
		out("WARNING: unable to figure out a reliable timestamp\n")
		while time.size() < 7:
			time.append(0)
	else:
		# Convert to international time format
		if N(time[3]) == 12:
			time[3] = 0
		if S(time[4]) == "PM":
			time[3] = N(time[3]) + 12
	return sprintf("%02d-%02d-%04d%02d:%02d:%02d", time).substr(0, 18)


func rst_write_header(f: PerlFile, offsets: Array) -> void:
	#offsets[8] = Winplandata
	f.seek(0)
	f.p(cat([pack("V8", offsets.slice(0, 8)), "VER3.501", pack("V3", [offsets[8], 0, offsets[9]])]))


# Create ship section. Returns whole section as a string.
func rst_pack_ships(parsed_reply: Variant, player: Variant) -> PackedByteArray:
	var packed_ships := []
	for ship: Variant in L(G2(parsed_reply, "rst", "ships")):
		if N(G(ship, "hullid")) > 105:
			out("rstPackShips: Ship %s with hull %s patched to" % [S(G(ship, "id")), S(G(ship, "hullid"))])   #Patch ship's hullid
			ship["hullid"] = state_get(ship["hullid"])
			out(" Ship %s\n" % S(ship["hullid"]))   #Patch ship's hullid

		if N(G(ship, "ownerid")) == N(player):
			var p := rst_pack_fields(ship, "v", ["id"])
			p.append_array(pv(rst_map_owner_to_race(parsed_reply, G(ship, "ownerid"))))
			p.append_array(rst_pack_fields(ship, "A3v", ["friendlycode", "warp"]))
			p.append_array(pack("vv", [N(G(ship, "targetx")) - N(G(ship, "x")), N(G(ship, "targety")) - N(G(ship, "y"))]))
			p.append_array(rst_pack_fields(ship, "v10",
				["x", "y", "engineid", "hullid", "beamid", "beams", "bays", "torpedoid", "ammo", "torps"]))

			# Mission
			# Quapla Check Unload Money here
			# Plan: If Unload mission += 900 - mission1target += tranfermc - Not for Tow Mission!
			var addmission := 0
			var addtarget: Variant = 0
			var mission: Variant = N(G(ship, "mission"))
			if N(G(ship, "transfermegacredits")) > 0 and mission != 6 \
					and T(G3(parsed_reply, "rst", "settings", "directtransfermc")):
				addmission = 900
				addtarget = G(ship, "transfermegacredits")
				out("WARNING VPA 3.81 feature: Ship: %s extended mission transfer megacredits: %s\n" % [S(G(ship, "id")), S(addtarget)])

			if mission >= 0:
				# Missions are off-by-one!
				p.append_array(pv(mission + 1 + addmission))
			else:
				p.append_array(pv(mission))
			p.append_array(pv(rst_map_owner_to_race(parsed_reply, G(ship, "enemy"))))
			p.append_array(pv(G(ship, "mission1target") if mission == 6 else
				(G(ship, "mission2target") if mission >= 15 and not addmission else addtarget)))
			p.append_array(rst_pack_fields(ship, "v3A20v5",
				["damage", "crew", "clans", "name",
				"neutronium", "tritanium", "duranium", "molybdenum", "supplies"]))

			var ttype: Variant = N(G(ship, "transfertargettype"))
			if ttype == 1:
				# Unload
				p.append_array(rst_pack_fields(ship, "v7", TRANSFER_FIELDS + ["transfertargetid"]))
			elif ttype == 3:
				p.append_array(rst_pack_fields_jet(ship, "v7", TRANSFER_FIELDS))
			else:
				p.append_array(zeros(14))
			if ttype == 2:
				# Transfer
				p.append_array(rst_pack_fields(ship, "v7", TRANSFER_FIELDS + ["transfertargetid"]))
			else:
				p.append_array(zeros(14))

			p.append_array(pv(G(ship, "mission1target") if mission == 7 or mission == 907 or mission >= 15 else 0))

			if N(G(ship, "megacredits")) >= 65536:
				out("WARNING VPA handles max 65K cash: Ship: %s has %s megacredits. Do not alter.\n" % [S(G(ship, "id")), S(G(ship, "megacredits"))])
			p.append_array(rst_pack_fields(ship, "v", ["megacredits"]))
			packed_ships.append(p)
	return cat([pv(packed_ships.size())] + packed_ships)


# Create target section.
func rst_pack_targets(parsed_reply: Variant, player: Variant) -> PackedByteArray:
	var packed_ships := []
	for ship: Variant in L(G2(parsed_reply, "rst", "ships")):
		if N(G(ship, "hullid")) > 105:
			out("rstPackTargets:  Ship %s mit hull %s already patched\n" % [S(G(ship, "id")), S(G(ship, "hullid"))])   #Patch ship's hullid
		if N(G(ship, "ownerid")) != N(player):
			packed_ships.append(cat([rst_pack_fields(ship, "v", ["id"]),
				pv(rst_map_owner_to_race(parsed_reply, G(ship, "ownerid"))),
				rst_pack_fields(ship, "v5A20", ["warp", "x", "y", "hullid", "heading", "name"])]))
	return cat([pv(packed_ships.size())] + packed_ships)


# friendlycode ne '???' || grep {$planet->{$_} > 0} @fields
func _planet_known(planet: Variant) -> bool:
	return S(G(planet, "friendlycode")) != "???" \
		or PLANET_FIELDS.any(func(f: String) -> bool: return N(G(planet, f)) > 0)


# GodPlanets 1.0.51: a story game of planets.nu has a planet with the number 0; the files of the game count from 1
func rst_drop_planets(parsed_reply: Variant) -> void:
	if not is_array(G2(parsed_reply, "rst", "planets")):
		return
	var keep := []
	for planet: Variant in parsed_reply["rst"]["planets"]:
		if is_hash(planet) and N(O(planet.get("id"), 0)) < 1:
			out("Planet %s at (%s,%s) left out: number %s cannot be used in VPA64\n" % [S(planet.get("name")), S(planet.get("x")), S(planet.get("y")), S(planet.get("id"))])
		else:
			keep.append(planet)
	parsed_reply["rst"]["planets"] = keep


# Create planet section.
func rst_pack_planets(parsed_reply: Variant, _player: Variant) -> PackedByteArray:
	var packed_planets := []
	for planet: Variant in L(G2(parsed_reply, "rst", "planets")):
		if _planet_known(planet):
			# FIXME: mines/factories/defense are after building,
			# supplies are after supply sale,
			# so doing it this way disallows undo in a partial turn!
			var temp: Variant = N(G(planet, "temp"))
			packed_planets.append(cat([pv(rst_map_owner_to_race(parsed_reply, G(planet, "ownerid"))),
				rst_pack_fields(planet, "vA3v3V11v9Vv", ["id", "friendlycode"] + PLANET_FIELDS),
				pv(100 - temp if temp >= 0 else -1),
				pv(G(planet, "buildingstarbase"))]))
	return cat([pv(packed_planets.size())] + packed_planets)


func rst_pack_bases(parsed_reply: Variant, player: Variant) -> PackedByteArray:
	var packed_bases := []
	var my_hulls := LR(G2(parsed_reply, "rst", "racehulls")).slice(0, 20)      # 0.4.40: a classic RST has 20 hull places
	while my_hulls.size() < 20:
		my_hulls.append(0)
	for base: Variant in L(G2(parsed_reply, "rst", "starbases")):
		# Since we're getting allied bases as well, we must filter here
		if N(rst_get_base_owner(base, parsed_reply)) != N(player):
			continue

		var id: Variant = G(base, "id")
		var b := pack("v2", [G(base, "planetid"), rst_map_owner_to_race(parsed_reply, player)])
		b.append_array(rst_pack_fields(base, "v6", ["defense", "damage", "enginetechlevel",
			"hulltechlevel", "beamtechlevel", "torptechlevel"]))
		b.append_array(rst_pack_stock(id, parsed_reply, 2, sequence(1, 9)))
		b.append_array(rst_pack_stock(id, parsed_reply, 1, my_hulls))
		b.append_array(rst_pack_stock(id, parsed_reply, 3, sequence(1, 10)))
		b.append_array(rst_pack_stock(id, parsed_reply, 4, sequence(1, 10)))
		b.append_array(rst_pack_stock(id, parsed_reply, 5, sequence(1, 10)))
		b.append_array(rst_pack_fields(base, "v4", ["fighters", "targetshipid", "shipmission", "mission"]))
		b.append_array(pv(_build_slot(base, my_hulls)))
		b.append_array(rst_pack_fields(base, "v5",
			["buildengineid", "buildbeamid", "buildbeamcount", "buildtorpedoid", "buildtorpcount"]))
		b.append_array(pv(0))
		packed_bases.append(b)
	return cat([pv(packed_bases.size())] + packed_bases)


# The build order part common to rstPackBases and unpPackBases
func _build_slot(base: Variant, hulls: Array) -> int:
	if not T(G(base, "isbuilding")):
		return 0
	for i in hulls.size():
		if N(G(base, "buildhullid")) == N(hulls[i]):
			return i + 1
	err("WARNING: base %s is building a ship that you cannot build\n" % S(G(base, "planetid")))
	return 0


# I have not yet seen all of these.
const MSG_TEMPLATES := [
	"(-r0000)<<< Outbound >>>",            # xx 0 'Outbound', should not appear in inbox
	"(-h0000)<<< System >>>",              # 1 'System',
	"(-s%04d)<<< Terraforming >>>",        # 2 'Terraforming',
	"(-l%04d)<<< Minefield Laid >>>",      # 3 'Minelaying',
	"(-m%04d)<<< Mine Sweep >>>",          # 4 'Minesweeping',
	"(-p%04d)<<< Planetside Message >>>",  # 5 'Colony',
	"(-f%04d)<<< Combat >>>",              # xx 6 'Combat',
	"(-f%04d)<<< Fleet Message >>>",       # xx 7 'Fleet',
	"(-s%04d)<<< Ship Message >>>",        # 8 'Ship',
	"(-n%04d)<<< Intercepted Message >>>", # xx 9 'Enemy Distress Call',
	"(-x0000)<<< Explosion >>>",           # 10 'Explosion',
	"(-d%04d)<<< Space Dock Message >>>",  # 11 'Starbase',
	"(-w%04d)<<< Web Mines >>>",           # 12 'Web Mines',
	"(-y%04d)<<< Meteor >>>",              # 13 'Meteors',
	"(-z%04d)<<< Sensor Sweep >>>",        # 14 'Sensor Sweep',
	"(-z%04d)<<< Bio Scan >>>",            # xx 15 'Bio Scan',
	"(-e%04d)<<< Distress Call >>>",       # xx 16 'Distress Call',
	"(-r%X000)<<< Subspace Message >>>",   # 17 'Player',
	"(-h0000)<<< Diplomacy >>>",           # 18 'Diplomacy',
	"(-m%04d)<<< Mine Scan >>>",           # 19 'Mine Scan',
	"(-9%04d)<<< Captain's Log >>>",       # xx  20 'Dark Sense',
	"(-9%04d)<<< Sub Space Message >>>",   # xx 21 'Hiss'
]


func rst_pack_messages(parsed_reply: Variant, _player: Variant) -> Array:
	var rst: Variant = G(parsed_reply, "rst")
	var turn: Variant = N(G2(rst, "settings", "turn"))
	var result := []
	var text := ""

	# CutScenes
	if has(rst, "cutscenes"):
		for x: Variant in L(G(rst, "cutscenes")):
			text = "(-m0000)<<< Cut Scenes >>>\n\n"
			text += S(G(x, "title")) + "\n\n"
			text += rst_format_message(G(x, "text"))
			result.append(rst_encrypt_message(text))

	# LevelTask
	if has(rst, "leveltasks"):
		for x: Variant in L(G(rst, "leveltasks")):
			text = "(-m0001)<<< "
			if T(G(rst, "leveltaskschanged")):
				text += "NEW "
			text += "Level Tasks >>>\n\n"
			text += S(G(x, "tag")) + ":\n"
			text += rst_format_message(G(x, "text"))
			result.append(rst_encrypt_message(text))

	# Build message list
	# 'messages' is regular inbox
	# 'mymessages' is diplomacy messages and outbox since 23/Nov/2011.
	var messages := LR(G(rst, "messages")).duplicate()
	if has(rst, "mymessages"):
		messages.append_array(LR(G(rst, "mymessages")))
	messages = messages.filter(func(x: Variant) -> bool: return N(G(x, "turn")) == turn)
	for x: Variant in sort_stable(messages, func(a: Variant, b: Variant) -> int: return cmp_num(G(b, "id"), G(a, "id"))):
		var head := rst_format_message("From: " + S(G(x, "headline")))
		var body := rst_format_message(G(x, "body"))
		var mt: Variant = N(G(x, "messagetype"))
		var template: String = MSG_TEMPLATES[int(mt)] if mt >= 0 and mt < MSG_TEMPLATES.size() else "(-h0000)<<< Sub Space Message >>>"
		var msg := sprintf(template, [G(x, "target")]) + "\n\n" + head + "\n\n" + body

		# Nu messages contain a coordinate. To let PCC know that, add it to
		# the message, unless it's already there.
		# Nu often uses '( 1234, 5678 )' for coordiantes. Strip the blanks to
		# make it look better.
		msg = rs(msg, "\\( +(\\d+, *\\d+) +\\)", "($1)")
		var mx := S(G(x, "x"))
		var my := S(G(x, "y"))
		if T(mx) and T(my) and not m(msg, "\\(" + mx + ", *" + my + "\\)"):
			msg += "\n\nLocation: (%s, %s)" % [mx, my]
		result.append(rst_encrypt_message(msg))

	for x: Variant in L(G(rst, "ionstorms")):
		var voltage: Variant = N(G(x, "voltage"))
		text = "(-i0000)<<< ION Advisory >>>\n"
		text += "From: Ion Weather Bureau\n\n"
		text += "Ion Disturbance #" + S(G(x, "id")) + "\n\n"
		text += "Centered at: (" + S(G(x, "x")) + ", " + S(G(x, "y")) + ")\n\n"
		text += "Voltage : " + S(G(x, "voltage"))
		if voltage > 200: text += " (very dangerous)\n"
		elif voltage > 150: text += " (dangerous)\n"
		elif voltage > 100: text += " (strong)\n"
		elif voltage > 50: text += " (moderate)\n"
		else: text += " (harmless)\n"
		text += "Heading : " + S(G(x, "heading")) + "\n"
		text += "Speed   : Warp " + S(G(x, "warp")) + "\n"
		text += "Radius  : " + S(G(x, "radius")) + "\n\n"
		text += "System is "
		# planets.nu: isgrowing false = the storm grows (the web client shows
		# "strengthening"), true = it weakens
		text += "weakening\n" if T(G(x, "isgrowing")) else "growing\n"
		result.append(rst_encrypt_message(text))

	# Minefields
	for x: Variant in L(G(rst, "minefields")):
		text = "(-m0000)<<< Minefield Advisory >>>\n"
		text += "From: Intelligence Bureau\n\n"
		text += "Turn: " + S(G(x, "infoturn"))
		if N(G(x, "infoturn")) == turn:
			text += " (current)\n\n"
		else:
			text += " (" + S(turn - N(G(x, "infoturn"))) + " turns ago)\n\n"

		# ignored fields: friendlycode, radius
		text += "ID    : " + S(G(x, "id")) + "\n"
		text += "At    : (" + S(G(x, "x")) + ", " + S(G(x, "y")) + ")\n"
		text += "Owner : " + S(rst_map_owner_to_race(parsed_reply, G(x, "ownerid"))) + "\n"
		text += "Units : " + S(G(x, "units")) + " "
		if T(G(x, "isweb")):
			text += "web"
		text += "mines\n"
		text += "Radius: " + S(G(x, "radius")) + "\n"
		text += "FC    : " + S(G(x, "friendlycode")) + "\n"
		result.append(rst_encrypt_message(text))

	# Scores
	result.append(rst_encrypt_message(msg_make_score(parsed_reply, "militaryscore", "militarychange", 1000, "Military Score (Nu)")))
	result.append(rst_encrypt_message(msg_make_score(parsed_reply, "inventoryscore", "inventorychange", 1001, "Inventory Score (Nu)")))
	result.append(rst_encrypt_message(msg_make_score(parsed_reply, "prioritypoints", "prioritypointchange", 2, "Build Points (Nu)")))
	return result


func msg_make_score(parsed_reply: Variant, key: String, keychg: String, _util_id: int, util_name: String) -> String:
	var scores := replicate(11, -1)
	var change := replicate(11, -1)
	var player := replicate(11, "")
	for score: Variant in L(G2(parsed_reply, "rst", "scores")):
		var r := I(rst_map_owner_to_race(parsed_reply, G(score, "ownerid")))
		aset(scores, r, G(score, key))
		aset(change, r, G(score, keychg))
		aset(player, r, rst_map_owner_to_player(parsed_reply, G(score, "ownerid")))
	var text := "(-c0000)<<< Priority Points >>>\n"
	text += "for " + util_name + "\n\n"

	for i in range(1, 12):
		var racename := rst_slot_name(parsed_reply, i, "shortname")
		var pl: Variant = aget(player, i)
		if N(aget(scores, i)) > 0:
			var plus := "+"
			var c: Variant = aget(change, i)
			if N(c) < 0:
				c = N(c) * -1
				plus = "-"
			text += "%s (%s): %s (%s %s)\n" % [racename, S(pl), S(scores[i]), plus, S(c)]
		else:
			text += racename + " (" + (S(pl) if pl != null else "-") + "): -\n"
	return text


func rst_synthesize_messages(parsed_reply: Variant, _player: Variant) -> Array:
	var rst: Variant = G(parsed_reply, "rst")
	var result := []

	# Settings I (from 'game')
	var text: Variant = rst_synthesize_message("(-h0000)<<< Game Settings (1) >>>", G(rst, "game"), [
		["name", "Game Name: %s"],
		["id", "ID: %s"],
		["shortdescription", "Short Description: %s"],
		"\n",
		["description", "%s"]])
	if text != null:
		# Wordwrap for VPA
		text = rs(text, " *<br */?> *", " ")
		text = rs(text, "<sub>.*?</sub>", "")
		text = _wrap40(text)
		result.append(rst_encrypt_message(text))

	# Settings II (from 'game' and NU-Infos)
	text = S(rst_synthesize_message("(-h0000)<<< Game Settings (2) >>>", G(rst, "game"), [
		["timetohost", "Time to Host: %s"],
		["hostdays", "Host Days: %s"],
		["hosttime", "Host Time: %s"],
		["nexthost", "Next Host: %s"],
		"\n",
		["masterplanetid", "Master Planet Id: %s"],
		["datecreated", "Date created: %s"],
		["wincondition", "Master Planet Id: %s"],
		["slots", "Slots: %s"],
		"\nc2nu.inf:\n"]))
	text += "User Name: " + state_get("user") + "\n"
	text += "Game Number: " + state_get("gameid") + "\n"
	text += "c2nu version: " + VERSION + "\n"
	result.append(rst_encrypt_message(text))

	# Settings III (from 'settings')
	var sett: Variant = G(rst, "settings")
	text = rst_synthesize_message("(-h0000)<<< Game Settings (3) >>>", sett, [
		["turn", "Turn:                 %s"],
		["buildqueueplanetid", "Build Queue Planet:   %s"],
		["victorycountdown", "Victory Countdown:    %s"],
		"\n",
		["fightorfail", "FOF Minimum Planets:  %s"],
		["fofincrement", "FOF increment:        %s"],
		["fofaccelrate", "FOF accelerte:        %s"],
		["fofbyteam", "Fight by Team:        %y"],
		["fofaccelstartturn", "FOF Accel Start Turn: %s"],
		["fofaccelstartdate", "FOF Accel Start Date: %s"],
		"\n",
		["hoststart", "Host started:   %s"],
		["hostcompleted", "Host completed: %s"]])
	if text != null:
		result.append(rst_encrypt_message(text))

	# Host config (from 'settings')
	text = rst_synthesize_message("(-g0000)<<< Host Configuration (1)>>>", sett, [
		["cloakfail", "Odds of cloak failure         %s%%"],
		["maxions", "Ion Storms                    %s"],
		["nebulas", "Nebulas                       %s"],
		["stars", "Stars                         %s"],
		["maxwormholes", "Wormholes                     %s"],
		["shipscanrange", "Ships are visible at          %s"],
		["structuredecayrate", "structure decay               %s"],
		"\n",
		["mapwidth", "Map width                     %s"],
		["mapheight", "Map height                    %s"],
		["sphere", "Wrap                          %y"],
		"\n",
		["maxallies", "Maximum allies                %s"],
		["numplanets", "Number of planets             %s"],
		["shiplimit", "Max number of ships           %s"],
		["planetscanrange", "Planets are visible at        %s"]])
	if text != null:
		result.append(rst_encrypt_message(text))

	text = rst_synthesize_message("(-g0000)<<< Host Configuration (2)>>>", sett, [
		["campaignmode", "Campaign Mode                 %y"],
		["fascistdoublebeams", "Fascist Double Beams          %y"],
		["starbasefightertransfer", "Starbase Fighter Transfer     %y"],
		["superspyadvanced", "Superspy Advanced             %y"],
		["cloakandintercept", "Cloak and intercept           %y"],
		["quantumtorpedos", "Quantumtorpedos               %y"],
		["galacticpower", "Galacticpower                 %y"],
		"\n",
		["cloningenabled", "Cloning enabled               %y"],
		["unlimitedfuel", "unlimited Fuel                %y"],
		["unlimitedammo", "unlimited Ammo                %y"],
		"\n",
		["nosupplies", "no Supplies                   %y"],
		["nowarpwells", "no Warpwells                  %y"],
		["directtransfermc", "direct transfer MC            %y"],
		["directtransferammo", "direct transfer Ammo          %y"],
		["nuionstorms", "NU-Ionstorms (Cloud)          %y"]])
	if text != null:
		result.append(rst_encrypt_message(text))

	# HConfig arrays
	for e: Array in [["freefighters", "Free fighters at starbases", "%3s"],
			["groundattack", "Ground Attack Kill Ratio", "%3s : 1"],
			["grounddefense", "Ground Defense Kill Ratio", "%3s : 1"],
			["miningrate", "Mining rates", "%3s"],
			["taxrate", "Tax rates", "%3s"]]:
		var did := false
		text = "(-g0000)<<< Host Configuration >>>\n\n" + e[1] + "\n"
		for r: Variant in L(G(rst, "races")):
			if has(r, e[0]) and has(r, "adjective") and N(G(r, "id")) != 0:
				text += sprintf("  %-15s", [r["adjective"]]) + sprintf(e[2], [r[e[0]]]) + "\n"
				did = true
		if did:
			result.append(rst_encrypt_message(text))
	return result


# null when none of the values exists
func rst_synthesize_message(head: String, p_hash: Variant, items: Array) -> Variant:
	var text := head + "\n\n"
	var did := false
	var gap := true
	for x: Variant in items:
		if is_array(x):
			if has(p_hash, x[0]):
				var v: Variant = p_hash[x[0]]
				var txt: String = x[1].replace("%y", "Yes" if T(v) else "No")
				text += sprintf(txt, [v]) + "\n"
				did = true
				gap = false
		else:
			if not gap:
				text += x
			gap = true
	return text if did else null


func rst_pack_ship_xy(parsed_reply: Variant, _player: Variant) -> PackedByteArray:
	var shipxy := replicate(999 * 4, 0)
	for ship: Variant in L(G2(parsed_reply, "rst", "ships")):
		if N(G(ship, "hullid")) > 105:
			out("rstPackShipXY:  Ship %s mit hull %s already patched\n" % [S(G(ship, "id")), S(G(ship, "hullid"))])   #Patch ship's hullid
		var id: Variant = N(G(ship, "id"))
		if id > 0 and id <= 999:
			var pos := int((id - 1) * 4)
			shipxy[pos] = G(ship, "x")
			shipxy[pos + 1] = G(ship, "y")
			shipxy[pos + 2] = rst_map_owner_to_race(parsed_reply, G(ship, "ownerid"))
			shipxy[pos + 3] = G(ship, "mass")
	return pack("v*", shipxy)


# The 44 score words of GEN
func _gen_scores(parsed_reply: Variant) -> Array:
	var turn: Variant = N(G3(parsed_reply, "rst", "settings", "turn"))
	var scores := replicate(44, 0)
	for p: Variant in L(G2(parsed_reply, "rst", "scores")):
		var slot: Variant = N(rst_map_owner_to_race(parsed_reply, G(p, "ownerid")))      # 0.4.45: was the player id <= 11
		if slot > 0 and slot <= 11 and N(G(p, "turn")) == turn:
			var pos := I((slot - 1) * 4)
			aset(scores, pos, G(p, "planets"))
			aset(scores, pos + 1, G(p, "capitalships"))
			aset(scores, pos + 2, G(p, "freighters"))
			aset(scores, pos + 3, G(p, "starbases"))
	return scores


func rst_pack_gen(parsed_reply: Variant, player: Variant, ships: PackedByteArray, planets: PackedByteArray, bases: PackedByteArray, timestamp: String) -> PackedByteArray:
	return cat([timestamp,
		pack("v*", _gen_scores(parsed_reply)),
		pv(rst_map_owner_to_race(parsed_reply, player)),
		"NOPASSWORD          ",
		pack("V*", [rst_checksum(ships.slice(2)), rst_checksum(planets.slice(2)), rst_checksum(bases.slice(2))]),
		pv(G3(parsed_reply, "rst", "settings", "turn")),
		pv(rst_checksum(timestamp))])


func rst_pack_vcrs(parsed_reply: Variant, _player: Variant) -> PackedByteArray:
	var vcrs := []
	# 0.4.21: the picture of each side (was always picture 1, a planet)
	var pics := hull_pictures(G2(parsed_reply, "rst", "hulls"))
	var planet_pics := [1, 2, 3, 4, 24, 25, 26, 27, 28, 39, 40, 41, 42, 43]
	for vcr: Variant in L(G2(parsed_reply, "rst", "vcrs")):
		var v := pack("v*", [G(vcr, "seed"),
			0x554E,       # 'NU', signature
			G2(vcr, "right", "temperature"),
			G(vcr, "battletype"),
			G2(vcr, "left", "mass"),
			G2(vcr, "right", "mass")])
		for side: String in ["left", "right"]:
			var o: Variant = G(vcr, side)
			var pic: Variant
			if side == "right" and N(G(vcr, "battletype")) == 1:
				var t: Variant = N(G2(vcr, "right", "temperature"))
				t = clamp(t, 0, 100)
				pic = planet_pics[int(div(t * planet_pics.size(), 101))]
			else:
				var hid := S(G(o, "hullid"))
				pic = O(O(g_hull_pic.get(hid), pics.get(hid)), 111)
			v.append_array(pack("A20v11", [G(o, "name"),
				G(o, "damage"),
				G(o, "crew"),
				G(o, "objectid"),
				O(rst_map_owner_to_race(parsed_reply, G(vcr, side + "ownerid")), G(o, "raceid")),      # 0.4.45: the player
				pic,         # picture (no hull byte: VPA64 reads the whole word as picture)
				G(o, "beamid"),
				G(o, "beamcount"),
				G(o, "baycount"),
				G(o, "torpedoid"),
				G(o, "torpedos") if N(G(o, "baycount")) == 0 else G(o, "fighters"),
				G(o, "launchercount")]))
		v.append_array(pack("vv", [G2(vcr, "left", "shield"), G2(vcr, "right", "shield")]))
		vcrs.append(v)
	return cat([pv(vcrs.size())] + vcrs)


func rst_write_messages(f: PerlFile, msgs: Array) -> void:
	var nmessages := msgs.size()

	# Write preliminary header
	var pos := f.tell()
	f.p("x".repeat(nmessages * 6 + 2))

	# Write messages, generating header
	var header := pv(nmessages)
	for x: PackedByteArray in msgs:
		header.append_array(pack("Vv", [f.tell() + 1, x.size()]))
		f.p(x)

	# Update header
	var pos2 := f.tell()
	f.seek(pos)
	f.p(header)
	f.seek(pos2)


func _wrap40(text: String) -> String:
	return rs(text, "(?=.{40,})(.{0,40}(?:\\r\\n?|\\n\\r?)?)( )", "$1$2\n")


func rst_format_message(v: Variant) -> String:
	# Let's play simple: since our target is PCC2 which can do word wrapping,
	# we don't have to. Just remove the HTML.
	# Added Wordwrapping for use in VPA - Quapla
	# Todo: Set new-Line before each ID#
	var text := S(v)
	text = rs(text, "[\\s\\r\\n]+", " ")
	text = rs(text, " *<br */?> *", "\n")
	text = text.replace(" ID#", "\nID#")
	text = text.replace(". ", ".\n")
	return _wrap40(text)


func rst_encrypt_message(text: String) -> PackedByteArray:
	var b := to_bytes(text).duplicate()
	for i in b.size():
		b[i] = 26 if b[i] == 10 else (b[i] + 13) & 255      # 0.4.36: wrap high code page 437 bytes
	return b


func rst_pack_fields(hash_: Variant, tpl: String, fields: Array) -> PackedByteArray:
	return pack(tpl, fields.map(func(f: String) -> Variant: return G(hash_, f)))


func rst_pack_fields_jet(hash_: Variant, tpl: String, fields: Array) -> PackedByteArray:
	return pack(tpl, fields.map(func(f: String) -> Variant: return G(hash_, f)) + [0])


func rst_pack_stock(base_id: Variant, parsed_reply: Variant, stock_type: int, ids: Array) -> PackedByteArray:
	var result := []
	var mine := []
	for x: Variant in L(G2(parsed_reply, "rst", "stock")):
		if N(G(x, "starbaseid")) == N(base_id) and N(G(x, "stocktype")) == stock_type:
			mine.append(x)
	for id: Variant in ids:
		# Find a stock which matches this slot
		var found: Variant = 0
		for x: Variant in mine:
			if N(G(x, "stockid")) == N(id):
				found = G(x, "amount")
				break
		result.append(found)
	return pack("v*", result)


func rst_checksum(v: Variant) -> int:
	var sum := 0
	for x in to_bytes(v):
		sum += x
	return sum


func rst_get_base_owner(base: Variant, parsed_reply: Variant) -> Variant:
	var p: Variant = asearch(G2(parsed_reply, "rst", "planets"), "id", G(base, "planetid"))
	return G(p, "ownerid") if p != null else 0


# 0.4.45: the number every player has in VPA64 (1..11, 12 = Horwasp).  Usually the
# number of his race.  planets.nu games can have a race more than once; then the
# second and later players of that race get a free number, and VPA64 learns the race
# from section [SLOTS] of VPA64NU.INI (VPA64 4.1.85).  We always keep our own race
# number, so the names of the files do not change.  Returns { id: number };
# _slotRace: { number: [race, n-th player of it] }, _slotLost: ids without a place.
func rst_slots(parsed_reply: Variant) -> Dictionary:
	if not is_hash(parsed_reply):
		return {}
	if parsed_reply.has("_slots"):
		return parsed_reply["_slots"]
	var rst: Variant = G(parsed_reply, "rst")
	var me: Variant = N(O(G2(rst, "player", "id"), 0)) if is_hash(G(rst, "player")) else 0
	var own := []
	var others := []
	var played := {}
	for p: Variant in sort_by(L(O(G(rst, "players"), [])).filter(func(x: Variant) -> bool: return is_hash(x) and T(x.get("id"))), "id"):
		(own if N(p["id"]) == me else others).append(p)
		played[S(O(p.get("raceid"), 0))] = true
	var slot := {}
	var used := {}
	var nth := {}
	var count := {}
	var later := []
	var lost := []
	for p: Variant in own + others:
		var id := S(p["id"])
		var race: Variant = O(p.get("raceid"), 0)
		if not T(race):
			slot[id] = 0
			continue
		var k := S(race)
		count[k] = count.get(k, 0) + 1
		if used.has(k):
			later.append([id, race, count[k]])
			continue
		used[k] = id
		slot[id] = race
		nth[k] = [race, count[k]]
	var free := range(1, 12).filter(func(x: int) -> bool: return not played.has(S(x)))
	for l: Array in later:
		if free.is_empty():
			slot[l[0]] = 12                        # never as our own
			lost.append(l[0])
		else:
			var k: int = free.pop_front()
			slot[l[0]] = k
			nth[S(k)] = [l[1], l[2]]
	parsed_reply["_slotRace"] = nth
	parsed_reply["_slotLost"] = lost
	parsed_reply["_slots"] = slot
	return slot


# 0.4.46: "... granted us safe passage" (message type 19) without diplomacy means that the
# friendly code of the ship is the one of the minefield.  Returns [field, ship, code], ...
func nu_mine_codes(parsed_reply: Variant) -> Array:
	var rst: Variant = G(parsed_reply, "rst")
	var me: Variant = N(O(G2(rst, "player", "id"), 0)) if is_hash(G(rst, "player")) else 0
	var friend := {}
	for r: Variant in L(O(G(rst, "relations"), [])):
		if is_hash(r) and N(O(r.get("relationfrom"), 0)) >= 2:
			friend[S(r.get("playertoid"))] = true
	var fields := sort_by(L(O(G(rst, "minefields"), [])).filter(func(f: Variant) -> bool:
		return is_hash(f) and N(O(f.get("id"), 0)) >= 1 and N(f["id"]) <= 500 and N(O(f.get("ownerid"), 0)) != me \
			and not friend.has(S(O(f.get("ownerid"), 0)))), "id")
	var code := {}
	for x: Variant in L(O(G(rst, "messages"), [])):
		if not (is_hash(x) and N(O(x.get("turn"), 0)) == N(G2(rst, "settings", "turn")) and N(O(x.get("messagetype"), 0)) == 19):
			continue
		var text := S(O(x.get("headline"), "")) + " " + S(O(x.get("body"), ""))
		if not m(text, "(?i)safe passage"):
			continue
		var ship: Variant = asearch(G(rst, "ships"), "id", O(x.get("target"), 0))
		if ship == null or N(G(ship, "ownerid")) != me:
			continue
		var fc := S(G(ship, "friendlycode"))
		if fc.length() != 3 or fc == "???":
			continue
		var named := {}
		for r: RegExMatch in rx("(?i)ID\\s*#?:?\\s*(\\d+)").search_all(text):
			named[r.get_string(1)] = true
		named.erase(S(ship["id"]))
		var hit := fields.filter(func(f: Dictionary) -> bool: return named.has(S(f["id"])))
		if hit.is_empty():
			var at: Dictionary = x if T(x.get("x")) or T(x.get("y")) else ship
			var ax: Variant = N(O(at.get("x"), 0))
			var ay: Variant = N(O(at.get("y"), 0))
			hit = fields.filter(func(f: Dictionary) -> bool:
				var r: Variant = N(O(f.get("radius"), 0)) + 1
				return (N(f["x"]) - ax) ** 2 + (N(f["y"]) - ay) ** 2 <= r * r)
			if hit.size() > 1:                # several fields: the one whose owner is named
				hit = hit.filter(func(f: Dictionary) -> bool:
					var p: Variant = asearch(G(rst, "players"), "id", f["ownerid"], {})
					var e: Variant = asearch(G(rst, "races"), "id", O(G(p, "raceid"), 0), {})
					for k: String in ["name", "shortname", "adjective"]:
						var nm := rs(S(G(e, k)), "^\\s+|\\s+$", "")
						if nm != "" and text.to_lower().contains(nm.to_lower()):
							return true
					return false)
			if hit.size() != 1:
				hit = []
		for f: Dictionary in hit:
			code[int(N(f["id"]))] = [f["id"], ship["id"], fc]
	var ids := code.keys()
	ids.sort()
	return ids.map(func(k: int) -> Array: return code[k])


# The number of a player in VPA64 (0 = no such player)
func rst_map_owner_to_race(parsed_reply: Variant, owner_id: Variant) -> Variant:
	return O(rst_slots(parsed_reply).get(S(O(owner_id, 0))), 0)


# 0.4.45: back from the number in VPA64 to the player id of planets.nu; null = none or not clear
func rst_map_race_to_owner(parsed_reply: Variant, number: Variant) -> Variant:
	var slots := rst_slots(parsed_reply)
	var ids := slots.keys().filter(func(id: String) -> bool: return N(slots[id]) == N(number))
	return ids[0] if ids.size() == 1 else null


# 0.4.45: a name of the race for a number in VPA64, e.g. "The Feds 2" for the second player
# of a race.  key: name, shortname or adjective, room: place for it (0 = any)
func rst_slot_name(parsed_reply: Variant, number: Variant, key: String, room := 0) -> String:
	rst_slots(parsed_reply)
	var e: Array = parsed_reply["_slotRace"].get(S(number), [number, 1])
	var r: Variant = asearch(G2(parsed_reply, "rst", "races"), "id", e[0], {})
	var nm := S(G(r, key))
	nm = utf8_to_latin1(nm) if nm != "" else "Player " + S(number)
	if room:
		nm = nm.left(room)
	if e[1] > 1:
		if room:
			nm = nm.left(room - 1 - S(e[1]).length())
		nm = rs(nm, "\\s+$", "") + " " + S(e[1])
	return nm


# 0.4.45: the number of a player in the sections of VPA64: the one of the map; those
# without a place of their own follow from 13 on
func pl_key(parsed_reply: Variant, id: Variant) -> Variant:
	var slot: Variant = rst_map_owner_to_race(parsed_reply, id)
	var i: int = parsed_reply["_slotLost"].find(S(id))
	return 13 + i if i >= 0 else O(slot, id)


func rst_map_owner_to_player(parsed_reply: Variant, owner_id: Variant) -> Variant:
	var p: Variant = asearch(G2(parsed_reply, "rst", "players"), "id", owner_id)
	return G(p, "username") if p != null else " "


func gethullname(parsed_reply: Variant, hull_id: Variant) -> Variant:
	var p: Variant = asearch(G2(parsed_reply, "rst", "hulls"), "id", hull_id)
	return G(p, "name") if p != null else " "
