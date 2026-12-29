# command "serve" and https (executed by check.py)
import signal
import socket
import ssl
import threading
import time


def ask(port, raw):
    for _ in range(200):
        try:
            c = socket.create_connection(("127.0.0.1", port), timeout=20)
            break
        except OSError:
            time.sleep(0.05)
    c.sendall(raw)
    r = b""
    try:
        while True:
            x = c.recv(65536)
            if not x:
                break
            r += x
    except ConnectionResetError:
        r += b"<reset>"
    c.close()
    return r


def serve_test():
    if opt.k not in "serve":
        return
    print("== serve")
    B.reset()
    s = socket.socket()
    s.bind(("127.0.0.1", 0))
    port = s.getsockname()[1]
    s.close()
    files = {"a.txt": b"// comment\n\nvar rst = " + dumps(gen(41)).replace(b"true", b'"true"'), "b.txt": dumps(gen(42, turn=9)), "acc.txt": b'{"account":{"id":1,"n":"\xc3\xbc"},"x":[1,"-2",3.5]}', "bad.txt": b'{"a":1}'}
    for d in (B,):
        for n, b in files.items():
            open(os.path.join(d.dir, n), "wb").write(b)
    post = lambda p, b: b"POST %s HTTP/1.0\r\nContent-Length: %d\r\nX: y\r\n\r\n%s" % (p, len(b), b)
    reqs = [b"GET / HTTP/1.0\r\n\r\n", post(b"/account/login", b"u=1"), b"get /account/load?x=1 HTTP/1.1\r\nHost: x\r\n\r\n", post(b"/account/mygames", b""), post(b"/game/loadturn", b"gameid=12345"),
            post(b"/game/loadturn", b"gameid=12345&turn=9"), post(b"/game/loadturn", b"gameid=12345&turn=8"), b"GET /game/loadturn?gameid=1 HTTP/1.0\r\n\r\n", b"GET /nothing?a HTTP/1.0\n\n", b"\r\n"]
    p = subprocess.Popen([GODOT, "--headless", "--path", PROJ, "-s", "c2nu/c2nu_cli.gd", "--", "--cwd=" + B.dir, "serve", "--port=%d" % port, "a.txt", "b.txt", "acc.txt"], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    res = [ask(port, r) for r in reqs]
    p.terminate()
    p.wait()
    NEW["serve"] = [hashlib.sha256(x).hexdigest()[:20] for x in res]
    good = OLD.get("serve") == NEW["serve"]
    STAT.setdefault("c2nu serve", [0, 0])[not good] += 1
    if not good:
        FAIL.append("serve")
        print("   DIFF serve:", [x[:80] for x in res])
    scenario("serve errors", [("put", n, b) for n, b in files.items()] + [(C, "serve", "bad.txt"), (C, "serve", "b.txt", "b.txt"), (C, "serve", "none.txt")])


serve_test()


def https_test():
    """The port alone: https with a certificate of a private CA ."""
    if opt.k not in "https":
        return
    print("== https")
    c = TMP + "/"
    sh = lambda *a: subprocess.run(a, check=True, capture_output=True)
    sh("openssl", "req", "-x509", "-newkey", "rsa:2048", "-nodes", "-keyout", c + "ca.key", "-out", c + "ca.crt", "-days", "30", "-subj", "/CN=Test CA", "-addext", "basicConstraints=critical,CA:TRUE")
    sh("openssl", "req", "-newkey", "rsa:2048", "-nodes", "-keyout", c + "s.key", "-out", c + "s.csr", "-subj", "/CN=localhost")
    open(c + "ext", "w").write("subjectAltName=DNS:localhost\n")
    sh("openssl", "x509", "-req", "-in", c + "s.csr", "-CA", c + "ca.crt", "-CAkey", c + "ca.key", "-CAcreateserial", "-out", c + "s.crt", "-days", "30", "-extfile", c + "ext")
    ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
    ctx.load_cert_chain(c + "s.crt", c + "s.key")
    B.reset()
    web = [B.web]
    _, port = mock_server.serve(web, 0, ctx)
    data = bytes(range(256)) * 1000
    open(B.web + "/file.cgi_g_player3.rst", "wb").write(data)
    p = subprocess.run([GODOT, "--headless", "--path", PROJ, "-s", os.path.join(HERE, "https_test.gd"), "--", str(port), c + "ca.crt", B.dir], capture_output=True, timeout=120)
    out = p.stdout.decode()
    good = "RESULT 0" in out and "UNTRUSTED 255" in out and "WRONGNAME 255" in out and open(B.dir + "/player3.rst", "rb").read() == data
    STAT.setdefault("c2connect https (port)", [0, 0])[not good] += 1
    if not good:
        FAIL.append("https")
    if not good or opt.v:
        print(out, p.stderr.decode()[-1500:])
    # c2nu: https is the default
    open(B.web + "/account_mygames", "wb").write(b'{"success":true,"games":[]}')
    for host, ca, want in (("localhost", c + "ca.crt", True), ("127.0.0.1", c + "ca.crt", False), ("localhost", None, False)):
        web[0] = B.web
        api = "--api=https://%s:%d" % (host, port)
        g = subprocess.run([GODOT, "--headless", "--path", PROJ, "-s", os.path.join(HERE, "https_c2nu.gd"), "--", api, ca or "", B.dir], capture_output=True, timeout=60)
        eg = b"no secure connection (https)" in g.stdout
        good = eg == (not want) and (not want or b"RESULT 0" in g.stdout)
        STAT.setdefault("c2nu https", [0, 0])[not good] += 1
        if not good:
            FAIL.append("c2nu https")
            print("https", host, ca, g.stdout)


https_test()


def transfer_test():
    """0.4.43: a ship-to-ship transfer must reach the server with the whole ship order, with and without megacredits."""
    if opt.k not in "transfer":
        return
    d = gen(61)
    race = race_of(d)
    me = d["rst"]["player"]["id"]
    for i, sh in enumerate(d["rst"]["ships"]):
        sh.update(id=i + 1, ownerid=me, mission=3, transfertargettype=0, transfermegacredits=0, transferammo=0, warp=7, friendlycode="abc")

    def order(p):
        f = "%s/ship%d.dat" % (p, race)
        b = bytearray(open(f, "rb").read())
        for i in (0, 1, 2):
            o = 2 + 107 * i
            for t in range(75, 103, 2):
                struct.pack_into("<H", b, o + t, 0)
            struct.pack_into("<HHHHHHH", b, o + 89, 5, 6, 7, 8, 9, 10, 20)
        struct.pack_into("<H", b, 2 + 107 + 33, 901 + 3)
        struct.pack_into("<H", b, 2 + 107 + 37, 123)
        open(f, "wb").write(b)
    ok = b'{"success":true}'
    scenario("transfer", [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(d)), (C, "unpack2"), ("edit", order), ("web", "game_save", ok), (C, "maketurn")])
    log = open(B.web + "/requests.log", "rb").read().decode("latin1")
    ships = {}
    for m in re.finditer(r"Ship(\d+)=([^&]*)", log):
        ships[int(m[1])] = dict(kv.split(":::", 1) for kv in m[2].split("|||") if ":::" in kv)
    good = len(ships) >= 3
    for n, mc in ((1, "0"), (2, "123"), (3, "0")):
        q = ships.get(n, {})
        want = dict(TransferTargetType="2", TransferTargetId="20", TransferMegaCredits=mc, FriendlyCode="abc", Warp="7", Mission="3")
        miss = {k: q.get(k) for k, v in want.items() if q.get(k) != v}
        good = good and not miss and "ReadyStatus" in q and sorted(q[k] for k in q if k.startswith("Transfer") and k[8:] in ("Neutronium", "Tritanium", "Duranium", "Molybdenum", "Clans", "Supplies")) == ["10", "5", "6", "7", "8", "9"]
        if miss:
            print("   ship", n, miss)
    STAT.setdefault("ship-to-ship transfer", [0, 0])[not good] += 1
    if not good:
        FAIL.append("transfer")


