# Test cases; executed by compare.py (uses gen, dumps, scenario, API ...)
import random


def rst_file(**k):
    return dumps(gen(**k))


def ini(race=None, extra=""):
    return ("# comment\n\napi=http://127.0.0.1:%d\nuser=tester\napikey=key+1&2 3%%\ngameid=12345\n%s" % (PORT, extra)).encode()


def race_of(d):
    return d["rst"]["player"]["raceid"]


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def orders(race, seed, build=20):
    """Changes the game files as a player would do."""
    def f(d):
        r = random.Random(seed)
        p = "%s/ship%d.dat" % (d, race)
        b = bytearray(open(p, "rb").read())
        for i in range(u16(b, 0)):
            o = 2 + 107 * i
            k = r.randint(0, 11)
            w = lambda n, v: struct.pack_into("<H", b, o + n, v & 0xFFFF)
            for t in range(75, 103, 2):
                if k not in (4, 5, 6, 7, 8, 9):
                    w(t, 0)
            if k == 0:
                b[o + 45:o + 65] = b"New name \x81\x84\xe1|&".ljust(20)
            elif k == 1:
                w(33, r.choice([1, 4, 8, 16, 19, 26])); w(103, 33); w(37, 44)
            elif k == 2:
                w(33, 901 + r.choice([3, 6, 15, 25])); w(37, 123)
            elif k == 3:
                w(9, -5); w(11, 7); w(7, 9); w(35, r.randint(0, 12))
            elif k == 4:
                w(29, 0)
            elif k in (5, 6):      # unload / jettison
                w(75, 12); w(87, r.choice([0, 7])); w(89, 0)
                for t in range(89, 103, 2):
                    w(t, 0)
            elif k == 7:           # transfer
                for t in range(75, 89, 2):
                    w(t, 0)
                w(89, 5); w(101, 9)
            elif k == 8:
                w(79, 1); w(89, 1)
            elif k == 9:
                w(73, u16(b, o + 73)); w(105, 99)
        open(p, "wb").write(b)
        p = "%s/pdata%d.dat" % (d, race)
        b = bytearray(open(p, "rb").read())
        for i in range(u16(b, 0)):
            o = 2 + 85 * i
            if r.randint(0, 1):
                struct.pack_into("<HHH", b, o + 7, r.randint(0, 99), r.randint(0, 99), r.randint(0, 99))
                struct.pack_into("<I", b, o + 33, r.randint(0, 500))
                b[o + 4:o + 7] = r.choice([b"a&b", b"\x81 1", b"NUK"])
                struct.pack_into("<H", b, o + 83, r.randint(0, 1))
        open(p, "wb").write(b)
        p = "%s/bdata%d.dat" % (d, race)
        b = bytearray(open(p, "rb").read())
        for i in range(u16(b, 0)):
            o = 2 + 156 * i
            for n in range(2, 78):
                if r.randint(0, 3) == 0 and n != 1 and n < 71:
                    struct.pack_into("<H", b, o + 2 * n, r.randint(0, 40))
            struct.pack_into("<H", b, o + 2 * 71, r.choice([0, 1, build]))
        open(p, "wb").write(b)
        p = "%s/VPA64BASE%d.INI" % (d, race)
        s = open(p, "rb").read()
        s = re.sub(rb"(?m)^(\d+)=(\d+),(\d+)\r", lambda m: m[1] + b"=" + str(int(m[2]) + 2).encode() + b"," + str(int(m[3]) + 5).encode() + b"\r", s, count=1)
        s = re.sub(rb"(\[HULLNOW\]\r\n\d+=)\d+,\d+", rb"\g<1>7, 8", s)
        open(p, "wb").write(s)
    return f


def outbox(race, msgs, broken=False):
    enc = lambda t: bytes(26 if c == 10 else (c + 13) & 255 for c in t)
    head = struct.pack("<H", len(msgs) + (2 if broken else 0))
    pos = 2 + 10 * len(msgs) + 1
    body = b""
    for to, t in msgs:
        e = enc(t)
        head += struct.pack("<IHHH", pos, len(e), race, to)
        pos += len(e)
        body += e
    return ("put", "mess%d.dat" % race, head + body)


