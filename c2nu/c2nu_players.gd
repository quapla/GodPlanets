# c2nu_players.gd - command players: public profiles (VPA64PLAYERS.INI)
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
extends "res://c2nu/c2nu_maketurn.gd"

# planets.nu 'countryid' - the classic alphabetic country list
# (73 France, 80 Germany, 227 Ukraine, 229 United Kingdom, 230 United States)
const PL_COUNTRIES := [
	"", "Afghanistan", "Albania", "Algeria", "American Samoa", "Andorra", "Angola", "Anguilla", "Antarctica",
	"Antigua and Barbuda", "Argentina", "Armenia", "Aruba", "Australia", "Austria", "Azerbaijan", "Bahamas",
	"Bahrain", "Bangladesh", "Barbados", "Belarus", "Belgium", "Belize", "Benin", "Bermuda", "Bhutan", "Bolivia",
	"Bosnia and Herzegovina", "Botswana", "Bouvet Island", "Brazil", "British Indian Ocean Territory", "Brunei",
	"Bulgaria", "Burkina Faso", "Burundi", "Cambodia", "Cameroon", "Canada", "Cape Verde", "Cayman Islands",
	"Central African Republic", "Chad", "Chile", "China", "Christmas Island", "Cocos Islands", "Colombia",
	"Comoros", "Congo", "Congo (DR)", "Cook Islands", "Costa Rica", "Cote d'Ivoire", "Croatia", "Cuba", "Cyprus",
	"Czech Republic", "Denmark", "Djibouti", "Dominica", "Dominican Republic", "Ecuador", "Egypt", "El Salvador",
	"Equatorial Guinea", "Eritrea", "Estonia", "Ethiopia", "Falkland Islands", "Faroe Islands", "Fiji", "Finland",
	"France", "French Guiana", "French Polynesia", "French Southern Territories", "Gabon", "Gambia", "Georgia",
	"Germany", "Ghana", "Gibraltar", "Greece", "Greenland", "Grenada", "Guadeloupe", "Guam", "Guatemala",
	"Guernsey", "Guinea", "Guinea-Bissau", "Guyana", "Haiti", "Heard and McDonald Islands", "Holy See", "Honduras",
	"Hong Kong", "Hungary", "Iceland", "India", "Indonesia", "Iran", "Iraq", "Ireland", "Isle of Man", "Israel",
	"Italy", "Jamaica", "Japan", "Jersey", "Jordan", "Kazakhstan", "Kenya", "Kiribati", "Korea (North)",
	"Korea (South)", "Kuwait", "Kyrgyzstan", "Laos", "Latvia", "Lebanon", "Lesotho", "Liberia", "Libya",
	"Liechtenstein", "Lithuania", "Luxembourg", "Macau", "Macedonia", "Madagascar", "Malawi", "Malaysia",
	"Maldives", "Mali", "Malta", "Marshall Islands", "Martinique", "Mauritania", "Mauritius", "Mayotte", "Mexico",
	"Micronesia", "Moldova", "Monaco", "Mongolia", "Montenegro", "Montserrat", "Morocco", "Mozambique", "Myanmar",
	"Namibia", "Nauru", "Nepal", "Netherlands", "Netherlands Antilles", "New Caledonia", "New Zealand", "Nicaragua",
	"Niger", "Nigeria", "Niue", "Norfolk Island", "Northern Mariana Islands", "Norway", "Oman", "Pakistan", "Palau",
	"Palestinian Territory", "Panama", "Papua New Guinea", "Paraguay", "Peru", "Philippines", "Pitcairn", "Poland",
	"Portugal", "Puerto Rico", "Qatar", "Reunion", "Romania", "Russia", "Rwanda", "Saint Helena",
	"Saint Kitts and Nevis", "Saint Lucia", "Saint Pierre and Miquelon", "Saint Vincent and the Grenadines",
	"Samoa", "San Marino", "Sao Tome and Principe", "Saudi Arabia", "Senegal", "Serbia", "Seychelles",
	"Sierra Leone", "Singapore", "Slovakia", "Slovenia", "Solomon Islands", "Somalia", "South Africa",
	"South Georgia", "Spain", "Sri Lanka", "Sudan", "Suriname", "Svalbard and Jan Mayen", "Swaziland", "Sweden",
	"Switzerland", "Syria", "Taiwan", "Tajikistan", "Tanzania", "Thailand", "Timor-Leste", "Togo", "Tokelau",
	"Tonga", "Trinidad and Tobago", "Tunisia", "Turkey", "Turkmenistan", "Turks and Caicos Islands", "Tuvalu",
	"Uganda", "Ukraine", "United Arab Emirates", "United Kingdom", "United States", "US Minor Outlying Islands",
	"Uruguay", "Uzbekistan", "Vanuatu", "Venezuela", "Vietnam", "Virgin Islands (British)", "Virgin Islands (US)",
	"Wallis and Futuna", "Western Sahara", "Yemen", "Zambia", "Zimbabwe"]