transfer_test()


def gp101_test():
    """0.4.46: megacredits taken back on board, then Tow (once, not twice); codes of minefields from "safe passage" reports."""
    if opt.k not in "gp101":
        return
    d = gen(65, players=5, races=[3, 5, 8, 7, 1], me=3)
    rst = d["rst"]
    for i, sh in enumerate(rst["ships"]):
        sh.update(id=i + 1, ownerid=3, mission=3, transfertargettype=0, transfermegacredits=0, transferammo=0, megacredits=1000, friendlycode="a%02d" % i, x=2000, y=2000)
    for i in range(4):
        rst["ships"][i].update(transfertargettype=2, transfertargetid=20, transfermegacredits=100)
    rst["ships"][10].update(friendlycode="x;=")
    rst["ships"][11].update(friendlycode="???")
    rst["relations"] = [dict(id=1, playerid=3, playertoid=4, relationto=2, relationfrom=2, conflictlevel=0)]
    f = lambda i, o, x, r=50: dict(id=i, x=x, y=2000, ownerid=o, units=1000, isweb=False, infoturn=17, friendlycode="", radius=r)
    rst["minefields"] = [f(7, 1, 1000), f(8, 1, 2000), f(9, 5, 2010), f(12, 5, 2600), f(13, 4, 2700), f(14, 2, 2900), f(15, 3, 3100)]
    rst["races"][1].update(name="The Feds", shortname="Feds", adjective="Fed")
    rst["races"][3].update(name="The Birds", shortname="Birds", adjective="Bird")
    n = [900]

    def msg(ship, body, x=0, turn=17, kind=19):
        n[0] += 1
        return dict(id=n[0], turn=turn, headline="Ship %d ID#%d" % (ship, ship), body=body, messagetype=kind, target=ship, ownerid=3, x=x, y=2000 if x else 0)
    rst["messages"] = [msg(9, "The Birds has granted us safe passage through minefield ID#7", 2000), msg(10, "The Feds has granted us safe passage"), msg(11, "They have granted us Safe Passage", 2620),
                       msg(12, "granted us safe passage", 2900), msg(5, "granted us safe passage", 2700), msg(6, "granted us safe passage", 2900, 16), msg(6, "granted us safe passage", 2900, 17, 4),
                       msg(6, "granted us safe passage", 3100), msg(14, "granted us safe passage", 2000)]
    race = race_of(d)

    def order(p):
        fn = "%s/ship%d.dat" % (p, race)
        b = bytearray(open(fn, "rb").read())
        for i, tow in ((0, 1), (1, 0), (2, 1)):       # taken back + Tow, taken back only, Tow with cargo still going there
            o = 2 + 107 * i
            struct.pack_into("<HHH", b, o + 33, 7 if tow else 4, 0, 30 if tow else 0)
            struct.pack_into("<H", b, o + 105, u16(b, o + 105) + 100)
            if i == 2:
                struct.pack_into("<H", b, o + 89, 5)
        open(fn, "wb").write(b)
    scenario("gp101", [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(d)), (C, "unpack2"), ("edit", order), ("web", "game_save", b'{"success":true}'), (C, "maketurn")])
    log = open(B.web + "/requests.log", "rb").read().decode("latin1")
    ships = {int(m[1]): dict(kv.split(":::", 1) for kv in m[2].split("|||") if ":::" in kv) for m in re.finditer(r"Ship(\d+)=([^&]*)", log)}
    got = [(ships[i]["TransferMegaCredits"], ships[i]["MegaCredits"], ships[i]["Mission"]) for i in (1, 2, 3)]
    want = [("0", "1100", "6"), ("0", "1100", "3"), ("0", "1100", "6")]       # ship 4 is unchanged: not sent
    nu = open(B.dir + "/VPA64NU.INI", "rb").read().decode("latin1").replace("\r", "")
    codes = [x for x in nu.split("[MINECODES]\n")[1].split("\n[")[0].split("\n") if "=" in x and x[0] != ";"]
    wantc = ["7 = 9,97,48,56", "9 = 10,97,48,57", "12 = 11,120,59,61"]
    good = got == want and codes == wantc
    STAT.setdefault("gp101 values", [0, 0])[not good] += 1
    if not good:
        FAIL.append("gp101")
        print("   got", got, codes)


