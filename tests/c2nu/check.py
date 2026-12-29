import argparse
import gzip
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.dont_write_bytecode = True
from gen_state import gen, dumps  # noqa: E402
import mock_server  # noqa: E402

EXPECTED = HERE + "/expected.json.gz"
LAST = "/opt/godplanets/build/c2nu_last"      # files of the last good run, for readable differences
GODOT = os.environ.get("GODOT", "godot")
ap = argparse.ArgumentParser()
ap.add_argument("-k", default="")
ap.add_argument("-v", action="store_true")
ap.add_argument("--keep", action="store_true")
ap.add_argument("--fast", action="store_true", help="without the slow ones (pauses between questions, very big game, 30 s without an answer)")
ap.add_argument("--accept", action="store_true", help="store the results as the expected ones")
opt = ap.parse_args()

TMP = tempfile.mkdtemp(prefix="c2nucmp.")
PROJ = os.path.join(TMP, "proj")
os.mkdir(PROJ)
os.symlink(os.path.join(HERE, "..", "..", "c2nu"), PROJ + "/c2nu")
open(PROJ + "/project.godot", "w").write('config_version=5\n[application]\nconfig/name="c2nu test"\n')
OLD = json.loads(gzip.open(EXPECTED).read()) if os.path.exists(EXPECTED) else {}
NEW = {}


class Side:
    proc = None

    def __init__(self, name):
        self.dir = os.path.join(TMP, name)
        self.web = os.path.join(TMP, name + "web")

    def reset(self):
        for d in (self.dir, self.web):
            shutil.rmtree(d, ignore_errors=True)
            os.mkdir(d)

    def run(self, prog, args):
        WEB[0] = self.web
        if not self.proc or self.proc.poll() is not None:
            shutil.copy(HERE + "/batch.gd", PROJ)
            self.err = open(TMP + "/godot.err", "ab+")
            self.proc = subprocess.Popen([GODOT, "--headless", "--path", PROJ, "-s", "batch.gd"], stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=self.err)
        o, e = TMP + "/o", TMP + "/e"
        n = os.path.getsize(TMP + "/godot.err")
        self.proc.stdin.write(json.dumps(dict(connect=prog == "c2connect", cwd=self.dir, args=args, o=o, e=e)).encode() + b"\n")
        self.proc.stdin.flush()
        code = None
        for l in self.proc.stdout:
            if l.startswith(b"DONE "):
                code = int(l[5:])
                break
        self.err.seek(n)
        t = self.err.read()
        if b"SCRIPT ERROR" in t or b"Parse Error" in t or code is None:
            print("   GODOT:", t.decode(errors="replace")[:1500])
            FAIL.append("script error")
        return code, open(o, "rb").read(), open(e, "rb").read()


WEB = [TMP]
SOCK, PORT = mock_server.serve(WEB)
API = "--api=http://127.0.0.1:%d" % PORT
FAIL = []
STAT = {}
SLOW = []
B = Side("port")
UNIX = re.compile(rb"(NextHostUnix = )(\d{6,})")
STAMP = re.compile(rb"D\d{4}-\d\d-\d\d \d\d:\d\d\t")


def tree(d):
    r = {}
    for base, _, files in os.walk(d):
        for f in files:
            p = os.path.join(base, f)
            r[os.path.relpath(p, d)] = open(p, "rb").read()
    return r


def norm(name, b):
    """without what differs from run to run: port, folder, time"""
    b = b.replace(b"127.0.0.1:%d" % PORT, b"SERVER").replace(TMP.encode(), b"TMP")
    if name == "VPA64NU.INI":
        b = UNIX.sub(b"\\1", b)
    if name == "VPA64PLAYERS.INI":
        b = b.replace(time.strftime("%Y-%m-%d", time.gmtime()).encode(), b"TODAY")
        b = re.sub(rb"(?m)^(LastSeen = ).*?(?=\r?$)", rb"\1", b)        # some days before today
    if name == "VPA64NUT.TXT":
        b = re.sub(rb"(?m)^(clock = ).*?(?=\r?$)", rb"\1", b)
    if name == "VPA64CHAT.SNT":
        b = STAMP.sub(b"D\t", b)
    return b