# main time zone of a country (winter time); several zones as a range
const PL_TZ := {
	"Argentina": "UTC-3", "Australia": "UTC+8..+10", "Austria": "UTC+1", "Belarus": "UTC+3", "Belgium": "UTC+1",
	"Brazil": "UTC-3", "Bulgaria": "UTC+2", "Canada": "UTC-3.5..-8", "Chile": "UTC-3", "China": "UTC+8",
	"Croatia": "UTC+1", "Czech Republic": "UTC+1", "Denmark": "UTC+1", "Estonia": "UTC+2", "Finland": "UTC+2",
	"France": "UTC+1", "Germany": "UTC+1", "Greece": "UTC+2", "Hungary": "UTC+1", "Iceland": "UTC+0",
	"India": "UTC+5:30", "Ireland": "UTC+0", "Israel": "UTC+2", "Italy": "UTC+1", "Japan": "UTC+9",
	"Korea (South)": "UTC+9", "Latvia": "UTC+2", "Lithuania": "UTC+2", "Luxembourg": "UTC+1", "Mexico": "UTC-6",
	"Netherlands": "UTC+1", "New Zealand": "UTC+12", "Norway": "UTC+1", "Poland": "UTC+1", "Portugal": "UTC+0",
	"Romania": "UTC+2", "Russia": "UTC+2..+12", "Serbia": "UTC+1", "Singapore": "UTC+8", "Slovakia": "UTC+1",
	"Slovenia": "UTC+1", "South Africa": "UTC+2", "Spain": "UTC+1", "Sweden": "UTC+1", "Switzerland": "UTC+1",
	"Taiwan": "UTC+8", "Turkey": "UTC+3", "Ukraine": "UTC+2", "United Kingdom": "UTC+0",
	"United States": "UTC-5..-10"}

var pl_last_hist: Variant = null
var pl_answers := 0                     # 0.4.43
var pl_asked := 0


func pl_get(path: String) -> Variant:
	var reply := http_call("GET " + path + " HTTP/1.0\n", "", true)
	if dead or N(reply["STATUS"]) != 200:                # 0.4.43
		return null
	var r: Variant = json_try(reply["BODY"])
	return r if is_hash(r) else null


func pl_days(a: String, b: String) -> int:
	# days between two dates "YYYY-MM-DD"
	var t := []
	for d: String in [a, b]:
		var r := m(d, "^(\\d+)-(\\d+)-(\\d+)")
		if r == null or r.get_string(1).to_int() < 1970:
			return 0
		t.append(Time.get_unix_time_from_datetime_dict({"year": r.get_string(1).to_int(), "month": r.get_string(2).to_int(),
			"day": r.get_string(3).to_int(), "hour": 12, "minute": 0, "second": 0}))
	return int((t[1] - t[0]) / 86400.0 + 0.5)


func pl_clean(v: Variant) -> String:
	var s := rs(S(v), "[\\r\\n;=]", " ")
	s = rs(s, "[^\\x20-\\x7e]", "?")
	return rs(s, "^\\s+|\\s+$", "")