gp101_test()


def rules44_test():
    """0.4.43/0.4.44: megacredits of the web client with tow, ship and planet transfers, pod fields, names; random combinations."""
    import random
    if opt.k not in "rules44":
        return
    ok = b'{"success":true}'
    for seed in range(8):
        r = random.Random(seed)
        d = gen(70 + seed, ships=60, dtmc=seed % 3 != 0)
        rst = d["rst"]
        race = race_of(d)
        me = rst["player"]["id"]
        for i, sh in enumerate(rst["ships"]):
            sh.update(ownerid=me, mission=r.choice([0, 3, 6, 6, 7, 8, 15, 20]), transfertargettype=r.choice([0, 1, 1, 2, 3]),
                      transfertargetid=r.choice([0, 5, 20]), transfermegacredits=r.choice([0, 0, 50, 777]), transferammo=r.choice([0, 0, 3]))
            sh["name"] = r.choice([sh["name"], "A=B&C|D+E%20", "J\u00fcrgen & S\u00f6hne"])
            if r.random() < .7:
                sh.update(podhullid=r.choice([0, 1234, None]), podcargo=r.choice([0, 7]))
        for p in rst["planets"]:
            if r.random() < .7:
                p.update(podhullid=0, podcargo=r.choice([0, 9, None]), podspeed=5, nativeclans=r.choice([0, 1000]), targetx=1, targety=2, developmentlevel=r.choice([0, 3]))
        for b in rst["starbases"]:
            b.update(mission=r.choice([0, 12, 3]), mission1target=r.choice([0, 4]))

        def order(p, r=r, state=r.getstate()):
            r.setstate(state)
            f = "%s/ship%d.dat" % (p, race)
            b = bytearray(open(f, "rb").read())
            for i in range(struct.unpack_from("<H", b)[0]):
                o = 2 + 107 * i
                w = r.random()
                if w < .3:           # transfer to a ship
                    struct.pack_into("<HHHHHHH", b, o + 89, 5, 6, 7, 8, 9, 10, r.choice([5, 20, 0]))
                elif w < .5:         # to a planet or thrown out
                    struct.pack_into("<HHHHHHH", b, o + 75, 5, 6, 7, 8, 9, 10, r.choice([5, 20, 0]))
                elif w < .6:         # cargo taken back
                    struct.pack_into("<HHHHHHH", b, o + 75, *[0] * 7)
                    struct.pack_into("<HHHHHHH", b, o + 89, *[0] * 7)
                if r.random() < .3:
                    struct.pack_into("<H", b, o + 33, r.choice([1, 4, 7, 8, 904, 907, 916]))
                if r.random() < .2:
                    struct.pack_into("<H", b, o + 37, r.choice([0, 50, 123]))
            open(f, "wb").write(b)
            f = "%s/bdata%d.dat" % (p, race)
            b = bytearray(open(f, "rb").read())
            for i in range(struct.unpack_from("<H", b)[0]):
                if r.random() < .5:
                    struct.pack_into("<H", b, 2 + 156 * i + 136, 12)
            open(f, "wb").write(b)
        scenario("rules44 %d" % seed, [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(d)), (C, "unpack2"), ("edit", order), ("web", "game_save", ok), (C, "maketurn")])
    # an order for an object that the result does not have: nothing is written or sent
    d2 = dict(d, rst=dict(d["rst"], ships=d["rst"]["ships"][1:]))
    scenario("rules44 missing", [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(d)), (C, "unpack2"), ("put", "c2rst.txt", dumps(d2)), ("put", "c2trn.txt", b"old"), (C, "maketurn")])
    L = ("web", "account_mygames", b'{"success":true,"games":[]}')
    scenario("rules44 net", [("put", "c2nu.ini", ini())] + sum([[L[:3] + (m,), (C, API, "list")] for m in ("", "cut", "nohttp", "empty", "status=503", "nolength")], [])
             + [("web", "game_save", ok, "cut"), ("put", "c2rst.txt", dumps(d)), (C, "unpack2"), (C, "maketurn"),
                ("web", "game_loadturn", b'{"success":false,"error":"no"}'), (C, "rst1", "5"), ("web", "game_loadturn", b'<html>'), (C, "rst1", "5"),
                (C, "--api=ftp://x", "list"), (C, "--api=https://127.0.0.1:%d" % PORT, "list") if False else (C, "status"),
                L[:3] + ("hang",), (C, "--api=127.0.0.1:%d" % PORT, "list")])