def chartdb(player, ids):
    blk = lambda t, d: struct.pack("<HI", t, len(d)) + d
    mines = b"".join(struct.pack("<8H", i, 1, 2, 3, 4, 5, 6, 7) for i in ids)
    return ("put", "chart%d.cc" % player, struct.pack("<8sHHHH", b"CCchart0", 1, 20, 0, 0) + b"xxxx" + blk(1, b"abc") + blk(4, mines + b"zz") + blk(9, b"") + b"\1")


C = "c2nu"
K = "c2connect"
OK = ("web", "game_save", b'{"success":true}')

# ---- options, help, status, errors -------------------------------------------------
scenario("options", [
    (C, "help"), (C, "--help"), (C,), (C, "nonsense"), (C, "status"),
    (C, "--api=example.invalid:81", "status"), (C, "-backup=1", "--dropmines=1", "--drop_mines=0", "status"),
    (C, "--backups=1", "status"), (C, "--backup=x", "status"), (C, "--root=/nowhere", "--anyturn", "--rst=a", "--trn=b", "status"),
    ("put", "c2nu.ini", b"# head\r\nnot a pair\r\n\r\nuser=a\\\"b\\\\c\\n\\t\\r\\x=\r\napi=x\nlong=" + b"0123456789" * 9 + b"\nuser=second\n"),
    (C, "status"), (C, "-api=new=1", "status"), (C, "status"),
    (C, "login"), (C, "login", "a"), (C, "info", "x"), (C, "info"), (C, "info", "-help"), (C, "rst", "--help"), (C, "rst"), (C, "rst", "1", "2", "3"),
    (C, "unpack", "--bad"), (C, "query"), (C, "query", "x"), (C, "query", "/x", "a"), (C, "runhost"), (C, "ready"), (C, "serve"), (C, "serve", "--help"), (C, "serve", "-x"),
    (C, "rst2"), (C, "unpack2"), (C, "vcr2"), (C, "dump2"), (C, "nuini"), (C, "players"), (C, "maketurn1"), (C, "maketurn2"), (C, "maketurn"), (C, "activity"), (C, "list"),
])

# ---- account commands ------------------------------------------------------------
g = lambda i, **k: dict(game=dict(id=i, name="Spiel Ü%d" % i, gametype=k.get("t")), player=dict(raceid=k.get("r")))
info = gen(4)
infobody = dumps(dict(game=info["rst"]["game"], players=info["rst"]["players"], success=True))
scenario("account", [
    ("web", "account_login", b'{"success":true,"apikey":"ab\\"c+d"}', "cookie gzip"),
    (C, API, "login", "Jürgen A", "p&w+d% x"), (C, "status"), (C, "login", "Jürgen A", "p&w+d% x"),
    ("web", "account_login", b'{"success":false,"error":"wrong \xc3\xbc","n":1.50,"x":null}', "cookie broken status=500"),
    (C, "login", "u", "p"),
    ("web", "account_mygames", dumps(dict(games=[g(1, t=2, r=3), g(22, t=1, r=None), g(3, t=100, r=11), g(4, t=5, r=2), g(5), {}])), "multi"),
    (C, "list"),
    ("web", "account_mygames", b"{}", "plain"), (C, "list"),
    ("web", "account_mygames", b"[1,", "nolength"), (C, "list"),
    ("web", "game_loadinfo", infobody, "nolength gzip"),
    (C, "info", "77"), (C, "info", "77", "--raw"), (C, "info", "--brief", "77"), (C, "info"),
    ("web", "game_loadinfo", b'{"success":false}'), (C, "info", "5"), (C, "info", "-brief", "5"),
    (C, "query", "/game/loadinfo", "a", "b c", "ü", "&"), (C, "query", "/nothing/here"),
    ("put", "c2nu.ini", b"api=127.0.0.1:1\ngameid=5\n"), (C, "info"), (C, "list"),
    ("put", "c2nu.ini", b"api=no.such.host.invalid\ngameid=5\n"), (C, "info"),
])