# 0.4.33: the games one has played together with another player (both
# histories), oldest first: "gameid,year,state,myrace,myrank,hisrace,hisrank,slots,name"
func pl_together(mine: Array, his: Array, skip: Variant) -> Array:
	var mm := {}
	for e: Variant in mine:
		var id: Variant = O(G(e, "gameid"), G(e["game"], "id") if is_hash(e.get("game")) else 0)
		if T(id):
			mm[S(id)] = e
	var t := []
	for e: Variant in his:
		var g: Dictionary = e["game"] if is_hash(G(e, "game")) else {}
		var id: Variant = O(O(G(e, "gameid"), g.get("id")), 0)
		if not T(id) or N(id) == N(skip) or not mm.has(S(id)):
			continue
		var me: Dictionary = mm[S(id)]
		var gs: Variant = N(g.get("status"))
		var state := "finished"
		if N(me.get("status")) == 2:
			state = "idropped"
		elif N(e.get("status")) == 2:
			state = "hedropped"
		elif gs == 1 or gs == 2:
			state = "running"
		var year := S(O(O(me.get("datejoined"), e.get("datejoined")), "")).substr(0, 4)
		t.append([S(O(me.get("datejoined"), "")), join_(",", [id, year, state, O(me.get("raceid"), 0), O(me.get("finishrank"), 0),
			O(e.get("raceid"), 0), O(e.get("finishrank"), 0), O(g.get("slots"), 0), pl_clean(g.get("name"))])])
	return sort_stable(t, func(a: Array, b: Array) -> int: return cmp_str(a[0], b[0])).map(func(x: Array) -> String: return x[1])


func pl_profile(name: String, race: Variant, today: String) -> Array:
	# one player: returns the lines of his section (without the header)
	var l := ["Name = " + pl_clean(name), "Race = " + S(race)]
	var p: Variant = pl_get("/account/loadprofile?username=" + http_escape(cp437_to_utf8(name)))   # 0.4.36
	if p != null and T(p.get("success")):
		pl_answers += 1               # 0.4.43
	if p == null or not T(p.get("success")) or not is_hash(p.get("account")) or not T(p["account"].get("id")):
		l.append("Error = no profile")
		return l
	var acc: Dictionary = p["account"]
	sleep_(1)
	var h: Variant = pl_get("/account/history?accountid=" + S(acc["id"]))
	var hist: Array = h["history"] if h != null and is_array(h.get("history")) else []
	pl_last_hist = hist                # 0.4.33: for the games played together

	var country := ""
	if T(acc.get("countryid")) and N(acc["countryid"]) < PL_COUNTRIES.size():
		country = PL_COUNTRIES[I(acc["countryid"])]
	var seen := S(O(acc.get("lastactivity"), "")).substr(0, 10)
	var turns: Variant = O(acc.get("turns"), 0)
	var missed: Variant = O(acc.get("turnsmissed"), 0)
	l.append_array(["Country = " + country, "Tz = " + S(PL_TZ.get(country)),
		"Joined = " + S(O(acc.get("dateadded"), "")).substr(0, 10),
		"LastSeen = " + seen, "Turns = " + S(turns), "Missed = " + S(missed),
		"Title = " + pl_clean(acc.get("_title"))])

	var fin := 0; var drop := 0; var run_ := 0; var wins := 0; var pod := 0; var pn := 0
	var psum := 0.0
	var rg := 0; var rf_ := 0; var rw := 0
	var rbest: Variant = 0
	var glines := []
	for e: Variant in sort_stable(hist, func(a: Variant, b: Variant) -> int:
			return cmp_str(S(O(G(b, "datejoined"), "")), S(O(G(a, "datejoined"), "")))):
		var g: Dictionary = e["game"] if is_hash(G(e, "game")) else {}
		var gs: Variant = N(g.get("status"))
		var rank: Variant = O(e.get("finishrank"), 0)
		var slots: Variant = O(g.get("slots"), 0)
		var state := "ended"
		if N(e.get("status")) == 2:
			drop += 1
			state = "dropped"
		elif gs == 1 or gs == 2:
			run_ += 1
			state = "running"
		elif gs == 3 and N(rank) > 0:
			fin += 1
			state = "finished"
			if N(rank) == 1:
				wins += 1
			if N(rank) <= 3:
				pod += 1
			if N(slots) > 1:
				psum += clampf(div(100 * (N(slots) - N(rank)), N(slots) - 1), 0, 100)
				pn += 1
		if N(e.get("raceid")) == N(race):
			rg += 1
			if state == "finished":
				rf_ += 1
				if N(rank) == 1:
					rw += 1
				if N(rbest) == 0 or N(rank) < N(rbest):
					rbest = rank
		if glines.size() < 12:
			glines.append(join_(",", [O(O(g.get("id"), e.get("gameid")), 0), O(e.get("raceid"), 0), state,
				rank, slots, O(g.get("turn"), 0), pl_clean(g.get("name"))]))
	l.append_array(["Games = %d" % hist.size(), "Finished = %d" % fin, "Dropped = %d" % drop, "Running = %d" % run_,
		"Wins = %d" % wins, "Podium = %d" % pod, "AvgPlace = %d" % (int(psum / pn + 0.5) if pn else 0),
		"RaceGames = %d" % rg, "RaceFinished = %d" % rf_, "RaceBest = " + S(rbest), "RaceWins = %d" % rw])

	# stars
	var nt: Variant = N(turns)
	var ex := 0 if nt < 300 else (1 if nt < 1000 else (2 if nt < 3000 else 3))
	var skill := 0
	if fin >= 3:
		var q := div(pod, fin)
		if q >= 0.6:
			skill += 2
		elif q >= 0.35:
			skill += 1
		if div(wins, fin) >= 0.3:
			skill += 1
		skill = mini(skill, 2)
	var mp := div(100 * N(missed), nt) if T(turns) else 0.0
	var stars := clampi(1 + ex + skill - (1 if mp > 5 or drop >= 2 else 0), 1, 5)

	# verdict
	var v := [["Newcomer", "Some experience", "Experienced", "Veteran"][ex]]
	v.append("very reliable" if mp < 2 else ("reliable" if mp < 5 else "misses turns"))
	if drop >= 2:
		v.append("%d drops" % drop)
	var d := pl_days(seen, today)
	v.append("active today" if d <= 0 else ("active" if d <= 3 else ("seen %d days ago" % d if d <= 10 else "inactive %d days" % d)))
	v.append("new to this race" if rf_ == 0 else ("won with this race" if rw > 0 else "this race: best " + S(rbest)))
	l.append_array(["Stars = %d" % stars, "Verdict = " + join_(", ", v).substr(0, 70)])
	for i in glines.size():
		l.append("G%d = %s" % [i + 1, glines[i]])
	return l


