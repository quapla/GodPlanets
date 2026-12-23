#!/usr/bin/env python3
"""tow_nu.py SOURCE TARGET PLAYER SEED   copy of a planets.nu test game with tows and interceptors (ships at few places)"""
import os, random, shutil, struct, sys
src, dst, pl, seed = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
shutil.rmtree(dst, ignore_errors=True); shutil.copytree(src, dst); t = random.Random(seed)
for f in os.listdir(dst):
    if f.upper() in ("VPA64_%s.DB" % pl, "PLAYER%s.TRN" % pl): os.remove(os.path.join(dst, f))
b = bytearray(open(dst + "/ship%s.dat" % pl, "rb").read()); n = struct.unpack_from("<H", b)[0]
g = bytearray(open(dst + "/target%s.dat" % pl, "rb").read()); ng = struct.unpack_from("<H", g)[0]
W = lambda o, *v: struct.pack_into("<%dh" % len(v), b, o, *v)
x0, y0 = struct.unpack_from("<hh", b, 2 + 13)
xp = open(dst + "/xyplan.dat", "rb").read(); xy = lambda k: struct.unpack_from("<hh", xp, 6*(k - 1))
home = int(sys.argv[5]) if len(sys.argv) > 5 else 34          # planetoid of the test game
P = [(x0 + t.randint(-60, 60), y0 + t.randint(-60, 60)) for _ in range(2)] + [xy(home), xy(home), xy(t.choice([home - 1, home + 1, home + 7]))]
at = {}
for i in range(n):
    o = 2 + 107*i; p = t.choice(P); at.setdefault(p, []).append(struct.unpack_from("<h", b, o)[0])
    W(o + 7, t.choice([0, 3, 5, 7, 9]), *t.choice([(0, 0), (t.randint(-150, 150), t.randint(-150, 150)), (t.randint(-20, 20), 9)]), *p)
    W(o + 65, t.choice([0, 5, 24, 25, 40, 150, 300]))
for i in range(ng):
    o = 2 + 34*i; p = t.choice(P + [struct.unpack_from("<hh", g, o + 6)]); at.setdefault(p, []).append(struct.unpack_from("<h", g, o)[0])
    struct.pack_into("<hhh", g, o + 4, t.choice([0, 6, 9]), *p)
ids = [z for v in at.values() for z in v]
for i in range(n):
    o = 2 + 107*i; me = struct.unpack_from("<h", b, o)[0]; near = [z for z in at[struct.unpack_from("<hh", b, o + 13)] if z != me]; m = t.random()
    W(o + 33, 1, 0, 0); W(o + 103, 0)
    if m < .55 and near: W(o + 33, 7, 0, t.choice(near))
    elif m < .75: W(o + 33, t.choice([8, 8, 21])); W(o + 103, t.choice(ids))
for f, d in (("ship", b), ("target", g)):
    for e in ("dat", "dis"):
        q = "%s/%s%s.%s" % (dst, f, pl, e)
        if os.path.exists(q): open(q, "wb").write(d)
# the relation to the Crystals and the settings for their webs
q = dst + "/VPA64NU.INI"; L = open(q, "rb").read().decode("latin1").split("\n")
for i, l in enumerate(L):
    if l.startswith("7 = "): L[i] = "7 = %d,%d,%d,1,75 ; x\r" % (t.randint(-1, 4), t.randint(-1, 4), t.randint(-1, 4))
    if l.startswith("[SETTINGS]"):
        for k, v in (("webdiplomacylevel", [0, 2, 3, 100]), ("webdraindiplomacylevel", [0, 2, 4]), ("crystalwebimmunity", [0, 1, 2]), ("chainedintercept", [0, 1])):
            if t.random() < .8: L[i] += "\n%s = %d\r" % (k, t.choice(v))
open(q, "wb").write("\n".join(L).encode("latin1"))