# ---- JSON reader and writer --------------------------------------------------------
scenario("json", sum([[("put", "c2rst.txt", b), (C, "dump2")] for b in [
    b'{"a":[1,2,3],"b":[],"c":{},"d":[-1,2],"e":[1,"x"],"f":[null,1,""],"g":null,"h":true,"i":false,"j":1.50,"k":-0,"l":+5,"m":007,"n":.5,"o":-3.,"p":123456789012345678901234567890}',
    ("[" + ",".join(map(str, range(70))) + "]").encode(),
    b'{"a" : "x\\u00fcy\\u20ac\\u0041\\n\\t\\"\\/\\\\u0041", "\xc3\x9c":"\xe2\x80\x9eq\xe2\x80\x9c \xe2\x80\xa6 \xc2\xa0|\xe6\x97\xa5\xe6\x9c\xac \xf0\x9f\x9a\x80 \xc3\xbf\xc3\x97\xc2\xae\xc2\xbe"}',
    b' [ ,,1,, 2 ] trailing', b'{"a" 1}', b'{"a":tru}', b'{"a":"x', b'', b'{"a":trueish}', b'"12\\n"', b'"\\\n"', b'{1:2,null:3,true:4}', b'-', b'[1 2 "a""b"]',
    b'{"a":[' + b'"line\\r\\n",' * 30 + b'[[1,[2,[3]]]]]}', b'1e5', b'\xff\xfe',
]], []))

# ---- vcr, rst, unpack with many kinds of results -----------------------------------
CASES = [
    ("plain", dict(seed=1)), ("even", dict(seed=2, racehulls=20)), ("races30", dict(seed=3, racehulls=30, winners="1, 2,x")),
    ("nosupplies", dict(seed=5, nosupplies=True, dtmc=False, gameturn=19)), ("campaign", dict(seed=6, campaign=True, advs="2,57,36,79", racehulls=48)),
    ("few hulls", dict(seed=7, allhulls=False, shuffle=True, extra_hulls=3, racehulls=5, quantum=False)),
    ("too many hulls", dict(seed=8, extra_hulls=170, racehulls=300)), ("big", dict(seed=9, planets=500, ships=400, players=11, me=8, messages=200, acts=60)),
    ("no date", dict(seed=10, hoststart="soon", nexthost="", mapheight=3000, vcrs=0)), ("noon", dict(seed=11, hoststart="8/7/2026 12:33:42 PM", nexthost="1/2/2027 12:00:00 AM")),
    ("missing parts", dict(seed=12, drop=["ionstorms", "minefields", "vcrs", "scores", "stars", "nebulas", "blackholes", "wormholes", "artifacts", "advantages", "activebadges", "leveltasks", "mymessages", "relations"])),
    ("slots own", dict(seed=61, players=6, races=[3, 5, 3, 3, 7, 5], me=3, vcrowner=True, vcrs=9)),
    ("slots full", dict(seed=62, players=14, races=[1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 1, 2, 11], me=12, vcrowner=True, vcrs=9, planets=80, ships=80)),
    ("slots horwasp", dict(seed=63, players=5, races=[12, 4, 4, 12, 0], me=2, vcrowner=True, vcrs=6)),
    ("slots same", dict(seed=64, players=11, races=[6] * 11, me=5, vcrowner=True, planets=80, ships=80)),
]
for n, k in CASES:
    d = gen(**k)
    R = race_of(d)
    me = d["rst"]["player"]["id"]
    body = dumps(d, k["seed"] % 8)
    scenario("rst " + n, [
        ("put", "c2nu.ini", ini()), ("put", "c2rst.txt", body), ("put", "player%d.trn" % R, b"old"), chartdb(me, [1, 2, 99, 1000]),
        (C, "vcr2"), (C, "--dropmines=1", "rst2"), (C, "rst2"),
    ])
    scenario("unpack " + n, [
        ("put", "c2nu.ini", ini()), ("web", "game_loadturn", body, "gzip"), ("put", "VPAADDON.ini", b"[X]\r\nNU = No\r\n; c\r\n"), ("put", "MAP.ini", b"[Map]\nSize = 1\nWrap  =  x\n# k\n\n"),
        ("put", "kore%d.dat" % R, b"x"), ("put", "control.dat", b"x"), ("put", "VPA64MSG.DAT", b"x"),
        (C, "unpack", "12345"), (C, "nuini"), (C, "--backup=1", "unpack"), OK, (C, "maketurn"),
        ("web", "game_sendmessage", b'{"success":true}'),
        ("edit", orders(R, k["seed"], 25 if k.get("racehulls", 0) > 25 else 1)),
        (C, "maketurn1"), (C, "maketurn2"), (C, "--trn=other.txt", "maketurn"), (C, "unpack2"), ("web", "account_ingameactivity", dumps(dict(activity=d["activity"])), ""), (C, "activity"), (C, "rst2"),
    ])

