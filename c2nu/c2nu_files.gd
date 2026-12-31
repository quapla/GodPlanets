# c2nu_files.gd - VCR, result, specification and util files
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
extends "res://c2nu/c2nu_rst.gd"

######################################################################
#
#  VCR file
#
######################################################################

func do_write_vcr() -> void:
	# Read state
	var body := read_file(opt_rst)
	out("Parsing result...\n")
	do_vcr(json_parse(body))


func do_vcr(parsed_reply: Variant) -> void:
	if dead:
		return
	state_check_reply(parsed_reply)
	if dead:
		return

	# Make spec files
	make_all_spec_files(parsed_reply)

	# Make result
	var player: Variant = G3(parsed_reply, "rst", "player", "id")
	var vcrs := rst_pack_vcrs(parsed_reply, player)
	var fn := "vcr%s.dat" % S(player)
	var f := _open_or_die(fn)
	if f == null:
		return
	out("Making %s...\n" % fn)
	f.p(vcrs)
	f.close()
	if vcrs.size() < 100:
		out("++ You do not have any VCRs this turn. ++\n")


func _open_or_die(fn: String, text := false) -> PerlFile:
	var f := open_write(fn, text)
	if f == null:
		die_("%s: %s\n" % [fn, strerror()])
	return f


######################################################################
#
#  Result file
#
######################################################################

func do_download_result() -> void:
	var game_id: Variant = null
	var dtrn: Variant = null
	var player: Variant = null
	for a: String in argv:
		var r := m(a, "^--?player=(\\d+)$")
		if r:
			player = r.get_string(1)
			continue
		r = m(a, "^--?turn=(\\d+)$")
		if r:
			dtrn = r.get_string(1)
			continue
		r = m(a, "^--?game=(\\d+)$")
		if r:
			game_id = r.get_string(1)
		elif m(a, "^--?help$"):
			var p := program_name
			out("Usage:\n")
			out("   " + p + " COMMAND [GAME [TURN]]\n")
			out("   " + p + " COMMAND [--game=GAME] [--turn=TURN] [--player=PLAYER]\n\n")
			out("Given just a GAME, downloads your result for that game.\n")
			out("Parameters allow you to get a different turn (history) or different\n")
			out("player (for finished games).\n\n")
			out("GAME is 'sticky' (saved in state file).\n\n")
			out("This syntax applies to all commands that download a result file,\n")
			out(" i.e. 'rst', 'unpack', 'dump', 'vcr'. A possible '--rst' option\n")
			out("must be specified before the command.\n")
			exit_(0)
			return
		elif a.begins_with("-"):
			die_("rst1: unknown option '%s'\n" % a)
			return
		elif game_id == null:
			game_id = a
		elif dtrn == null:
			dtrn = a
		else:
			die_("rst1: need one or two parameters, game number (+ turn number)\n")
			return
	if game_id == null:
		game_id = state_get("gameid")
		if not T(game_id):
			die_("rst1: need at least on parameter, game number\n")
			return
	if dtrn == null:
		dtrn = 0
	state_set("gameid", game_id)
	state_set("turn", dtrn)
	var params := ["gameid", game_id,
		"apikey", state_get("apikey"),
		"forsave", "true",
		"activity", "true"]
	if T(dtrn):
		params.append_array(["turn", dtrn])
	if player != null:
		params.append_array(["playerid", player])

	out("Getting result...\n")
	var reply := http_call("POST /game/loadturn HTTP/1.0\n", http_build_query(params))
	if dead:
		return

	# 0.4.33: an old turn asked for, but the server sent another one (planets.nu
	# keeps no old turns of some games and sends the current one): stop, before
	# the files of the turn we have are overwritten
	if T(dtrn):
		var chk: Variant = http_result(reply)                # 0.4.43
		if dead:
			return
		var got: Variant = O(G3(chk, "rst", "settings", "turn"), 0) if is_hash(chk.get("rst")) else 0
		if N(got) != N(dtrn) and not opt_anyturn:
			err("ERROR: turn %s asked for, but planets.nu sent turn %s - nothing written\n" % [S(dtrn), S(got)])
			err("       (--anyturn before the command takes it anyway).\n")
			exit_(3)
			return

	# 0.4.43: no valid result: stop here, the result we have stays
	var parsed_reply: Variant = http_result(reply)
	if dead:
		return
	if not is_hash(parsed_reply.get("rst")):
		http_fail("no result in the answer of the server - %s not changed" % opt_rst)
		return

	note_times("loadturn", parsed_reply)
	out("Saving output...\n")
	var f := _open_or_die(opt_rst, true)
	if f == null:
		return
	f.p(reply["BODY"])
	f.close()

	if T(state_get("backups")):
		out("Making backup...\n")
		f = open_write(sprintf("c2rst_backup_%d_%03d.txt", [G3(parsed_reply, "rst", "player", "raceid"),
			G3(parsed_reply, "rst", "settings", "turn")]), true)
		if f:
			f.p(reply["BODY"])
			f.close()


