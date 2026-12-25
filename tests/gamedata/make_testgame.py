#!/usr/bin/env python3
"""Synthetisches VGA-Planets-3-Spielverzeichnis fuer VPA64/GodPlanet.

Alle Namen, Werte, Karten und Nachrichten sind erfunden und deterministisch
(--seed); es wird keine fremde Datendatei gelesen oder kopiert.
Dateiaufbau nach orig/src/vpa64/src/vpa: vpainit.pas (LoadPlanetsData,
CheckDataFiles, ReadData), rst_trn.pas (UnpackRST), vpadata.pas (Records).

Aufruf:  make_testgame.py ZIELORDNER [--player 1] [--turn 12] [--host thost|phost]
                          [--seed 4711] [--second VOLK]
"""
import argparse, math, os, random, struct
from types import SimpleNamespace as NS

RACES = [  # 30 / 20 / 12 Zeichen
 ("The Aurora Federation", "The Aurorans", "Aurora"),
 ("The Basilisk Alliance", "The Basilisks", "Basilisk"),
 ("The Corvid Empire", "The Corvids", "Corvid"),
 ("The Drakon Clans", "The Drakons", "Drakon"),
 ("The Ember Pirates", "The Embers", "Ember"),
 ("The Forge Collective", "The Forged", "Forge"),
 ("The Geode People", "The Geodes", "Geode"),
 ("The Halcyon Empire", "The Halcyons", "Halcyon"),
 ("The Iron Automata", "The Automata", "Automata"),
 ("The Juniper Rebels", "The Junipers", "Juniper"),
 ("The Kestrel Colonies", "The Kestrels", "Kestrel")]
HULLN = ["Scout","Freighter","Escort","Frigate","Destroyer","Cruiser","Carrier","Tanker","Battleship","Transport"]
PICS = [9,10,13,14,16,18,6,29,7,20,11,15,17,12,31,32,19,33,11,5,45,46,47,49,50,55,54,58,60,59,57,56,61,66,68,62,63,65,64,67,69,72,73,74,74,76,77,78,47,79,86,84,84,85,87,88,89,90,97,98,99,100,101,102,104,104,103,105,106,107,108,109,110,112,113,114,86,117,118,122,120,119,121,123,124,128,129,131,132,133,134,135,136,137,140,141,142,143,144,146,148,147,149,33,33]   # picture numbers of the standard ship list
SYL1 = ["Al","Be","Cor","Dra","El","Fen","Gor","Hel","Is","Jun","Kal","Lor","Mir","Nor","Or","Pel","Quo","Rin","Sol","Tar"]
SYL2 = ["dan","vos","mir","tek","lun","rax","sen","dor","phi","gar"]


def s(t, n):
    b = t.encode("cp437")[:n]
    return b + b" " * (n - len(b))


def h(*v):
    """Pascal integer: 16 Bit, little endian."""
    return struct.pack("<%dH" % len(v), *[x & 0xFFFF for x in v])


def l4(*v):
    return struct.pack("<%di" % len(v), *v)


def ring(d2):
    return math.sqrt(d2)