# ---- special results ---------------------------------------------------------------
d = gen(21)
R = race_of(d)
wait = gen(22)
wait["rst"]["player"] = {}
wait["rst"]["game"]["statusname"] = "Joining"
wait2 = gen(23)
wait2["rst"]["player"] = {"raceid": 0}
scenario("downloads", [
    ("put", "c2nu.ini", ini()), ("web", "game_loadturn", dumps(d)),
    (C, "rst1", "12345", "17"), (C, "rst1", "--game=5", "--turn=16"), (C, "--anyturn", "rst1", "--turn=16", "--player=4"), (C, "--backup=1", "dump1"), (C, "--rst=x.txt", "vcr", "9"), (C, "--rst=x.txt", "dump"),
    (C, "--rst=none/x.txt", "dump1"),
    ("web", "game_loadturn", b'{"success":false,"error":"no \xc3\xa4ccess"}'), (C, "rst"), (C, "unpack", "1", "2"),
    ("web", "game_loadturn", b"<html>"), (C, "rst"), (C, "rst", "1", "3"),
    ("web", "game_loadturn", b"", "nolength"), (C, "rst"),
    ("web", "game_loadturn", b"\x1f\x8bbroken", "plain"), (C, "rst1"),
    ("put", "c2rst.txt", dumps(wait)), (C, "rst2"), ("put", "c2rst.txt", dumps(wait2)), (C, "unpack2"),
    ("put", "c2rst.txt", b'{"rst":{"player":"x"}}'), (C, "rst2"), ("put", "c2rst.txt", b'[1]'), (C, "rst2"), (C, "players"),
])
wait["rst"]["players"][1]["username"] = "x"
scenario("root files", [
    ("put", "c2nu.ini", ini(extra="106=200\n123=200\n1003=106\n1090=999\n")), ("put", "c2rst.txt", dumps(gen(24, allhulls=False))), ("put", "hullspec.dat", bytes(range(256)) * 26), ("put", "beamspec.dat", b"short"),
    ("put", "truehull.dat", bytes(range(200))), ("put", "init.tmp", b"\1\0\2"), ("put", "chart3.cc", b"abc"), ("put", "engspec.dat", b""), ("put", "torpspec.dat", b"Name\0\0junk\x01 \t" * 40),
    (C, "unpack2"), (C, "--dropmines=1", "rst2"), ("rm", "chart3.cc"), (C, "rst2"), (C, "--root=.", "vcr2"),
    ("put", "c2rst.txt", dumps(wait)), (C, "rst2"), (C, "nuini"),
])