func do_write_result() -> void:
	# Read state
	var body := read_file(opt_rst)
	out("Parsing result...\n")
	do_result(json_parse(body))


func do_result(parsed_reply: Variant) -> void:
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

	# Make result
	make_result(parsed_reply, G3(parsed_reply, "rst", "player", "id"), timestamp)

	# Make util.dat with assorted info
	make_util_data(parsed_reply, G3(parsed_reply, "rst", "player", "id"), timestamp)


# Make all specification files
func make_all_spec_files(parsed_reply: Variant) -> void:
	var rst: Variant = G(parsed_reply, "rst")

	# Simple spec files
	make_spec_file(G(rst, "beams"), "beamspec.dat", 10, "A20v8", 36,
		["name", "cost", "tritanium", "duranium", "molybdenum", "mass", "techlevel", "crewkill", "damage"])
	make_spec_file(G(rst, "torpedos"), "torpspec.dat", 11, "A20v9", 38,
		["name", "torpedocost", "launchercost", "tritanium", "duranium", "molybdenum", "mass", "techlevel", "crewkill", "damage"])
	make_spec_file(G(rst, "engines"), "engspec.dat", 9, "A20v5V9", 66,
		["name", "cost", "tritanium", "duranium", "molybdenum", "techlevel",
		"warp1", "warp2", "warp3", "warp4", "warp5", "warp6", "warp7", "warp8", "warp9"])
	make_spec_file(G(rst, "hulls"), "hullspec.dat", USE_HULLS, "A30v15", 60,
		["name", "zzimage", "zzunused", "tritanium", "duranium", "molybdenum", "fueltank",
		"crew", "engines", "mass", "techlevel", "cargo", "fighterbays", "launchers", "beams", "cost"])
	make_spec_file(G(rst, "planets"), "xyplan.dat", USE_PLANETS, "v3", 6, ["x", "y", "ownerid"])
	make_spec_file(G(rst, "planets"), "planet.nm", USE_PLANETS, "A20", 20, ["name"])

	# Make more spec files
	make_hullfunc_file(G(rst, "hulls"))
	make_truehull_file(G(rst, "racehulls"), G2(rst, "player", "raceid"))
	make_race_name_file(parsed_reply)


# Make specification file from data received within nu RST
func make_spec_file(reply_part: Variant, file_name: String, num_entries: int, pack_pattern: String, entry_size: int, fields: Array) -> void:
	if dead:
		return
	out("Making %s...\n" % file_name)

	# Build field-to-slot mapping and entry template
	var field_to_slot := {}
	var entry_template := []
	for i in fields.size():
		field_to_slot[fields[i]] = i
		entry_template.append(0)
	var empty_entry := func(nr: int) -> Array:
		var e := entry_template.duplicate()
		if field_to_slot.has("name"):
			e[field_to_slot["name"]] = "#%d" % nr
		return e

	# Load existing file or build empty file
	var file := []
	if file_name == "xyplan.dat":
		# do NOT create xyplan.dat from original, it is expected to have holes!
		for i in num_entries:
			file.append([0, 0, 0])
	else:
		var h := open_read(file_name)
		if h == null:
			h = open_read(opt_root_dir + "/" + file_name)
		if h:
			# If hullspec.dat exists fill hulls > 105 with empty pics, otherwise use all empty pics
			for i in (105 if file_name == "hullspec.dat" else num_entries):
				file.append(unpack(pack_pattern, h.read(entry_size)))
		while file.size() < num_entries:
			file.append(empty_entry.call(file.size() + 1))

	# Populate file
	if file_name == "hullspec.dat":
		_populate_hulls(L(reply_part), file, num_entries, field_to_slot)
	else:
		# Populate other files
		var ii := 1
		for e: Variant in L(reply_part):
			if file_name == "xyplan.dat":
				ii += 1
			var id: Variant = N(G(e, "id"))
			if id > 0 and id <= num_entries:
				for k: String in fields:
					if has(e, k):
						aset(file[int(id) - 1], field_to_slot[k], e[k])
		if ii > USE_PLANETS:
			out("WARNING: VPA V3.81 handles only %d planets - contact author\n" % USE_PLANETS)

	# Generate it
	var f := _open_or_die(file_name)
	if f == null:
		return
	var b := PackedByteArray()
	for e: Array in file:
		b.append_array(pack(pack_pattern, e))
	f.p(b)
	f.close()