def spec_files(rnd):
    f = {}
    beams = ["Pulse Lamp","Ion Needle","Arc Beam","Plasma Lance","Prism Ray","Quark Beam","Storm Blaster","Nova Lance","Rift Beam","Star Cutter"]
    f["BEAMSPEC.DAT"] = b"".join(
        s(n, 20) + h(1 + 6*i, 1, i//3, i//4, 1 + i, 1 + i, 5 + 6*i, 3 + 6*i) for i, n in enumerate(beams))
    torps = ["Mark A Dart","Ion Dart","Arc Bomb","Plasma Dart","Mark B Dart","Quark Dart","Mark C Dart","Nova Dart","Rift Dart","Star Dart"]
    f["TORPSPEC.DAT"] = b"".join(
        s(n, 20) + h(1 + 5*i, 2 + 10*i, 1, 1 + i//4, i//5, 2 + i//4, 1 + i, 4 + 9*i, 6 + 7*i) for i, n in enumerate(torps))
    eng = ["Spark Drive 1","Spark Drive 2","Spark Drive 3","Warp Coil 4","Warp Coil 5","Warp Coil 6","Fold Drive 7","Fold Drive 8","Rift Drive 9"]
    rec = []
    for i, n in enumerate(eng):
        good = i + 1
        # Verbrauch je 100 kt: bis zur Nennstufe w^2*100, darueber stark steigend
        burn = [w*w*100 if w <= good else w*w*100 + (w - good)*w*w*90 for w in range(1, 10)]
        rec.append(s(n, 20) + h(1 + 30*i, 5, 5 + i//2, 2*i, 1 + i) + l4(*burn))
    f["ENGSPEC.DAT"] = b"".join(rec)
    hulls, rows = [], []
    for i in range(1, 106):
        size = 1 + (i*7) % 10
        kind = HULLN[(i*7) % 10]
        cargo = 200*size if kind in ("Freighter", "Transport") else 20 + 15*size
        fuel = 80 + 60*size + (600 if kind == "Tanker" else 0)
        eng_n = 1 if size < 6 else 2
        beams_n = 0 if kind in ("Freighter", "Transport") else min(10, size)
        bays = size if kind == "Carrier" else 0
        launch = 0 if bays or not beams_n else min(10, size//2)
        d = NS(id=i, name="%s Class %s %d" % (SYL1[i % 20] + SYL2[i % 10], kind, i), pic=PICS[i-1] if i<=105 else 111,
               T=10 + 8*size, D=5 + 6*size, M=4 + 7*size, fuel=fuel, crew=10 + 40*size, eng=eng_n,
               mass=30 + 35*size, tech=min(10, size), cargo=cargo, bays=bays, launch=launch, beams=beams_n, cost=20 + 45*size)
        hulls.append(d)
        rows.append(s(d.name, 30) + h(d.pic, 1, d.T, d.D, d.M, d.fuel, d.crew, d.eng, d.mass, d.tech,
                                       d.cargo, d.bays, d.launch, d.beams, d.cost))
    f["HULLSPEC.DAT"] = b"".join(rows)
    th = [[(r*9 + k) % 105 + 1 for k in range(20)] for r in range(11)]
    f["TRUEHULL.DAT"] = b"".join(h(*r) for r in th)
    return f, hulls, th


def make(args):
    rnd = random.Random(args.seed)
    files, hulls, th = spec_files(rnd)
    me, turn = args.player, args.turn
    files["RACE.NM"] = b"".join(s(r[0], 30) for r in RACES) + b"".join(s(r[1], 20) for r in RACES) + b"".join(s(r[2], 12) for r in RACES)

    # ---- Karte: 200 Planeten in 1100..2900, Mindestabstand 45 ly, Rest (201..500) = 0,0
    xy = []
    while len(xy) < 200:
        p = (rnd.randint(1100, 2900), rnd.randint(1100, 2900))
        if all((p[0]-q[0])**2 + (p[1]-q[1])**2 >= 45*45 for q in xy):
            xy.append(p)
    files["XYPLAN.DAT"] = b"".join(h(x, y, 0) for x, y in xy) + h(0, 0, 0)*300
    names = []
    for i in range(500):
        names.append("%s%s %s" % (SYL1[i % 20], SYL2[(i//20) % 10], ["Prime", "Minor", "Major"][i//200]) if i < 500 else "")
    files["PLANET.NM"] = b"".join(s(n, 20) for n in names)
    files["STORM.NM"] = b"".join(s("Storm " + SYL1[i % 20] + SYL2[i % 10] + str(i + 1), 20) for i in range(50))

    out = {}
    races = [me] + ([args.second] if args.second else [])
    # Heimatwelten: fuer jedes Volk der Planet, der seinem Kreispunkt am naechsten liegt
    home = {}
    for r in range(1, 12):
        a = 2*math.pi*(r - 1)/11
        cx, cy = 2000 + 600*math.cos(a), 2000 + 600*math.sin(a)
        home[r] = min((i for i in range(200) if i not in home.values()), key=lambda i: (xy[i][0]-cx)**2 + (xy[i][1]-cy)**2)
    dist = lambda i, j: math.hypot(xy[i][0]-xy[j][0], xy[i][1]-xy[j][1])
    own = {}                       # Planet -> Volk
    for r in range(1, 12):
        free = sorted((i for i in range(200) if i not in own and i not in home.values()), key=lambda i: dist(i, home[r]))
        for i in [home[r]] + free[:9]:
            own[i] = r
    planets = {}                   # id (1-basiert) -> PDATA-Record
    for i, r in own.items():
        hw = i == home[r]
        nat = rnd.randint(1, 9) if rnd.random() < 0.4 and not hw else 0
        col = 80000 if hw else rnd.randint(50, 3000)
        surf = [rnd.randint(50, 900) for _ in range(4)]
        core = [rnd.randint(500, 6000) for _ in range(4)]
        planets[i + 1] = (h(r, i + 1) + s("%03d" % rnd.randint(101, 999), 3) +
            h(min(200, col//100) if hw else rnd.randint(5, 40), 100 if hw else rnd.randint(5, 40), 60 if hw else rnd.randint(1, 30)) +
            l4(*surf) + l4(col, 800 if hw else rnd.randint(10, 200), 9000 if hw else rnd.randint(0, 400)) + l4(*core) +
            h(*[rnd.randint(10, 100) for _ in range(4)]) + h(8, 5 if nat else 0, 90, 85 if nat else 0,
              rnd.randint(1, 9) if nat else 0) + l4(rnd.randint(2000, 60000) if nat else 0) + h(nat, 50 if hw else rnd.randint(20, 80), 0))
        assert len(planets[i + 1]) == 85
    # ---- Schiffe: 15 eigene, je 5 fuer zwei Nachbarn => 25
    foes = sorted((r for r in range(1, 12) if r != me), key=lambda r: dist(home[r], home[me]))[:2]
    ships, sid = {}, 0
    for r, cnt in ((me, 15), (foes[0], 5), (foes[1], 5)):
        mine = sorted((i for i in own if own[i] == r), key=lambda i: dist(i, home[r]))
        for k in range(cnt):
            sid += 1
            hu = hulls[th[r - 1][k % 20] - 1]
            if r == me:
                pos = xy[mine[k % len(mine)]] if k % 3 else xy[home[r]]
                if k == 14:
                    pos = (xy[home[r]][0] + 37, xy[home[r]][1] - 22)
            else:                  # Fremde nahe der eigenen Heimatwelt, damit sie sichtbar sind
                pos = (xy[home[me]][0] + rnd.randint(-250, 250), xy[home[me]][1] + rnd.randint(-250, 250))
            tgt = xy[mine[(k + 3) % len(mine)]]
            wx, wy = (tgt[0]-pos[0], tgt[1]-pos[1]) if k % 2 else (0, 0)
            ships[sid] = NS(id=sid, owner=r, hull=hu, x=pos[0], y=pos[1], wx=wx, wy=wy, warp=8 if (wx or wy) else 0,
                            engine=min(9, 6 + k % 4), beam=1 + k % 10 if hu.beams else 0, tl=1 + (k*3) % 10 if hu.launch else (0),
                            tf=(5*hu.bays if hu.bays else 6*hu.launch), mission=[1, 2, 3, 5, 11][k % 5] if k < 10 else 0,
                            dam=12 if k == 4 else 0, name="%s %s" % (["Star", "Iron", "Swift", "Brave", "Silent"][k % 5], SYL1[(k*3 + r) % 20] + SYL2[k % 10]))
    if args.tow:                   # tows, chains, rings and interceptors at few places, for the simulated turn
        t = random.Random(args.tow)
        hxy = xy[home[me]]
        places = [(hxy[0] + t.randint(-90, 90), hxy[1] + t.randint(-90, 90)) for _ in range(4)] + [hxy]
        q_ = list(ships.values())
        for q in q_:
            q.x, q.y = t.choice(places)
            q.hull = hulls[th[q.owner - 1][t.randrange(20)] - 1]
            q.tf = 5*q.hull.bays if q.hull.bays else 6*q.hull.launch
            q.wx, q.wy = t.choice([(0, 0), (t.randint(-150, 150), t.randint(-150, 150)), (t.randint(-20, 20), t.randint(-20, 20))])
            q.warp = t.choice([0, 3, 5, 7, 8, 9]); q.engine = t.randint(3, 9)
            q.fuel = t.choice([0, 5, 24, 25, 40, int(q.hull.fuel*.5), q.hull.fuel, q.hull.fuel])
        for q in q_:
            near = [z for z in q_ if z.id != q.id and (z.x, z.y) == (q.x, q.y)]
            m = t.random()
            q.mission, q.tow, q.int = 0, 0, 0
            if m < .55 and near:
                q.mission, q.tow = 7, t.choice(near).id
            elif m < .75:
                q.mission, q.int = 8, t.choice([z for z in q_ if z.id != q.id]).id
        if args.host == "phost":
            y = lambda: t.choice(["Yes", "No"])
            cfg = ["%% PHost", "AllowAlternativeTowing = " + y(), "TowStrengthEngineScale = %d" % t.choice([1, 1, 3]), "TowStrengthDistanceScale = %d" % t.choice([19, 19, 5]),
                   "TowedShipsBreakFree = " + y(), "AllowOneEngineTowing = " + y(), "AllowTowCloakedShips = " + y()]
            if t.random() < .7:
                cfg.append("TowedShipsCooperate = " + t.choice(["Yes", "No", "Allies"]))
            files["PCONFIG.SRC"] = ("\r\n".join(cfg).replace("%%", "%") + "\r\n").encode()
    def shiprec(q):
        hu = q.hull
        n = h(q.id, q.owner) + s("%03d" % rnd.randint(101, 999), 3) + h(q.warp, q.wx, q.wy, q.x, q.y)
        n += h(q.engine, hu.id, q.beam, hu.beams, hu.bays, q.tl, q.tf, hu.launch)
        n += h(q.mission, 0, getattr(q, "tow", 0), q.dam, hu.crew, 10)
        n += s(q.name, 20) + h(getattr(q, "fuel", int(hu.fuel*0.7)), 2, 3, 4, 5) + h(*([0]*14)) + h(getattr(q, "int", 0), 50)
        assert len(n) == 107
        return n
    def mass(q):
        return q.hull.mass + int(q.hull.fuel*0.7) + 24 + q.tf
    # ---- Basen: 3 je Volk
    def bases(r):
        ids = [home[r]] + sorted((i for i in own if own[i] == r and i != home[r]), key=lambda i: dist(i, home[r]))[:2]
        recs = []
        for n, i in enumerate(sorted(ids)):
            hw = i == home[r]
            tech = (8, 7, 6, 7) if hw else (3, 2, 4, 3)
            store_h = [1 if k < 2 else 0 for k in range(20)]
            b = h(i + 1, r, 50 if hw else 10, 0 if hw else 5*n, *tech)
            b += h(0, 0, 0, 0, 0, 0, 2 if hw else 0, 0, 0) + h(*store_h) + h(*[4 if k == 2 else 0 for k in range(10)])
            b += h(*[3 if k == 3 else 0 for k in range(10)]) + h(*[20 if k == 3 else 0 for k in range(10)])
            b += h(20 if hw else 5, 0, 0, 0) + (h(1, 7, 3, 2, 4, 1, 0) if hw else h(*([0]*7)))
            assert len(b) == 156
            recs.append(b)
        return recs
    mines_ = [  # id, Volk, Radius, Versatz zur Heimatwelt, Web (Netzminen: Volk 12 in KORE)
        (1, me, 60, (30, 40), 0), (2, me, 25, (-90, 20), 0), (3, foes[0], 45, (150, -110), 0), (4, 12, 35, (-160, -120), 1)]
    stamp = b"12-20-2026" + b"08:15:30"
    hx, hy = xy[home[me]]

    # Kampfaufzeichnung: eigenes Schiff gegen fremdes Schiff (THost-Format, 100 Byte)
    def vcr(a, b, seed):
        def side(q):
            hu = q.hull
            return s(q.name, 20) + h(0, hu.crew, q.id) + bytes([q.owner, q.owner]) + h(
                hu.pic, q.beam, hu.beams, hu.bays, q.tl if hu.launch else 0, q.tf, hu.launch)
        v = h(seed, 0, 0, 0) + h(a.hull.mass, b.hull.mass) + side(a) + side(b) + h(100, 100)
        assert len(v) == 100
        return v

    def messages(r):
        hw = home[r]; px, py = xy[hw]
        foe = foes[0]; scan = min((i for i in own if own[i] == foe), key=lambda i: dist(i, hw))
        first = [q for q in ships.values() if q.owner == r]
        sh = first[0].id if first else 1
        m = [
         ["(-r%s000)<<< Sub Space Message >>>" % "123456789AB"[foe - 1], "FROM: " + RACES[foe - 1][0], "  TO: " + RACES[r - 1][0], "",
          "Greetings from the test bench.", "This message contains no game data."],
         ["(-s0%03d)<<< SENSOR SWEEP >>>" % sh, "", "From: " + (first[0].name if first else "Ship"), "",
          "Sensor sweep of planet ID# %d" % (scan + 1), "Colonists of the following", "style live here >>> " + RACES[foe - 1][2], "Moderate industrial activity."],
         ["(-i0001)<<< ION Advisory >>>", "Space Station Testbench", "", "Ion Disturbance", "At: (%d , %d)" % (px + 120, py + 90),
          "Voltage : 80", "Heading : 45", "Speed   : Warp 5", "Radius  : 70", "System is growing"],
         ["(-l0001)<<< Sub Space Message >>>", "", "From: Mine Layer", "", "We have converted our", "torpedoes into mines.",
          "3600 mine units are laid", "at (%d , %d)" % (px + 30, py + 40), "Mine field ID# 1"],
         ["(-h0000)<<< Host Configuration >>>", "", "All settings are at default.", "Turn %d of the synthetic game." % turn],
        ]
        if args.host == "phost":
            m.insert(0, ["(-h0000)<<< PHOST v4.1h >>>", "", "Synthetic PHost game."])
        return [("\r".join(t) + "\r").encode("cp437") for t in m]

    for r in races:
        sh = b"".join(shiprec(q) for q in ships.values() if q.owner == r)
        ns = len(sh)//107
        pl = [planets[k] for k in sorted(planets) if own[k - 1] == r]
        ba = bases(r)
        # Ziele: Fremde innerhalb 300 ly bis auf zwei, die nur als Radarpunkt (SHIPXY) kommen
        vis = [q for q in ships.values() if q.owner != r]
        tg = b"".join(h(q.id, q.owner, q.warp, q.x, q.y, q.hull.id, 90) + s(q.name, 20) for q in vis[:-2])
        sxy = bytearray(500*8)
        for q in ships.values():
            sxy[(q.id - 1)*8:q.id*8] = h(q.x, q.y, q.owner, mass(q))
        mine = next((q for q in ships.values() if q.owner == r and q.hull.beams and q.hull.launch), None)
        foe = next((q for q in vis if q.hull.beams), None)
        vc = [vcr(mine, foe, 17)] if mine and foe else []
        msgs = messages(r)
        score = b"".join(h(*[sum(1 for i in own if own[i] == q),
                             sum(1 for z in ships.values() if z.owner == q and z.hull.beams),
                             sum(1 for z in ships.values() if z.owner == q and not z.hull.beams), 3]) for q in range(1, 12))
        pw2 = [rnd.randint(40, 120) for _ in range(10)]
        pw = bytes(ord(c) - 32 + pw2[9 - i] for i, c in enumerate("NOPASSWORD")) + bytes(pw2)
        sections = {}
        sections["ship"] = h(ns) + sh
        sections["target"] = h(len(tg)//34) + tg
        sections["pdata"] = h(len(pl)) + b"".join(pl)
        sections["bdata"] = h(len(ba)) + b"".join(ba)
        sections["shipxy"] = bytes(sxy)
        csum = lambda b: sum(b) & 0xFFFFFFFF
        sections["gen"] = stamp + score + h(r) + pw + struct.pack("<3I", csum(sections["ship"]), csum(sections["pdata"]), csum(sections["bdata"])) + h(turn, sum(stamp))
        assert len(sections["gen"]) == 144
        sections["vcr"] = h(len(vc)) + b"".join(vc)
        ko = bytearray(500*8)
        for i, o, rad, (dx, dy), _ in mines_:
            ko[(i - 1)*8:i*8] = h(xy[home[me]][0] + dx, xy[home[me]][1] + dy, rad, o)
        ion = h(hx + 120, hy + 90, 70, 80, 45, 5 | 1 << 8) + bytes(49*12)
        expl = h(hx - 60, hy + 70) + bytes(49*4)
        ufo = h(12) + s("Drifting Beacon", 20) + s("Test object", 20) + s("harmless", 20) + h(hx - 200, hy - 60, 2, 270, 300, 300, 15, 0)
        assert len(ufo) == 78
        sections["kore"] = bytes(ko) + ion + expl + files["RACE.NM"] + ufo + bytes(99*78) + b"1120" + l4(0)
        # Zusammenbau: 8 Zeiger, "VER3.5"+"01", 3 Zeiger, 11 Reserve = 96 Byte; Zeiger 1-basiert
        order = ["ship", "target", "pdata", "bdata", "mdata", "shipxy", "gen", "vcr", "kore"]
        pos, off = 96, {}
        body = b""
        for n in order:
            off[n] = pos + 1
            if n == "mdata":
                p = pos + 2 + 6*len(msgs)
                sec, txt = h(len(msgs)), b""
                for t in msgs:
                    sec += l4(p + len(txt) + 1) + h(len(t)); txt += bytes((c + 13) & 255 for c in t)
                sec += txt
            else:
                sec = sections[n]
            body += sec; pos += len(sec)
        head = l4(*[off[n] for n in order[:8]]) + b"VER3.501" + l4(off["kore"], 0, 0) + bytes(44)
        assert len(head) == 96
        out["PLAYER%d.RST" % r] = head + body
    files.update(out)
    os.makedirs(args.out, exist_ok=True)
    for n, b in files.items():
        with open(os.path.join(args.out, n), "wb") as fp:
            fp.write(b)
    print("%s: %d Dateien, Volk %d, Runde %d, Heimatwelt %d (%d,%d), %d Planeten, %d Schiffe" % (
        args.out, len(files), me, turn, home[me] + 1, hx, hy, len(xy), len(ships)))


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("out")
    ap.add_argument("--player", type=int, default=1, choices=range(1, 12))
    ap.add_argument("--second", type=int, default=0, choices=range(0, 12), help="zusaetzlich PLAYERn.RST fuer dieses Volk")
    ap.add_argument("--turn", type=int, default=12)
    ap.add_argument("--host", choices=("thost", "phost"), default="thost")
    ap.add_argument("--seed", type=int, default=4711)
    ap.add_argument("--tow", type=int, default=0, help="Schlepps und Abfangen, Zufallswert")
    make(ap.parse_args())