# ---- maketurn: messages, diplomacy, failures ----------------------------------------
others = [p["raceid"] for p in d["rst"]["players"] if p["raceid"] != R]
LONG = b"  (-r1000)<<< X >>>\n\nFROM: me\nTO: you\nThis is a line with forty characters in\nit and then the next\n\nNew \x81\x84 paragraph with & + % signs|\nshort\n\n"
prep = [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(d)), (C, "unpack2")]
out_txt = b"17\t%d\tHallo \x81 & + %%\r\n17\t%d\tto all\r\n17\t99\tnobody\n17\t%d\t\nbad line\n17\t%d\tlast without end" % (others[0], R, R, others[1])
dip = "; x\n[A]\nTurn = %%d\n%d = 9\n%s" % (others[0], "".join("%d = %d\r\n" % (o, i % 5 - 1) for i, o in enumerate(others)))
scenario("maketurn extras", prep + [
    OK, ("web", "game_sendmessage", b'{"success":true}'), ("web", "game_sendmessage.2", b'{"success":false,"error":"n\xc3\xb6"}'),
    ("put", "VPA64CHAT.OUT", out_txt), outbox(R, [(others[0], LONG), (12, b"host"), (others[1], b"Hi\n there"), (99, b"x"), (others[2], b"\n \n"), (11 if 11 not in others + [R] else 1, b"who?")]),
    ("put", "VPA64DIP.INI", (dip % 17).encode()), (C, "maketurn"), (C, "unpack2"),
    ("put", "VPA64DIP.INI", (dip % 16).encode()), (C, "maketurn"),
    ("web", "game_sendmessage", b'{"success":true}'), (C, "maketurn"), (C, "maketurn"),
    ("put", "VPA64DIP.INI", (dip % 17).encode()), ("web", "game_save", b'{"success":true}'), ("web", "game_save.2", b'{"success":false,"error":"refused"}'), (C, "maketurn"),
    ("put", "VPA64CHAT.OUT", out_txt), ("web", "game_save", b'{"success":false,"error":"late","a":[]}'.replace(b',"a":[]', b"")), (C, "maketurn"), (C, "maketurn2"),
    outbox(R, [(others[0], b"x" * 41 + b" y\n" + b"z" * 39 + b"\nlonger")], True), OK, ("web", "game_sendmessage", b"[]"), (C, "maketurn"),
    ("put", "mess%d.dat" % R, b"\1\0" + struct.pack("<IHHH", 0, 5, 1, others[0])), (C, "maketurn"), ("put", "mess%d.dat" % R, b"\1"), (C, "maketurn"),
    ("put", "c2trn.txt", b'[{"type":"other"}]'), (C, "maketurn2"),
    ("rm", "VPA64CP437.FLG"), ("rm", "VPA64BASE%d.INI" % R), (C, "maketurn1"),
    ("edit", lambda p: open("%s/ship%d.dat" % (p, R), "ab").write(b"abc")), (C, "maketurn1"),
    ("put", "ship%d.dat" % R, b"\2\0abc"), (C, "maketurn1"), ("put", "ship%d.dat" % R, b""), (C, "maketurn1"), ("rm", "ship%d.dat" % R), (C, "maketurn1"),
])

# 1.0.53: a universal message is one message on the public board (no receiver), also with a dead player without a copy;
# with one copy missing it goes to the players one by one
d2 = gen(21)
for p in d2["rst"]["players"]:
    p["status"] = 3 if p["raceid"] == others[-1] else 1
UNI = b"  <<< Universal Message >>>\n\nFROM: me\nTO: a b\n\nHello all"
alive = others[:-1]
scenario("universal message", [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(d2)), (C, "unpack2"),
    OK, ("web", "game_sendmessage", b'{"success":true}'), outbox(R, [(o, UNI) for o in alive] + [(others[0], b"only you")]), (C, "maketurn"), (C, "maketurn"),
    outbox(R, [(o, UNI) for o in others]), ("web", "game_sendmessage", b'{"success":false,"error":"no"}'), (C, "maketurn"),
    ("web", "game_sendmessage", b'{"success":true}'), (C, "maketurn"),
    outbox(R, [(o, UNI) for o in alive[1:]]), (C, "maketurn"),
])


def bad_build(p):
    f = "%s/bdata%d.dat" % (p, R)
    b = bytearray(open(f, "rb").read())
    struct.pack_into("<H", b, 2 + 142, 200)
    open(f, "wb").write(b)


scenario("impossible build", prep + [("edit", bad_build), (C, "maketurn1")])


def foreign(p):
    f = "%s/ship%d.dat" % (p, R)
    b = bytearray(open(f, "rb").read())
    struct.pack_into("<H", b, 4, 10 if R != 10 else 9)
    open(f, "wb").write(b)


scenario("foreign ship", prep + [("edit", foreign), (C, "maketurn1")])

# ---- host, activity, players --------------------------------------------------------

# 1.0.32: a ship renamed in VPA64 with more than 20 letters
def long_name(p):
    f = "%s/ship%d.dat" % (p, R)
    b = bytearray(open(f, "rb").read())
    b[2 + 45:2 + 65] = b"The long name of my "
    open(f, "wb").write(b)
    i = struct.unpack_from("<H", b, 2)[0]
    open("%s/VPA64NAM%d.INI" % (p, R), "wb").write(b"turn = %d\r\n%d = The long name of my little one\r\n" % (d["rst"]["settings"]["turn"], i))