func _populate_hulls(hulls: Array, file: Array, num_entries: int, field_to_slot: Dictionary) -> void:
	# Hulls 1..105 keep their number. Every planets.nu hull above 105 gets a
	# slot of its own in 106..num_entries. A slot once assigned (remembered in
	# the state file) is kept, so hull numbers stay the same from turn to turn
	# even when planets.nu adds hulls or changes the order of its list.
	var slot_of := {}      # nu hull id -> slot
	var slot_used := {}    # slot -> nu hull id
	# 1st pass: keep remembered slots; if two hulls remember the same slot
	# (older versions did that), the first one in the list keeps it
	for e: Variant in hulls:
		if N(G(e, "id")) <= 105:
			continue
		var slot := state_get(e["id"])
		if m(slot, "^\\d+$") and N(slot) > 105 and N(slot) <= num_entries and not slot_used.has(S(N(slot))):
			slot_of[S(e["id"])] = I(slot)
			slot_used[S(N(slot))] = e["id"]
	# 2nd pass: the others get the lowest free slot
	var count_id := 105
	for e: Variant in hulls:
		if N(G(e, "id")) <= 105 or slot_of.has(S(e["id"])):
			continue
		count_id += 1
		while slot_used.has(str(count_id)):
			count_id += 1
		if count_id > num_entries:
			out("WARNING: no free hull slot for hull %s (%s); VPA64 handles %d hull types\n" % [S(e["id"]), S(G(e, "name")), num_entries])
			out("         (0.4.41: VPA64 cannot show or build it; if your race can build it, the hull list of the build screen ends before it)\n")
			continue
		slot_of[S(e["id"])] = count_id
		slot_used[str(count_id)] = e["id"]
	for e: Variant in hulls:
		var id: Variant = N(G(e, "id"))
		var hull_id: int
		if id <= 0:
			continue
		if id <= 105:
			hull_id = int(id)
		elif slot_of.has(S(e["id"])):
			hull_id = slot_of[S(e["id"])]
			state_set(e["id"], hull_id)
		else:
			continue
		for k: String in field_to_slot:
			if e.has(k):
				aset(file[hull_id - 1], field_to_slot[k], e[k])
	# 0.4.21: picture numbers (RESOURCE.PLN). A number that is already in
	# the file is kept; only missing ones (0) are filled in.
	var pi: int = field_to_slot["zzimage"]
	var pics := hull_pictures(hulls)
	for e: Variant in hulls:
		var id: Variant = N(G(e, "id"))
		var slot: Variant = id if id <= 105 else slot_of.get(S(e["id"]))
		if slot == null or slot <= 0 or slot > file.size():
			continue
		var row: Array = file[int(slot) - 1]
		if not N(aget(row, pi)) > 0:
			aset(row, pi, pics.get(S(e["id"])))
		g_hull_pic[S(e["id"])] = row[pi]
	for i in range(1, 106):
		if i > file.size():
			continue
		if not N(aget(file[i - 1], pi)) > 0:
			aset(file[i - 1], pi, pics.get(str(i)))


func make_hullfunc_file(hulls: Variant) -> void:
	# Nu stores cloakiness in its spec file, but all other hull
	# functions appear as free-form text only. We therefore assume
	# the hull functions to be reasonably default, and generate
	# a hullfunc file which only updates the Cloak ability.
	# FIXME: what about AdvancedCloak?
	out("Making hullfunc.txt...\n")
	var f := _open_or_die("hullfunc.txt", true)
	if f == null:
		return
	f.p("# Hull function definitions for 'nu' game\n\n")
	f.p("%hullfunc\n\n")
	f.p("Init = Default\n")
	f.p("Function = Cloak\n")
	f.p("Hull = *\n")
	f.p("RacesAllowed = -\n")
	for h: Variant in L(hulls):
		if T(G(h, "cancloak")):
			f.p("Hull = " + S(G(h, "id")) + "\n")
			f.p("RacesAllowed = +\n")
	f.close()


