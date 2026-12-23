# command "serve" and https (executed by compare.py)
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
    A.reset()
    A.reset()
    B.reset()
    s = socket.socket()
    s.bind(("127.0.0.1", 0))
    port = s.getsockname()[1]
    s.close()
    files = {"a.txt": b"// comment\n\nvar rst = " + dumps(gen(41)).replace(b"true", b'"true"'), "b.txt": dumps(gen(42, turn=9)), "acc.txt": b'{"account":{"id":1,"n":"\xc3\xbc"},"x":[1,"-2",3.5]}', "bad.txt": b'{"a":1}'}
    for d in (A, B):
        for n, b in files.items():
            open(os.path.join(d.dir, n), "wb").write(b)
    post = lambda p, b: b"POST %s HTTP/1.0\r\nContent-Length: %d\r\nX: y\r\n\r\n%s" % (p, len(b), b)
    reqs = [b"GET / HTTP/1.0\r\n\r\n", post(b"/account/login", b"u=1"), b"get /account/load?x=1 HTTP/1.1\r\nHost: x\r\n\r\n", post(b"/account/mygames", b""), post(b"/game/loadturn", b"gameid=12345"),
            post(b"/game/loadturn", b"gameid=12345&turn=9"), post(b"/game/loadturn", b"gameid=12345&turn=8"), b"GET /game/loadturn?gameid=1 HTTP/1.0\r\n\r\n", b"GET /nothing?a HTTP/1.0\n\n", b"\r\n"]
    res = []
    for side in (A, B):
        args = ["serve", "--port=%d" % port, "a.txt", "b.txt", "acc.txt"]
        o, e = TMP + "/so", TMP + "/se"
        if side.perl:
            p = subprocess.Popen(["perl", PL + "/c2nu.pl"] + args, cwd=side.dir, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        else:
            p = subprocess.Popen([GODOT, "--headless", "--path", PROJ, "-s", "c2nu/c2nu_cli.gd", "--", "--cwd=" + side.dir] + args, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, env=dict(os.environ, C2NU_STDOUT=o, C2NU_STDERR=e))
        res.append([ask(port, r) for r in reqs])
        p.terminate()
        p.wait()
    st = STAT.setdefault("c2nu serve", [0, 0])
    for r, x, y in zip(reqs, *res):
        st[x != y] += 1
        if x != y:
            FAIL.append("serve")
            show("serve " + repr(r[:40]), x, y)
        elif opt.v:
            print("ok   serve %r: %d bytes" % (r[:40], len(x)))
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
    A.reset()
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
    # c2nu: https is the default; both programs, same checks
    shutil.copytree(B.web, A.web, dirs_exist_ok=True)
    open(B.web + "/account_mygames", "wb").write(b'{"success":true,"games":[]}')
    for host, ca, want in (("localhost", c + "ca.crt", True), ("127.0.0.1", c + "ca.crt", False), ("localhost", None, False)):
        web[0] = B.web
        api = "--api=https://%s:%d" % (host, port)
        env = dict(os.environ)
        if ca:
            env["SSL_CERT_FILE"] = ca
        a = subprocess.run(["perl", PL + "/c2nu.pl", api, "list"], cwd=A.dir, capture_output=True, env=env, timeout=60)
        g = subprocess.run([GODOT, "--headless", "--path", PROJ, "-s", os.path.join(HERE, "https_c2nu.gd"), "--", api, ca or "", B.dir], capture_output=True, timeout=60)
        ea, eg = b"no secure connection (https)" in a.stderr, b"no secure connection (https)" in g.stdout
        good = (ea, eg) == (not want, not want) and (not want or (a.returncode == 0 and b"RESULT 0" in g.stdout))
        STAT.setdefault("c2nu https", [0, 0])[not good] += 1
        if not good:
            FAIL.append("c2nu https")
            print("https", host, ca, a.returncode, a.stdout, a.stderr, g.stdout)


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
