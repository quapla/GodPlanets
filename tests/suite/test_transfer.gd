# GodPlanet (C) 2026 by Steffen Frey.
# This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
# If a copy of the MPL was not distributed with this file, You can obtain one at
# https://mozilla.org/MPL/2.0/.
extends SceneTree
## 1.0.29: export and import of a game: nothing secret goes out, nothing is replaced

var fails := 0

func eq(a: Variant, b: Variant, what: String) -> void:
	if a != b:
		fails += 1
		print("FAIL ", what, ": ", a, " instead of ", b)


func put(p: String, t: String) -> void:
	DirAccess.make_dir_recursive_absolute(p.get_base_dir())
	var f := FileAccess.open(p, FileAccess.WRITE)
	f.store_string(t)
	f.close()


func _initialize() -> void:
	await process_frame
	var S: Node = root.get_node("Suite")
	var M: GDScript = load("res://suite/scripts/main.gd")
	S.create_ini("DE")
	S.ini.put("Global", "AutoCheckMinutes", "0")
	S.reload()
	while S.games.size() > 0:			# only our own game
		S.ini.put("Global", "Count", "0")
		S.reload()
	S.add_game({"dir": "XFER", "title": "Mein Spiel", "host": "NU", "hostid": "4711", "player": 7})
	S.ini.put("Game1", "HostTime", "03:45")
	S.reload()
	var g: Dictionary = S.games[0]
	var d: String = S.game_path(g)
	for n in ["SHIP7.DAT", "VPA64_7.DB", "sub/notes.txt"]:
		put(d.path_join(n), "data " + n)
	var secret := ["c2nu.ini", "c2nu.bak", "C2NU.INI.old", "c2connect.ini", "c2rst.txt", "c2rst_backup_7_003.txt", "c2trn.txt", "c2sent.txt", "ARCH/zug1.zip", "ARCH/c2nu.ini", "startup.zip", "FIZZ.BIN", "REG.KEY", "PLAYER7.TRN", "PLANETS.EXE"]
	for n in secret:
		put(d.path_join(n), "SECRET")
	for reg in [false, true]:
		var zn: String = S.base_dir + "out%s.zip" % reg
		var n: int = M.export_game(g, zn, reg)
		eq(n, 7 if reg else 3, "number of files, registration %s" % reg)
		var z := ZIPReader.new()
		eq(z.open(zn), OK, "ZIP opens")
		var bad := []
		for f in z.get_files():
			if z.read_file(f).get_string_from_utf8().find("SECRET") >= 0:
				bad.append(f)
		bad.sort()
		eq(bad, ["game/FIZZ.BIN", "game/PLANETS.EXE", "game/PLAYER7.TRN", "game/REG.KEY"] if reg else [], "secret files")
		z.close()
	var m: Node = M.new()
	root.add_child(m)
	await process_frame
	# the folder is there: asked, then created as XFER-2; the old one stays
	m.import_file(S.base_dir + "outfalse.zip")
	await process_frame
	await process_frame
	for c in m.get_children():
		if c is ConfirmationDialog:
			c.confirmed.emit()
	for i in 5:
		await process_frame
	eq(S.games.size(), 2, "games after the import")
	if S.games.size() == 2:
		var h: Dictionary = S.games[1]
		eq([h["dir"], h["title"], h["host"], h["hostid"], h["player"], h["host_time"]], ["XFER-2", "Mein Spiel (2)", "NU", "4711", 7, "03:45"], "entry in the list")
		eq(FileAccess.get_file_as_string(S.game_path(h).path_join("sub/notes.txt")), "data sub/notes.txt", "file in a folder")
		eq(DirAccess.dir_exists_absolute(S.game_path(h).path_join("ARCH")), false, "no ARCH")
		eq(S.has_access(h), false, "no access")
	eq(FileAccess.get_file_as_string(d.path_join("c2nu.ini")), "SECRET", "old game untouched")
	# paths that lead out of the folder
	var zp := ZIPPacker.new()
	zp.open(S.base_dir + "evil.zip")
	for n in ["../x.txt", "/abs.txt", "C:/y.txt", "a/ok.txt"]:
		zp.start_file(n)
		zp.write_file("1".to_utf8_buffer())
		zp.close_file()
	zp.close()
	var zr := ZIPReader.new()
	zr.open(S.base_dir + "evil.zip")
	eq(M.read_transfer(zr), {"info": {}, "names": {"a/ok.txt": "ok.txt"}}, "only names inside the folder")
	zr.close()
	# a game of THost or PHost takes the shared files along, one of planets.nu does not (counted above)
	put(S.base_dir + "vpa64/planet.nm", "names")
	put(S.base_dir + "PLANET.NM", "older")
	put(S.base_dir + "HULLSPEC.DAT", "hulls")
	put(S.base_dir + "vpa64/RACE.NM", "races")
	S.add_game({"dir": "XFILE", "title": "T", "host": "FILE", "hostid": "", "player": 3})
	S.reload()
	var fg: Dictionary = S.games[S.games.size() - 1]
	put(S.game_path(fg).path_join("race.nm"), "own races")
	eq(M.export_game(fg, S.base_dir + "file.zip", false), 3, "files with the shared ones")
	var zf := ZIPReader.new()
	zf.open(S.base_dir + "file.zip")
	eq([zf.read_file("game/planet.nm").get_string_from_utf8(), zf.read_file("game/HULLSPEC.DAT").get_string_from_utf8(), zf.read_file("game/race.nm").get_string_from_utf8()], ["names", "hulls", "own races"], "shared files")
	zf.close()
	print("fails: ", fails)
	quit(1 if fails else 0)