rules44_test()


def packages_test():
    """1.0.28: only what changed goes to the server, 1.0.49: in one block, after a failure in packages of at most 15500 characters, a ship with its planet, a planet with its base."""
    if opt.k not in "packages":
        return
    d = gen(61)
    race = race_of(d)
    me = d["rst"]["player"]["id"]
    own = [p for p in d["rst"]["planets"] if p["ownerid"] == me]
    bases = {b["planetid"]: b["id"] for b in d["rst"]["starbases"]}
    for i, sh in enumerate(d["rst"]["ships"]):
        p = own[i % len(own)]
        sh.update(id=i + 1, ownerid=me, mission=3, transfertargettype=0, transfermegacredits=0, transferammo=0, warp=7, friendlycode="abc", x=p["x"], y=p["y"])
    at = {i + 1: own[i % len(own)]["id"] for i in range(len(d["rst"]["ships"]))}

    def fc(kind, size, off, want, code):
        def go(p):
            f = "%s/%s%d.dat" % (p, kind, race)
            b = bytearray(open(f, "rb").read())
            for i in range(u16(b, 0)):
                o = 2 + size * i
                if want is None or u16(b, o + (2 if kind == "pdata" else 0)) in want:
                    if kind != "pdata" or u16(b, o) == race:
                        b[o + 4:o + 7] = code
            open(f, "wb").write(b)
        return go
    ok, bad = b'{"success":true}', b'{"success":false,"error":"no"}'
    reqs = []

    def take(p):
        log = B.web + "/requests.log"
        t = open(log, "rb").read().decode("latin1") if os.path.exists(log) else ""
        reqs.append([(int(re.search(r"Length: (\d+)", r)[1]), re.findall(r"&([A-Z][a-z]+\d+)=", r), int(re.search(r"keycount=(\d+)", r)[1])) for r in t.split("POST /game/save")[1:]])
        if os.path.exists(log):
            os.remove(log)
    one = min(bases) if bases else own[0]["id"]
    one = next((p for p in sorted(bases) if p in [o["id"] for o in own]), own[0]["id"])
    scenario("packages", [("put", "c2nu.ini", ini()), ("put", "c2rst.txt", dumps(d)), (C, "unpack2"), ("web", "game_save", ok),
        (C, "maketurn"), ("edit", take),                                                    # 0 nothing changed
        ("edit", fc("ship", 107, 4, {2}, b"xyz")), (C, "maketurn"), ("edit", take),          # 1 a ship with its planet (and base)
        (C, "maketurn"), ("edit", take),                                                    # 2 already there
        ("edit", fc("ship", 107, 4, {2}, b"abc")), (C, "maketurn"), ("edit", take),          # 3 taken back: must go again
        ("edit", fc("pdata", 85, 4, {one}, b"xyz")), (C, "maketurn"), ("edit", take),        # 4 a planet with its base
        ("edit", fc("ship", 107, 4, None, b"q1q")), ("edit", fc("pdata", 85, 4, None, b"q2q")), ("rm", "x"),
        ("web", "game_save", bad), (C, "maketurn"), ("edit", take),                         # 5 refused
        ("web", "game_save", ok), (C, "maketurn"), ("edit", take),                          # 6 everything
        (C, "maketurn"), ("edit", take), (C, "unpack2"), (C, "maketurn"), ("edit", take)])   # 7 nothing, 8 fetched turn again: all taken back
    names = [sorted(n for r in q for n in r[1]) for q in reqs]
    with_base = lambda pid: ["Planet%d" % pid] + (["Starbase%d" % bases[pid]] if pid in bases else [])
    allnames = sorted(["Planet%d" % p["id"] for p in own] + ["Starbase%d" % bases[p["id"]] for p in own if p["id"] in bases] + ["Ship%d" % i for i in at])
    good = names[0] == [] and names[1] == names[3] == sorted(["Ship2"] + with_base(at[2])) and names[2] == [] and names[4] == sorted(with_base(one)) \
        and len(reqs[5]) == 2 and reqs[5][1][0] < 16500 < reqs[5][0][0] and names[6] == allnames and len(reqs[6]) == 1 and names[7] == [] and names[8] == allnames \
        and all(r[2] == 8 + len(r[1]) for q in reqs for r in q)
    STAT.setdefault("packages", [0, 0])[not good] += 1
    print("   packages of the whole turn:", [r[0] for r in reqs[6]])
    if not good:
        FAIL.append("packages")
        print("   got", [[(r[0], len(r[1]), r[2]) for r in q] for q in reqs], names[:5])


packages_test()
