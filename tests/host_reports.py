#!/usr/bin/env python3
"""What PHost and THost report about mines and cloaks, read by VPA64 (S137 to S140).   python3 tests/host_reports.py
Works on a copy of the PHost game of play.py; looks at the saved data base and at the text output."""
import os, re, shutil, struct, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE); TMP = tempfile.mkdtemp(); count = [0]
bad = 0

def play(game, *keys):
    r = subprocess.run([sys.executable, 'tests/play.py', game, 'wait:3', *keys], cwd=ROOT, env={**os.environ, 'PLAYER': '1'}, capture_output=True, text=True, timeout=120)
    count[0] += 1; to = os.path.join(TMP, 'r%d' % count[0]); shutil.copytree(r.stdout.strip().split()[-1], to); return to, r.stdout

BASE, _ = play('phost', 'wait:1')

def new():
    count[0] += 1; d = os.path.join(TMP, 'g%d' % count[0]); shutil.copytree(BASE, d)
    for f in ('VPA64_1.DB', 'UTIL1.DAT', 'KORE1.DAT'):
        if os.path.exists(os.path.join(d, f)): os.remove(os.path.join(d, f))
    return d

def util(d, *recs):
    stamp = open(d + '/GEN1.DAT', 'rb').read()[:18]
    recs = [(13, stamp + struct.pack('<4H', 12, 1, 4, 1) + bytes(120)), *recs]
    open(d + '/UTIL1.DAT', 'wb').write(b''.join(struct.pack('<HH', t, len(x)) + x for t, x in recs))

def mines(d):
    """{id: units} of the newest turn"""
    b = open(d + '/VPA64_1.DB', 'rb').read(); p = b.rfind(b'MINE')
    if p < 0: return {}
    size, n = struct.unpack_from('<lh', b, p + 4); st = size // n
    return {struct.unpack_from('<h', b, p + 10 + i * st)[0]: struct.unpack_from('<i', b, p + 10 + i * st + st - 6)[0] for i in range(n)}

def sweeper(d, fuel):
    """the first ship sweeps, the others do not; -> where it is"""
    s = bytearray(open(d + '/SHIP1.DAT', 'rb').read()); n = struct.unpack('<H', s[:2])[0]
    for i in range(n): struct.pack_into('<H', s, 2 + i * 107 + 33, 1 if i else 2)
    struct.pack_into('<H', s, 2 + 65, fuel); open(d + '/SHIP1.DAT', 'wb').write(s); return struct.unpack_from('<HH', s, 15)

def check(name, got, want):
    global bad; ok = got == want; bad += not ok; print('  %s %s%s' % ('ok    ' if ok else 'FAILED', name, '' if ok else ': %r, not %r' % (got, want)))

def field(i, x, y, u): return 0, struct.pack('<4HlHHH', i, x, y, 9, u, 0, 0, 0)
def pair(a, b, u): return 29, struct.pack('<6Hl', 2100, 2000, a, 2120, 2000, b, u)
def one(a, u): return 53, struct.pack('<3Hl', 2100, 2000, a, u)
def two(m): return m.get(77), m.get(78)

END = ('Return', 'wait:1', 'alt+x', 'wait:2')
A, B = field(77, 2100, 2000, 900), field(78, 2120, 2000, 400)
d = new(); util(d, A, B, pair(77, 78, 300), one(77, 50)); r, _ = play(d, *END)
check('explosions after the report', two(mines(r)), (550, 100)); r, _ = play(r, *END); check('... and read again', two(mines(r)), (550, 100))
d = new(); util(d, A, B, pair(77, 78, 400)); r, _ = play(d, *END); check('a field that is gone', two(mines(r)), (500, 0))
d = new(); util(d, pair(77, 78, 300), A); r, _ = play(d, *END); check('explosions before the report', two(mines(r)), (900, None))
for before, now, stays in ((0, 0, True), (15, 0, False), (100, 90, False)):
    d = new(); x, y = sweeper(d, before); util(d, field(77, x + 60, y, 900)); r, _ = play(d, *END)
    if os.path.exists(r + '/UTIL1.DAT'): os.remove(r + '/UTIL1.DAT')
    g = bytearray(open(r + '/GEN1.DAT', 'rb').read()); struct.pack_into('<H', g, 153, 13); g[:18] = b'12-28-202610:00:00'; open(r + '/GEN1.DAT', 'wb').write(g)
    sweeper(r, now); r, _ = play(r, *END); check('sweeper, fuel %d then %d' % (before, now), 77 in mines(r), stays)
d = new(); t = b'(-m0000)<<< Long Range Sensors >>>\rMine fields exploding!\rDetected 1 explosions\rfrom minefield at (1345, 2073).\r'
open(d + '/MDATA1.DAT', 'wb').write(struct.pack('<HIH', 1, 9, len(t)) + bytes((c + 13) & 255 for c in t)); _, o = play(d, *END)
check('explosions of one field, message', bool(re.search(r'Bad |VPA64.MSG line', o)), False)
shutil.rmtree(TMP); print('host reports:', 'FAILED' if bad else 'ok'); sys.exit(bool(bad))