# GodPlanets 1.0.35: who came and went in a game (public /game/loadevents): [turn, "in" | "out", name, slot, account]; oldest first.
# Kinds: 3 joined, 8 resigned, 10 dropped, 7 a slot is dead.  Very old games have no "joined"
func pl_events(gid: Variant) -> Variant:
	var r: Variant = pl_get("/game/loadevents?gameid=" + S(gid))
	if r == null or not is_array(r.get("events")):
		return null
	var t := []
	for e: Variant in r["events"]:
		if not is_hash(e):
			continue
		var k := I(O(e.get("eventtype"), 0))
		var w := m(S(e.get("description")), "^(.*?) has (?:joined|resigned|been dropped)")
		if k == 7:
			t.append([I(O(e.get("turn"), 0)), "dead", "", I(O(e.get("playerid"), 0)), 0, I(O(e.get("id"), 0))])
		elif (k == 3 or k == 8 or k == 10) and w != null:
			t.append([I(O(e.get("turn"), 0)), "in" if k == 3 else "out", w.get_string(1), I(O(e.get("playerid"), 0)), I(O(e.get("accountid"), 0)), I(O(e.get("id"), 0))])
	return sort_stable(t, func(a: Array, b: Array) -> int: return a[5] - b[5])


# the turns in which a player was in the game: [[from, to], ...]
func pl_stay(ev: Array, name: String, last: int) -> Array:
	var t := []
	var slot := 0
	var from := 0
	for e: Array in ev:
		if e[1] == "in" and e[2].to_lower() == name.to_lower():
			from = maxi(e[0], 1)
			slot = e[3]
		elif (e[1] == "out" and e[2].to_lower() == name.to_lower()) or (e[1] == "dead" and slot > 0 and e[3] == slot):
			if e[0] > 1:                 # before the start he only looked in
				t.append([maxi(from, 1), e[0]])
			from = 0
			slot = 0
	if slot > 0 and last >= from:
		t.append([from, last])
	elif t.is_empty() and not ev.any(func(e: Array) -> bool: return e[2].to_lower() == name.to_lower()):
		t.append([1, last])              # nothing known about him: from start to end
	return t