def show(what, x, y):
    print("   DIFF %s (%d / %d bytes)" % (what, len(x), len(y)))
    i = next((i for i, (a, b) in enumerate(zip(x, y)) if a != b), min(len(x), len(y)))
    print("     at %d\n     expected: %r\n     now:      %r" % (i, x[max(0, i - 60):i + 100], y[max(0, i - 60):i + 100]))


def compare(label, prog, args, cmdname):
    t0 = time.time()
    code, out, err = B.run(prog, args)
    if time.time() - t0 > 1.5:
        SLOW.append((round(time.time() - t0, 1), label))
    t = {"exit code": str(code).encode(), "stdout": out, "stderr": err, **tree(B.dir), **{"HTTP/" + k: v for k, v in tree(B.web).items() if k == "requests.log"}}
    t = {k: norm(k, v) for k, v in t.items()}
    label = label.replace(":%d" % PORT, ":PORT")
    key = "%s #%d" % (label, sum(k.startswith(label + " #") for k in NEW))
    NEW[key] = {k: hashlib.sha256(v).hexdigest()[:20] for k, v in sorted(t.items())}
    keep = os.path.join(LAST, hashlib.sha256(key.encode()).hexdigest()[:16])
    old = OLD.get(key)
    bad = 0
    if old is None:
        bad = 1
        print("   new:", key)
    else:
        for f in sorted(set(old) | set(NEW[key])):
            if old.get(f) != NEW[key].get(f):
                bad += 1
                p = os.path.join(keep, f.replace("/", "_"))
                if f in t and f in old and os.path.exists(p):
                    show(f, open(p, "rb").read(), t[f])
                else:
                    print("   DIFF", f, "missing now" if f not in t else "new file" if f not in old else t[f][:200])
    if not bad or opt.accept:
        os.makedirs(keep, exist_ok=True)
        for k, v in t.items():
            open(os.path.join(keep, k.replace("/", "_")), "wb").write(v)
    s = STAT.setdefault(cmdname, [0, 0])
    s[bad > 0] += 1
    if bad:
        FAIL.append(label)
    if opt.v or bad:
        print("%s %s" % ("FAIL" if bad else "ok  ", key))


SLOWNAMES = ("unpack big", "players", "slots own players", "slots full players", "slots horwasp players", "slots same players", "rules44 net")


def scenario(name, steps):
    """steps: ("put", file, bytes) | ("web", path, bytes, mode) | ("edit", func) | ("rm", file) | (prog, args...)"""
    if opt.k not in name or opt.fast and name in SLOWNAMES:
        return
    print("==", name)
    B.reset()
    for st in steps:
        if st[0] == "put":
            for s in (B,):
                open(os.path.join(s.dir, st[1]), "wb").write(st[2])
        elif st[0] == "web":
            for s in (B,):
                f = os.path.join(s.web, st[1])
                open(f, "wb").write(st[2])
                open(f + ".mode", "w").write(st[3] if len(st) > 3 else "")
                if os.path.exists(f + ".count"):
                    os.remove(f + ".count")
        elif st[0] == "rm":
            for s in (B,):
                if os.path.exists(os.path.join(s.dir, st[1])):
                    os.remove(os.path.join(s.dir, st[1]))
        elif st[0] == "edit":
            for s in (B,):
                st[1](s.dir)
        else:
            run_step(name, st)


def run_step(name, st):
    prog, args = st[0], list(st[1:])
    cmd = next((a for a in args if not a.startswith("-")), args[0] if args else "(none)")
    compare(name + ": " + " ".join(args)[:60], prog, args, prog + " " + cmd)


exec(open(os.path.join(HERE, "scenarios.py")).read())

print("\n%-28s %6s %6s" % ("command", "good", "bad"))
for k in sorted(STAT):
    print("%-28s %6d %6d" % (k, *STAT[k]))
print("%d checks, %d bad" % (sum(map(sum, STAT.values())), len(FAIL)))
lost = [k for k in OLD if k not in NEW] if not opt.k and not opt.fast else []
if lost:
    print("no longer run:", lost)
    FAIL += lost
if opt.accept:
    if opt.k or opt.fast:
        NEW = {**OLD, **NEW}
    open(EXPECTED, "wb").write(gzip.compress(json.dumps(NEW, sort_keys=True).encode(), mtime=0))
    print("stored:", len(NEW))
if opt.v:
    print("slow:", SLOW)
if opt.keep:
    print("kept:", TMP)
else:
    shutil.rmtree(TMP, ignore_errors=True)
sys.exit(1 if FAIL else 0)