func make_truehull_file(p_racehulls: Variant, player: Variant) -> void:
	out("Making truehull.dat...\n")

	# 0.4.40: truehull.dat keeps 20 places per race (classic format); VPA64 4.1.74
	# reads the whole list (up to 48; 0.4.41 / 4.1.75: up to 255) from [TRUEHULL] in VPA64NU.INI
	var cut: int = hull_slot_ids(p_racehulls)[1]
	var n: int = p_racehulls.size() if is_array(p_racehulls) else 0
	if cut:
		out("WARNING: planets.nu lists %d hulls your race can build - VPA64 handles only the first %d,\n" % [n, MAX_HULLSLOTS])
		out("         the other %d cannot be built with VPA64 (build them in the planets.nu client).\n" % cut)
	elif n > 20:
		out("Your race can build %d hulls: truehull.dat has the first 20, VPA64NU.INI [TRUEHULL] all of them.\n" % n)

	# Load existing file if any
	var truehull := replicate(20 * 11, 0)
	var h := open_read("truehull.dat")
	if h == null:
		h = open_read(opt_root_dir + "/truehull.dat")
	if h:
		truehull = unpack("v*", h.read(20 * 11 * 2))

	# Merge race hulls
	var rh := LR(p_racehulls)
	if dead:
		return
	for i in 20:
		var pos := I((N(player) - 1) * 20 + i)
		var v: Variant = rh[i] if i < rh.size() else 0
		# Map ID > 105
		if N(v) > 105:
			out("Hull %s transformed to %s\n" % [S(v), state_get(v)])
			v = state_get(v)
		aset(truehull, pos, v)

	# Write
	var f := _open_or_die("truehull.dat")
	if f:
		f.p(pack("v*", truehull))
		f.close()


func make_race_name_file(parsed_reply: Variant) -> void:
	out("Making race.nm...\n")

	# Build the file; 0.4.45: a race that plays more than once: "The Feds 2"
	var full := PackedByteArray()
	var short := PackedByteArray()
	var adj := PackedByteArray()
	for i in range(1, 12):
		full.append_array(pack("A30", [rst_slot_name(parsed_reply, i, "name", 30)]))
		short.append_array(pack("A20", [rst_slot_name(parsed_reply, i, "shortname", 20)]))
		adj.append_array(pack("A12", [rst_slot_name(parsed_reply, i, "adjective", 12)]))

	# Write
	var f := _open_or_die("race.nm")
	if f:
		f.p(cat([full, short, adj]))
		f.close()


func make_result(parsed_reply: Variant, player: Variant, timestamp: String) -> void:
	var race := S(rst_map_owner_to_race(parsed_reply, player))
	var file_name := "player%s.rst" % race
	out("Making %s...\n" % file_name)

	# Create result file with stub header
	# Sections are:
	#   ships
	#   targets
	#   planets
	#   bases
	#   messages
	#   shipxy
	#   gen
	#   vcr
	#   kore
	#   skore
	var offsets := replicate(10, 0)
	var f := _open_or_die(file_name)
	if f == null:
		return
	rst_write_header(f, offsets)

	# Make file sections
	var ships := rst_pack_ships(parsed_reply, player)
	offsets[0] = f.tell() + 1
	f.p(ships)

	var targets := rst_pack_targets(parsed_reply, player)
	offsets[1] = f.tell() + 1
	f.p(targets)

	var planets := rst_pack_planets(parsed_reply, player)
	offsets[2] = f.tell() + 1
	f.p(planets)

	var bases := rst_pack_bases(parsed_reply, player)
	offsets[3] = f.tell() + 1
	f.p(bases)

	var msgs := rst_pack_messages(parsed_reply, player) + rst_synthesize_messages(parsed_reply, player)
	offsets[4] = f.tell() + 1
	rst_write_messages(f, msgs)

	var shipxy := rst_pack_ship_xy(parsed_reply, player)
	offsets[5] = f.tell() + 1
	f.p(shipxy)

	var gen := rst_pack_gen(parsed_reply, player, ships, planets, bases, timestamp)
	offsets[6] = f.tell() + 1
	f.p(gen)

	var vcrs := rst_pack_vcrs(parsed_reply, player)
	offsets[7] = f.tell() + 1
	f.p(vcrs)

	# Finish
	rst_write_header(f, offsets)
	f.close()

	var trn := "player%s.trn" % race
	if unlink(trn):
		out("Removed %s.\n" % trn)