scenario("long ship name", prep + [("edit", long_name), (C, "maketurn1")])

dexp = json.loads(json.dumps(d))
dexp["rst"]["ships"][0]["experience"] = 120
scenario("ship experience", [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(dexp)), (C, "unpack2")])

# 1.0.35: a sphere that is no square: VPA64 has one size, so no wrapping
dsph = json.loads(json.dumps(d))
dsph["rst"]["settings"].update(sphere=True, mapwidth=2000, mapheight=1500)
scenario("sphere not square", [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(dsph)), (C, "unpack2")])
dsph["rst"]["settings"].update(mapheight=2000)
scenario("sphere square", [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(dsph)), (C, "unpack2")])

# 1.0.51: a story game has a planet with the number 0: it must not get into the files
dzero = json.loads(json.dumps(d))
dzero["rst"]["planets"][5]["id"] = 0
scenario("planet number 0", [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(dzero)), (C, "unpack2")])

scenario("host", [
    ("put", "c2nu.ini", ini(extra="playerid=3\ncookie_sid=1\ncookie_a=b\n")), ("web", "game_turnready", b'{"success":true}'), ("web", "game_runhost", b'{"success":true}'), (C, "ready"), (C, "runhost"),
    ("web", "game_runhost", b'{"success":false,"error":"x"}'), (C, "runhost"), ("web", "game_turnready", b'{}'), (C, "runhost"), (C, "ready"),
])
scenario("activity", prep + [
    ("web", "account_ingameactivity", dumps(dict(activity=gen(31)["activity"]))), (C, "activity"), (C, "activity"),
    ("web", "account_ingameactivity", dumps(gen(32)["activity"])), (C, "activity"), ("web", "account_ingameactivity", b"{}"), (C, "activity"),
    ("put", "c2rst.txt", b"{broken"), ("web", "account_ingameactivity", dumps(dict(activity=gen(31)["activity"]))), (C, "activity"), ("put", "c2rst.txt", b""), (C, "activity"), ("rm", "c2rst.txt"), (C, "activity"),
])


def hist(seed, race, n=20):
    r = random.Random(seed)
    return dumps(dict(success=True, history=[dict(gameid=r.choice([i, None]), raceid=r.choice([race, 1, 2]), status=r.choice([1, 1, 1, 1, 2]), finishrank=r.choice([0, 1, 1, 2, 3, 7, 14]), datejoined=r.choice(["2025-0%d-11T10:00:00" % r.randint(1, 9), "2024-01-01", None]),
                      game=dict(id=i, name="Spiel; Ü=%d" % i, status=r.choice([1, 2, 3, 3, 3, 3, 4]), slots=r.choice([1, 11, 11, 11]), turn=r.randint(1, 99))) for i in range(12340, 12340 + n)]))


def prof(i, country, turns, missed, last):
    return dumps(dict(success=True, account=dict(id=i, countryid=country, turns=turns, turnsmissed=missed, lastactivity=last, dateadded="2015-05-05T1:1:1", _title="Käpt'n;=")))


import datetime
ago = lambda n: (datetime.datetime.now(datetime.timezone.utc) - datetime.timedelta(days=n)).strftime("%Y-%m-%dT12:00:00")
pd = gen(33, players=11, me=2)
for i, p in enumerate(pd["rst"]["players"]):
    p["username"] = "Spieler ö%d" % i if i != 5 else "Dead"
steps = [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(pd))]
for i, (co, tu, mi, la) in enumerate([(80, 5000, 10, ago(0)), (0, 100, 30, ago(2)), (999, 1000, 30, ago(8)), (230, 300, 0, ago(100)), (239, 0, 0, "0001-01-01T00:00:00"), (227, 2999, 149, None), (13, 999, 20, "2099-01-01"), (243, 3000, 0, ago(3))], 1):
    steps += [("web", "account_loadprofile.%d" % i, prof(i, co, tu, mi, la)), ("web", "account_history.%d" % i, hist(i, pd["rst"]["players"][i - 1]["raceid"], i * 4))]