# "together A B": the turns in which both were in their common games; asked for in VPA64 (P, W, T).  Games already asked
# for are not fetched again: VPA64TURNS.INI keeps them
func do_together(a: String, b: String) -> void:
	var pairs := read_file("VPA64PAIRS.INI") if file_exists("VPA64PAIRS.INI") else ""
	var old := read_file("VPA64TURNS.INI") if file_exists("VPA64TURNS.INI") else ""
	var names := {}
	var games := []
	for l: String in split_("\\r?\\n", pairs):
		var r := m(l, "^name\\.(\\w+) = (.*)$")
		if r != null:
			names[r.get_string(1)] = r.get_string(2)
		r = m(l, "^(\\w+)\\.(\\w+)\\.\\d+ = (\\d+)\\|(\\d+),")
		if r != null and ((r.get_string(1) == a and r.get_string(2) == b) or (r.get_string(1) == b and r.get_string(2) == a)):
			games.append([r.get_string(4), r.get_string(3).to_int()])
	if games.is_empty() or not names.has(a) or not names.has(b):
		die_("No games of %s and %s in VPA64PAIRS.INI\n" % [a, b])
		return
	var key := "%s.%s." % [names[a].to_lower(), names[b].to_lower()]
	var yek := "%s.%s." % [names[b].to_lower(), names[a].to_lower()]
	var add := ""
	var n := 0
	for g: Array in games:
		if old.contains("\n" + key + g[0] + " = ") or old.contains("\n" + yek + g[0] + " = "):
			continue
		n += 1
		if n > 60:
			break
		if n > 1:
			sleep_(1)
		out("Game %s...\n" % g[0])
		var ev: Variant = pl_events(g[0])
		if dead:
			return
		if ev == null:
			continue
		var last: int = g[1]
		for e: Array in ev:
			last = maxi(last, e[0])
		var both := 0
		var sa := pl_stay(ev, names[a], last)
		var sb := pl_stay(ev, names[b], last)
		for x: Array in sa:
			for y: Array in sb:
				both += maxi(0, mini(x[1], y[1]) - maxi(x[0], y[0]) + 1)
		add += key + g[0] + " = %d,%d" % [both, last] + NL
	var f := open_write("VPA64TURNS.INI")
	if f == null:
		die_("Cannot write VPA64TURNS.INI: %s\n" % strerror())
		return
	f.p(old if old != "" else "; turns in which two players were in a game together: name.name.game = turns,turns of the game" + NL)
	f.p(add)
	f.close()
	out("VPA64TURNS.INI written.\n")


# VPA64PAIRS.INI: the games of every pair, and the players who have left this game
func pl_write_pairs(rst: Dictionary, parsed_reply: Variant, sec: Array, hist: Dictionary, gid: Variant) -> void:
	var o := ["; games that two players have had together - written by c2nu.pl %s players" % VERSION, "[NAMES]"]
	var who := []                        # [key, name, history]
	for s: Array in sec:
		if hist.has(s[0]):
			who.append([S(pl_key(parsed_reply, s[0])), S(s[1][0]).trim_prefix("Name = "), hist[s[0]]])
	var here := sec.map(func(s: Array) -> String: return S(s[1][0]).trim_prefix("Name = ").to_lower())
	var gone := {}
	var ev: Variant = pl_events(gid) if T(gid) and not who.is_empty() else null
	for e: Array in (ev if ev != null else []):
		if e[1] == "out" and e[0] > 1 and e[4] > 0 and not here.has(e[2].to_lower()):
			gone[e[2]] = e
		elif e[1] == "in":
			gone.erase(e[2])
	var n := 0
	var left := []
	for name: String in gone:
		n += 1
		if n > 9:
			break
		sleep_(1)
		out("Former player %s...\n" % name)
		var h: Variant = pl_get("/account/history?accountid=" + str(gone[name][4]))
		if dead:
			return
		var p: Variant = asearch(G(rst, "players"), "id", gone[name][3])
		who.append(["x%d" % n, pl_clean(name), h["history"] if h != null and is_array(h.get("history")) else []])
		left.append("x%d = %s,%d" % [n, S(pl_key(parsed_reply, gone[name][3])) if p != null else "0", gone[name][0]])
	for w: Array in who:
		o.append("name.%s = %s" % [w[0], w[1]])
	o.append_array(["; former player = number of his successor or 0, turn in which he left", "[FORMER]"])
	o.append_array(left)
	o.append_array(["; a.b.n = turn|game,year,state,race of a,place of a,race of b,place of b,players,name", "[PAIRS]"])
	for i in who.size():
		for k in range(i + 1, who.size()):
			var turn := {}
			for e: Variant in who[k][2]:
				var g: Dictionary = e["game"] if is_hash(G(e, "game")) else {}
				turn[S(O(O(G(e, "gameid"), g.get("id")), 0))] = I(O(g.get("turn"), 0))
			var t := pl_together(who[i][2], who[k][2], gid)
			for q in mini(t.size(), 99):
				o.append("%s.%s.%d = %d|%s" % [who[i][0], who[k][0], q + 1, turn.get(split_(",", t[q])[0], 0), t[q]])
	var f := open_write("VPA64PAIRS.INI")
	if f == null:
		out("WARNING: cannot write VPA64PAIRS.INI: %s\n" % strerror())
		return
	f.p(join_(NL, o) + NL)
	f.close()