func make_util_data(parsed_reply: Variant, player: Variant, timestamp: String) -> void:
	if dead:
		return
	var rst: Variant = G(parsed_reply, "rst")
	var race: Variant = rst_map_owner_to_race(parsed_reply, player)
	var file_name := "util%s.dat" % S(race)
	out("Making %s...\n" % file_name)

	var f := _open_or_die(file_name)
	if f == null:
		return
	util_write(f, 13, cat([timestamp, pack("vvCCV8A32", [
		G2(rst, "settings", "turn"),
		race,
		3, 0,       # claim to be Host 3.0
		0, 0, 0, 0, 0, 0, 0, 0,  # digests not filled in
		G2(rst, "settings", "name")])]))

	# Scores
	util_make_score(f, parsed_reply, "militaryscore", 1000, "Military Score (Nu)")
	util_make_score(f, parsed_reply, "inventoryscore", 1001, "Inventory Score (Nu)")
	util_make_score(f, parsed_reply, "prioritypoints", 2, "Build Points (Nu)")

	# Ion storms (FIXME: should place them in RST)
	for x: Variant in L(G(rst, "ionstorms")):
		util_write(f, 17, pack("v9", [G(x, "id"), G(x, "x"), G(x, "y"), G(x, "voltage"), G(x, "heading"), G(x, "warp"), G(x, "radius"),
			I(div(N(G(x, "voltage")) + 49, 50)),
			0 if T(G(x, "isgrowing")) else 1]))     # 0.4.27: VGAP3 1 = growing, planets.nu the other way round

	# Minefields
	for x: Variant in L(G(rst, "minefields")):
		# Only current fields. Old fields are managed by PCC.
		if N(G(x, "infoturn")) == N(G2(rst, "settings", "turn")):
			# ignored fields: friendlycode, radius
			util_write(f, 0, pack("vvvvVvvv", [G(x, "id"), G(x, "x"), G(x, "y"),
				rst_map_owner_to_race(parsed_reply, G(x, "ownerid")),
				G(x, "units"),
				1 if T(G(x, "isweb")) else 0,
				0, 2]))

	# Targets
	for ship: Variant in L(G(rst, "ships")):
		if N(G(ship, "ownerid")) != N(player):
			if N(G(ship, "hullid")) > 105:
				out("makeUtilData:  Ship %s mit hull %s already patched\n" % [S(G(ship, "id")), S(G(ship, "hullid"))])
			util_write(f, 10, pack("v7A20", [G(ship, "id"), rst_map_owner_to_race(parsed_reply, G(ship, "ownerid")),
				G(ship, "warp"), G(ship, "x"), G(ship, "y"), G(ship, "hullid"), G(ship, "heading"), G(ship, "name")]))

	# Allied bases
	for base: Variant in L(G(rst, "starbases")):
		# Since we're getting allied bases as well, we must filter here
		var base_owner: Variant = N(rst_get_base_owner(base, parsed_reply))
		if base_owner != 0 and base_owner != N(player):
			util_write(f, 11, pack("vv", [G(base, "planetid"), rst_map_owner_to_race(parsed_reply, base_owner)]))

	# Allied Planets
	# Since we're getting all planets, we must filter here
	for planet: Variant in L(G(rst, "planets")):
		var owner: Variant = N(G(planet, "ownerid"))
		if owner == N(player) or owner == 0:
			continue
		# 0.4.20: the owner as race; an unknown temperature (-1) as 101, which
		# VPA64 takes as "not known"
		var temp: Variant = G(planet, "temp")
		var clans: Variant = G(planet, "nativeclans")
		util_write(f, 12, pack("v5V8", [G(planet, "id"), rst_map_owner_to_race(parsed_reply, owner),
			temp if temp != null and N(temp) >= 0 else 101,
			65535 if clans != null and N(clans) < 0 else G(planet, "nativetype"),   # natives not known
			G(planet, "nativegovernment"), N(clans) * 100, G(planet, "neutronium"), G(planet, "tritanium"),
			G(planet, "duranium"), G(planet, "molybdenum"), N(G(planet, "clans")) * 100, G(planet, "supplies"), G(planet, "megacredits")]))
	#    --- Type 12 (allied planet) ---
	# +0     WORD    Planet Id
	# +2     WORD    Owner
	# +4     WORD    Temperature (0-100, actual value, not 100-F)
	# +6     WORD    Native race
	# +8     WORD    Native government
	#+10     DWORD   Natives (number of natives, not clans!)
	#+14   4 DWORDs  Mined minerals (N,T,D,M)
	#+30     DWORD   Colonists (number of colonists, not clans!)
	#+34     DWORD   Supplies
	#+38     DWORD   Money

	# 0.4.15: VPA64 4.1.1 draws the star clusters itself (VPA64NU.INI, [STARS]);
	# they are no longer written as Ufo (type 33); the loop of the original over
	# an empty list is therefore not needed here.

	# TODO: explosions. Problem is that PCC2 cannot yet display those.
	# TODO: enemy planet scans

	# Drop mines
	if T(state_get("dropmines")):
		make_drop_mines(f, parsed_reply, player)
	f.close()