steps += [("web", "account_loadprofile.9", b'{"success":false}'), ("web", "account_loadprofile.10", b"<broken")]
# 1.0.35: who came and went, the games of every pair, and the turns two players had together
evs = lambda *l: dumps(dict(success=True, events=[dict(id=i, turn=t, eventtype=k, playerid=p, accountid=a, description=d) for i, (t, k, p, a, d) in enumerate(l)][::-1]))
events = [("web", "game_loadevents", evs((1, 2, 0, 0, "Game started"), (1, 3, 1, 1, "Spieler ö0 has joined the game in slot 1 as The Feds."), (1, 3, 2, 77, "Looked in has joined the game in slot 2 as The Lizards."), (1, 8, 2, 77, "Looked in has resigned from slot 2."),
                                          (1, 3, 2, 78, "Old Hand has joined the game in slot 2 as The Lizards."), (6, 10, 2, 78, "Old Hand has been dropped from slot 2."), (7, 3, 2, 2, "Spieler ö1 has joined the game in slot 2."), (9, 7, 4, 0, "dead"))),
          ("web", "account_history.9", hist(3, 2, 16))]
scenario("players", steps + [(C, "players")])
scenario("player pairs", steps + events + [(C, "players"), (C, "together", "10", "3"), (C, "together", "3", "10"), (C, "together", "10", "x1"), (C, "together", "1", "99"), (C, "together", "1")])

# ---- 0.4.45: a race that plays more than once: chat, message file, enemy, profiles -----------
for n, k in [c for c in CASES if c[0].startswith("slots")]:
    d = gen(**k)
    R = race_of(d)
    prf = []
    for i in range(1, k["players"] + 1):
        prf += [("web", "account_loadprofile.%d" % i, prof(i, 80, 100 * i, i, ago(i))), ("web", "account_history.%d" % i, hist(i, d["rst"]["players"][i - 1]["raceid"], i + 3))]


    def enemies(p, R=R):
        f = "%s/ship%d.dat" % (p, R)
        b = bytearray(open(f, "rb").read())
        for i in range(u16(b, 0)):
            struct.pack_into("<H", b, 2 + 107 * i + 35, i % 14)
        open(f, "wb").write(b)


    scenario(n + " sending", [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(d)), (C, "unpack2"), ("edit", enemies), outbox(R, [(i, b"to %d" % i) for i in range(1, 13)]),
                              ("web", "game_sendmessage", b'{"success":true}'), ("put", "VPA64CHAT.OUT", b"".join(b"17\t%d\tHi %d\n" % (i, i) for i in range(1, 14))), OK, (C, "maketurn"), (C, "unpack2")])
    scenario(n + " players", [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(d))] + prf + [(C, "players")])

# ---- PlanetsCentral ----------------------------------------------------------------
scenario("c2connect", [
    (K, "help"), (K,), (K, "bad"), (K, "status"), (K, "login"), (K, "login", "a"), (K, "rst"), (K, "rst", "-x"), (K, "rst", "1", "2", "3"), (K, "trn"), (K, "trn", "1", "2"), (K, "trn", "-1"), (K, "trn", "4"),
    ("web", "api_user.cgi", b'{"result":1,"loggedin":1,"api_token":"tok\'en"}'), (K, "--api=http://127.0.0.1:%d" % PORT, "login", "us er", "p&\xc3\xbc".encode("latin1").decode("utf-8")), (K, "status"),
    ("web", "api_user.cgi", b'{"result":0,"error":"no","code":401}', "status=401"), (K, "login", "x", "y"), (K, "status"),
    ("web", "api_file.cgi", dumps(dict(result=1, reply=[dict(name="G\u00fc", game=7, path="u/x/y", races={"10": "a", "2": "b"}), dict(path="u/z"), {}])), "gzip"), (K, "list"),
    ("web", "api_file.cgi", b'{"result":0}'), (K, "list"),
    ("web", "file.cgi_x_y_player7.rst", bytes(range(256)) * 300, "gzip"), (K, "rst", "u/x/y", "7"), (K, "rst"), (K, "rst", "u/none", "7"), (K, "rst", "u/x/y"), (K, "rst", "u/x/y", "7"),
    ("put", "player7.trn", bytes(range(256)) * 20), ("web", "api_host.cgi", b'{"result":1,"game":7,"name":"N","output":"line1\\nline2"}'), (K, "trn"), (K, "trn", "7"),
    ("web", "api_host.cgi", b'{"result":1}'), (K, "trn"), ("web", "api_host.cgi", b'{"result":0,"error":"stale"}'), (K, "trn"), ("web", "api_host.cgi", b'oops'), (K, "trn"),
    (K, "--api=http://127.0.0.1:%d/sub/" % PORT, "list"), (K, "list"), (K, "--api=http://127.0.0.1:1", "list"),
])

