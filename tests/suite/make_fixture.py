#!/usr/bin/env python3
"""A suite folder for the tests: make_fixture.py FOLDER [EN|DE] (invented games and players)."""
import os, sys, stat, zipfile
d = sys.argv[1]; lang = sys.argv[2] if len(sys.argv) > 2 else "EN"
def w(p, t, x=False):
    p = os.path.join(d, p); os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, "wb").write(t if isinstance(t, bytes) else t.replace("\n", "\r\n" if not x else "\n").encode("cp1252"))
    if x: os.chmod(p, 0o755)
w("VPA64SUITE.INI", f"""; my own remark
[Global]
Language={lang}
AutoCheckMinutes=0
GamesDir=games
Count=4

; first game
[Game1]
Dir=ALPHA
Title=Alpha game
Host=NU
HostId=100
Player=1
Status=geholt

; second game
[Game2]
Dir=BETA
Title=Beta game
Host=NU
HostId=200
; a remark inside
Player=2
Randmax=1
Status=fertig


; third game
[Game3]
Dir=GAMMA
Title=Gamma files
Host=FILE
Player=3
Inbox=Up-Down
RstFile=player3.rst
Outbox=out
[Game4]
Dir=DELTA
Title=Delta files
Host=FILE
Player=3
""")
def players(rows):
    t = "[INFO]\nDate=2026-12-20 10:00\n"
    for k, name, race, tog in rows:
        t += f"[{k}]\nName={name}\nRace={race}\n"
        if tog is not None:
            t += f"Together={len(tog)}\n" + "".join(f"T{i+1}={x}\n" for i, x in enumerate(tog))
    return t
w("games/ALPHA/VPA64PLAYERS.INI", players([
  (1, "myself", 1, []),
  (2, "Zeta", 6, ["11,Sector Eleven,finished,1,1,6,3,11,Classic", "12,Sector Twelve,running,2,0,7,0,11,A very long description, with a comma"]),
  (3, "anna", 12, ["13,Sector X,idropped,3,5,8,2,11,Standard", "14,Sector Y,finished,1,2,2,2,11,Team", "15,Sector Z,hedropped,1,0,2,0,11,Blitz"]),
  (4, "newcomer", 4, []), (5, "olddata", 5, None)]))
w("games/BETA/VPA64PLAYERS.INI", players([
  (1, "Anna", 3, ["13,Sector X,idropped,3,5,8,2,11,Standard", "16,Sector Q,other,9,0,10,0,8,Big"]), (2, "myself", 2, [])]))
w("games/ALPHA/VPA64NU.INI", "[GAME]\nTurn=17\nRace=1\nNuIniFormat = 34\n[VCRS]\n[HULLSPECIAL]\n[RACEHULLS]\n")
w("games/BETA/VPA64NU.INI", "[GAME]\nTurn=9\nRace=6\nNuIniFormat = 34\n")
w("games/ALPHA/c2rst.txt", "{}")
w("games/ALPHA/c2nu.ini", "user=tester\napikey=test-only\n")
w("games/ALPHA/VPA64CHAT.TXT", b"5\t16\t2026-12-01\tI\t2\tHello there\r\n6\t17\t2026-12-02\tP\t3\tGr\x81\xe1e an alle\r\nm1\t17\t\tI\t2\tnote\r\n")
# GAMMA: a good turn, only the unpacked result as VPA leaves it; DELTA: a tax of 200 %, with the RST
import struct, subprocess, tempfile
t = tempfile.mkdtemp(); subprocess.run([sys.executable, "-I", os.path.join(os.path.dirname(os.path.abspath(__file__)), "../gamedata/make_testgame.py"), t + "/s", "--host", "thost", "--second", "3"], check=True, stdout=subprocess.DEVNULL)
rst = open(t + "/s/PLAYER3.RST", "rb").read(); at = [x - 1 for x in struct.unpack_from("<8i", rst)]
part = lambda k, size: rst[at[k]:at[k] + 2 + size * struct.unpack_from("<H", rst, at[k])[0]]
stamp = rst[at[6]:at[6] + 18]; planet = struct.unpack_from("<H", rst, at[2] + 4)[0]
def trn(*cmds):
    tab, body, pos = b"", b"", 28 + (1 + 4 * len(cmds) if cmds else 0)
    for c in cmds: tab += struct.pack("<i", pos + len(body) + 1); body += c
    return struct.pack("<hi18shh", 3, len(cmds), stamp, 0, sum(stamp)) + (b"\0" + tab if cmds else b"") + body + bytes(256)
for g in ("GAMMA", "DELTA"):
    for n in ("XYPLAN", "HULLSPEC", "ENGSPEC", "BEAMSPEC", "TORPSPEC", "TRUEHULL"): w(f"games/{g}/{n}.DAT", open(f"{t}/s/{n}.DAT", "rb").read())
w("games/GAMMA/PLAYER3.TRN", trn(struct.pack("<hhh", 32, planet, 5))); w("games/GAMMA/GEN3.DAT", stamp + bytes(139))
for n, k, size in (("SHIP", 0, 107), ("PDATA", 2, 85), ("BDATA", 3, 156)): w(f"games/GAMMA/{n}3.DIS", part(k, size))
w("games/DELTA/PLAYER3.TRN", trn(struct.pack("<hhh", 32, planet, 200))); w("games/DELTA/player3.rst", rst)
subprocess.run(["rm", "-r", t])
w("Planets VCR Sim.exe", "x")
z = zipfile.ZipFile(os.path.join(d, "games/startup.zip"), "w")
z.writestr("REG.KEY", "key"); z.writestr("sub/a.txt", "a"); z.writestr("VPA64NU.INI", "new"); z.writestr("../evil.txt", "no"); z.close()