func make_drop_mines(f: PerlFile, parsed_reply: Variant, player: Variant) -> void:
	var known_mines := {}
	var ndelete := 0

	# Generate list of known mines
	for x: Variant in L(G2(parsed_reply, "rst", "minefields")):
		known_mines[S(G(x, "id"))] = true

	# Open chart DB
	var cdb := "chart%s.cc" % S(player)
	var db := open_read(cdb)
	if db == null:
		return

	# Read header
	var header := db.read(16)
	if header.size() != 16:
		die_at(cdb + ": too short", 1229)
		return
	db.seek(unpack("A8vvvv", header)[2])

	# Read blocks
	while true:
		header = db.read(6)
		if header.size() != 6:
			break
		var h := unpack("vV", header)
		if h[1] > 1000000:
			out("ERROR: unable to parse chart database, impossible block size (%d)\n" % h[1])
			break
		var data := db.read(h[1])
		if h[0] == 4:
			# Minefields. 16 bytes per block.
			var pos := 0
			while pos + 16 <= data.size():
				var id := data.decode_u16(pos)
				if not known_mines.has(str(id)):
					# This field is known to PCC, but not to Nu, not even as an old one,
					# so delete it. It must have nonzero coordinates to be accepted by
					# PCC, and zero units to be recognized as a deletion.
					util_write(f, 0, pack("vvvvVv", [id, 1, 1, 1, 0, 0]))
					ndelete += 1
				pos += 16
	if ndelete:
		out("Wrote %d minefield deletions.\n" % ndelete)


######################################################################
#
#  UTIL.DAT creation
#
######################################################################

func util_write(f: PerlFile, type: int, data: PackedByteArray) -> void:
	f.p(pack("vv", [type, data.size()]))
	f.p(data)


#--- Type 51 (Player Score) [PHost 3.4d / 4.0+] ---
# +0  50 BYTEs   Name; player-readable description of this score.
#+50     WORD    Identifier
#                 1      Per-game Score. This is intended to be used by
#                        the "main" scoring program in use for this game
#                        to report "the score".
#                 2      Build points (PAL / PBP)
#                 3      Minefields allowed
#                 4      Minefields laid
#                 5..99  reserved
#                 100+   available
#                 1000   (c2nu) Military Score
#                 1001   (c2nu) Inventory Score
#+52     WORD    Turns-over-limit required to win, -1 if not known.
#+54     DWORD   Win limit, -1 if none
#+58  11 DWORDs  Scores for each player. -1 if not known.

func util_make_score(f: PerlFile, parsed_reply: Variant, key: String, util_id: int, util_name: String) -> void:
	var scores := replicate(11, -1)
	for x: Variant in L(G2(parsed_reply, "rst", "scores")):
		var slot := I(rst_map_owner_to_race(parsed_reply, G(x, "ownerid")))
		if slot >= 1 and slot <= 11:
			aset(scores, slot - 1, G(x, key))
	util_write(f, 51, pack("A50vvVV11", [util_name, util_id, -1, -1] + scores))


# Write a single file
func unp_write_file(fname: String, parts: Array) -> void:
	out("Making %s...\n" % fname)
	var f := _open_or_die(fname)
	if f:
		f.p(cat(parts))
		f.close()


# Write messages
func unp_write_messages(fname: String, msgs: Array) -> void:
	# Create file
	out("Making %s...\n" % fname)
	var f := _open_or_die(fname)
	if f == null:
		return

	# Header, then messages
	var header := pv(msgs.size())
	var pos := msgs.size() * 6 + 2
	for x: PackedByteArray in msgs:
		header.append_array(pack("Vv", [pos + 1, x.size()]))
		pos += x.size()
	f.p(cat([header] + msgs))
	f.close()