# ---- branches the cases above do not reach -------------------------------------------
x = gen(51, dtmc=True, planets=12, ships=12, players=4)
X = race_of(x)
rs = x["rst"]
free = next(i for i in range(1, 12) if i not in [p["raceid"] for p in rs["players"]])
for i, s in enumerate(rs["ships"]):
    s.update(id=i + 1, ownerid=3, megacredits=100, transfermegacredits=60, transfertargettype=0, name=chr(97 + i))
rs["ships"][0]["mission"] = 6
rs["ships"][1]["mission"] = 20
rs["ships"][2].update(ownerid=77, mass="12.9")
rs["ships"][3].update(enemy=77)
for p in rs["planets"]:
    if p["ownerid"] == 3:
        p.update(megacredits=5, suppliessold=700, builtmines=0, builtfactories=0, builtdefense=0, buildingstarbase=False)
rs["starbases"].append(dict(rs["starbases"][0], id=999, planetid=999))
rs["scores"].append(dict(rs["scores"][0], ownerid=77))
rs["messages"].append(dict(id=99, turn="17", headline=None, body=None, messagetype=None, target=None))


def tow900(p):
    f = "%s/ship%d.dat" % (p, X)
    b = bytearray(open(f, "rb").read())
    struct.pack_into("<H", b, 2 + 33, 907)
    struct.pack_into("<H", b, 2 + 35, free)
    open(f, "wb").write(b)


clean = gen(52)
clean["rst"].update(starbases=[], stock=[], ships=[], vcrs=[], planets=[dict(p, ownerid=0) for p in clean["rst"]["planets"]])
bigblock = struct.pack("<8sHHHH", b"CCchart0", 1, 16, 0, 0) + struct.pack("<HI", 4, 2000000)
scenario("branches", [
    ("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(x)), ("put", "chart3.cc", bigblock), (C, "--dropmines=1", "unpack2"), ("edit", tow900), OK, (C, "maketurn"),
    ("web", "game_sendmessage", b'{"success":true}'), ("put", "VPA64CHAT.OUT", b"17\t%d\tHi\n" % x["rst"]["players"][0]["raceid"]), (C, "maketurn"),
    ("put", "c2rst.txt", dumps(clean)), (C, "unpack2"), (C, "maketurn1"),
    ("put", "c2rst.txt", b'{"rst":{"player":{"id":1,"raceid":2},"settings":{},"racehulls":[],"messages":[]}}'), (C, "unpack2"), (C, "rst2"),
    ("put", "c2rst.txt", b'{"rst":{"player":{"id":1,"raceid":2},"settings":{}}}'), (C, "vcr2"), (C, "rst2"),
])
scenario("c2connect more", [
    ("put", "c2connect.ini", b"# c\n\nnonsense\na=\\t\\r\\n\\'x\nlong=" + b"abc'" * 30 + b"\nplayer=3\ngamepath=u/g\nuser=u\n"), (K, "status"), (K, "--api=http://127.0.0.1:%d" % PORT, "status"),
    ("web", "file.cgi_g_player3.rst", b"abc" * 5000, "nolength broken"), (K, "rst"), ("web", "file.cgi_g_player3.rst", b"\x1f\x8bbroken data that is no gzip", "plain"), (K, "rst"),
    ("web", "file.cgi_g_player3.rst", b"abc" * 5000, "multi nolength"), (K, "rst"), ("web", "api_file.cgi", b'{"result":true,"reply":[{"name":1.5,"path":.5,"game":-1,"races":null},{"game":false}]}'), (K, "list"),
])

exec(open(os.path.join(HERE, "serve_tests.py")).read())