func do_players() -> void:
	var parsed_reply: Variant = json_parse(read_file(opt_rst))
	if dead:
		return
	var rst: Variant = G(parsed_reply, "rst")
	if not is_hash(rst):
		die_("No result in %s\n" % opt_rst)
		return
	pl_asked = 0
	pl_answers = 0
	var today := Time.get_date_string_from_system(true)
	var gid: Variant = O(G2(rst, "game", "id"), 0)
	var o := ["; VPA64 player profiles from planets.nu - written by c2nu.pl %s players" % VERSION,
		"; public profile data only; update: VPA64 Suite (or perl c2nu.pl players)",
		"[INFO]", "Date = " + today, "Game = " + S(gid), ""]
	var first := true
	var sec := []
	var hist := {}
	var myid: Variant = O(G2(rst, "player", "id"), 0)
	for p: Variant in sort_by(L(O(rst.get("players"), [])), "id"):
		var name := S(G(p, "username"))
		var race: Variant = O(G(p, "raceid"), 0)
		var l: Array
		if name == "" or m(name, "(?i)^dead"):
			l = ["Name = " + pl_clean(name), "Race = " + S(race), "Error = no player"]
		else:
			if not first:
				sleep_(1)
			first = false
			out("Profile of %s...\n" % name)
			pl_last_hist = null
			pl_asked += 1
			l = pl_profile(name, race, today)
			if dead:
				return
			if pl_last_hist != null:
				hist[S(p["id"])] = pl_last_hist
		sec.append([S(G(p, "id")), l])
	# 0.4.43: not one valid answer: an error, the old file stays
	if pl_asked and not pl_answers:
		http_fail("no valid answer for any player - VPA64PLAYERS.INI not changed")
		return
	# GodPlanets 1.0.22: who of them knows whom: "player:games" with C championship, M melee, T team game
	var knows := {}
	for s: Array in sec:
		var l := []
		for q: Array in sec:
			if s[0] == q[0] or not hist.has(s[0]) or not hist.has(q[0]):
				continue
			var t := pl_together(hist[s[0]], hist[q[0]], gid)
			if t.is_empty():
				continue
			var kinds := ""
			for k: Array in [["C", "(?i)championship"], ["M", "(?i)melee"], ["T", "(?i)\\bteams?\\b"]]:
				if t.any(func(x: String) -> bool: return m(join_(",", split_(",", x).slice(8)), k[1]) != null):
					kinds += k[0]
			l.append("%s:%d%s" % [S(pl_key(parsed_reply, q[0])), t.size(), kinds])
		knows[s[0]] = join_(",", l)
	# 0.4.33: the games played together with each of the others
	for s: Array in sec:
		var id: String = s[0]
		if N(id) != N(myid) and hist.has(id) and hist.has(S(myid)):
			var t := pl_together(hist[S(myid)], hist[id], gid)
			s[1].append("Together = %d" % t.size())
			for i in t.size():
				s[1].append("T%d = %s" % [i + 1, t[i]])
		if hist.has(id):
			s[1].append("Knows = " + knows[id])
		o.append("[" + S(pl_key(parsed_reply, id)) + "]")
		o.append_array(s[1])
		o.append("")
	var f := open_write("VPA64PLAYERS.INI")
	if f == null:
		die_("Cannot write VPA64PLAYERS.INI: %s\n" % strerror())
		return
	f.p(join_(NL, o) + NL)
	f.close()
	out("VPA64PLAYERS.INI written.\n")
	pl_write_pairs(rst, parsed_reply, sec, hist, gid)       # GodPlanets 1.0.35
