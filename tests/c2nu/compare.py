import argparse
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.dont_write_bytecode = True
from gen_state import gen, dumps  # noqa: E402
import mock_server  # noqa: E402

ORIG = os.environ.get("C2NU_ORIG", "/opt/godplanets/orig/src/c2nu")
GODOT = os.environ.get("GODOT", "godot")
ap = argparse.ArgumentParser()
ap.add_argument("-k", default="")
ap.add_argument("-v", action="store_true")
ap.add_argument("--keep", action="store_true")
ap.add_argument("--cover", action="store_true", help="list the lines of the originals that no test reached")
opt = ap.parse_args()

TMP = tempfile.mkdtemp(prefix="c2nucmp.")
PROJ = os.path.join(TMP, "proj")
os.mkdir(PROJ)
os.symlink(os.path.join(HERE, "..", "..", "c2nu"), PROJ + "/c2nu")
open(PROJ + "/project.godot", "w").write('config_version=5\n[application]\nconfig/name="c2nu test"\n')
PL = os.path.join(TMP, "pl")
os.mkdir(PL)
shutil.copy(ORIG + "/c2nu.pl", PL)
# IO::Socket::SSL is not installed here and is only used for https
src = open(ORIG + "/c2connect.pl").read()
open(PL + "/c2connect.pl", "w").write(src.replace("use IO::Socket::SSL;\n", ""))

WARN = re.compile(rb"^(Use of uninitialized|Name \"IO::Socket::SSL|Argument \"|Character in '|substr outside|Useless|Odd number|splice\(\) offset|isn't numeric)")
PLACE = re.compile(rb" at \S+ line \d+(, <\w*\$?\w*> (line|chunk) \d+)?\.$")


def err_norm(b):
    r = []
    for l in b.split(b"\n"):
        if WARN.match(l) and PLACE.search(l):
            continue
        r.append(PLACE.sub(b".", l))
    return b"\n".join(r)


class Side:
    def __init__(self, name):
        self.perl = name == "perl"
        self.dir = os.path.join(TMP, name)
        self.web = os.path.join(TMP, name + "web")

    def reset(self):
        for d in (self.dir, self.web):
            shutil.rmtree(d, ignore_errors=True)
            os.mkdir(d)

    def run(self, prog, args):
        WEB[0] = self.web
        if self.perl:
            p = subprocess.run(PERL + [PL + "/" + prog + ".pl"] + args, cwd=self.dir, stdin=subprocess.DEVNULL, capture_output=True, timeout=300)
            pre = (PL + "/").encode()
            return p.returncode, p.stdout.replace(pre, b""), err_norm(p.stderr.replace(pre, b"")), p.stderr
        o, e = TMP + "/o", TMP + "/e"
        env = dict(os.environ, C2NU_STDOUT=o, C2NU_STDERR=e)
        p = subprocess.run([GODOT, "--headless", "--path", PROJ, "-s", "c2nu/c2nu_cli.gd", "--"] + (["--connect"] if prog == "c2connect" else []) + ["--cwd=" + self.dir] + args,
                           stdin=subprocess.DEVNULL, capture_output=True, timeout=300, env=env)
        if b"SCRIPT ERROR" in p.stderr or b"SCRIPT ERROR" in p.stdout or b"Parse Error" in p.stderr:
            print("   GODOT:", p.stderr.decode(errors="replace")[:1500])
            FAIL.append("script error")
        return p.returncode, open(o, "rb").read(), err_norm(open(e, "rb").read()), p.stderr


WEB = [TMP]
SOCK, PORT = mock_server.serve(WEB)
API = "--api=http://127.0.0.1:%d" % PORT
FAIL = []
PERL = ["perl"]
if opt.cover:
    PERL = ["perl", "-I" + HERE, "-d:LineCov"]
    os.environ["C2NU_COVER"] = TMP + "/cover"
STAT = {}
A, B = Side("perl"), Side("port")
ADDR = re.compile(rb"HASH\(0x[0-9a-f]+\)?")
UNIX = re.compile(rb"(NextHostUnix = )(\d{6,})")
STAMP = re.compile(rb"D\d{4}-\d\d-\d\d \d\d:\d\d\t")


def tree(d):
    r = {}
    for base, _, files in os.walk(d):
        for f in files:
            p = os.path.join(base, f)
            r[os.path.relpath(p, d)] = open(p, "rb").read()
    return r


def same(name, x, y):
    if x == y:
        return True
    if name == "VPA64NU.INI":
        a, b = UNIX.search(x), UNIX.search(y)
        if a and b and abs(int(a[2]) - int(b[2])) <= 60:
            return UNIX.sub(b"", x) == UNIX.sub(b"", y)
    if name == "race.nm":        # "Player HASH(0x...)": a memory address, different in every run of Perl
        return ADDR.sub(b"HASH", x) == ADDR.sub(b"HASH", y)
    if name == "VPA64CHAT.SNT":
        return STAMP.sub(b"D\t", x) == STAMP.sub(b"D\t", y)
    return False


def show(what, x, y):
    print("   DIFF %s (%d / %d bytes)" % (what, len(x), len(y)))
    i = next((i for i, (a, b) in enumerate(zip(x, y)) if a != b), min(len(x), len(y)))
    print("     at %d\n     perl: %r\n     port: %r" % (i, x[max(0, i - 60):i + 100], y[max(0, i - 60):i + 100]))


def compare(label, prog, args, cmdname):
    ra, rb = A.run(prog, args), B.run(prog, args)
    bad = 0
    for what, i in (("exit code", 0), ("stdout", 1), ("stderr", 2)):
        x, y = ra[i], rb[i]
        if x != y:
            bad += 1
            show(what, str(x).encode() if i == 0 else x, str(y).encode() if i == 0 else y)
    ta, tb = tree(A.dir), tree(B.dir)
    ta.update({"HTTP/" + k: v for k, v in tree(A.web).items() if k == "requests.log"})
    tb.update({"HTTP/" + k: v for k, v in tree(B.web).items() if k == "requests.log"})
    for f in sorted(set(ta) | set(tb)):
        if f not in ta or f not in tb:
            bad += 1
            print("   only in", "port:" if f not in ta else "perl:", f)
        elif not same(f, ta[f], tb[f]):
            bad += 1
            show(f, ta[f], tb[f])
    s = STAT.setdefault(cmdname, [0, 0])
    s[bad > 0] += 1
    if bad:
        FAIL.append(label)
    if opt.v or bad:
        print("%s %-52s exit %d, %d files, %d bytes out" % ("FAIL" if bad else "ok  ", label, ra[0], len(ta), len(ra[1])))
        if opt.v:
            w = ra[3] and set(PLACE.sub(b"", l)[:90] for l in ra[3].split(b"\n") if WARN.match(l))
            if w:
                print("        perl warnings:", len(w))
    return ra


def scenario(name, steps):
    """steps: ("put", file, bytes) | ("web", path, bytes, mode) | ("edit", func) | ("rm", file) | (prog, args...)"""
    if opt.k not in name:
        return
    print("==", name)
    A.reset()
    B.reset()
    for st in steps:
        if st[0] == "put":
            for s in (A, B):
                open(os.path.join(s.dir, st[1]), "wb").write(st[2])
        elif st[0] == "web":
            for s in (A, B):
                f = os.path.join(s.web, st[1])
                open(f, "wb").write(st[2])
                open(f + ".mode", "w").write(st[3] if len(st) > 3 else "")
                if os.path.exists(f + ".count"):
                    os.remove(f + ".count")
        elif st[0] == "rm":
            for s in (A, B):
                if os.path.exists(os.path.join(s.dir, st[1])):
                    os.remove(os.path.join(s.dir, st[1]))
        elif st[0] == "edit":
            for s in (A, B):
                st[1](s.dir)
        else:
            run_step(name, st)


def run_step(name, st):
    prog, args = st[0], list(st[1:])
    cmd = next((a for a in args if not a.startswith("-")), args[0] if args else "(none)")
    compare(name + ": " + " ".join(args)[:60], prog, args, prog + " " + cmd)


exec(open(os.path.join(HERE, "scenarios.py")).read())

print("\n%-28s %6s %6s" % ("command", "equal", "differ"))
for k in sorted(STAT):
    print("%-28s %6d %6d" % (k, *STAT[k]))
print("%d comparisons, %d with differences" % (sum(map(sum, STAT.values())), len(FAIL)))
if opt.cover:
    can, ran = set(), set()
    for l in open(TMP + "/cover"):
        f, n, k = l.rsplit(" ", 2)
        (ran if k == "1\n" else can).add((os.path.basename(f), int(n)))
    for f in ("c2nu.pl", "c2connect.pl"):
        src = open(PL + "/" + f, encoding="latin1").read().split("\n")
        miss = sorted(n for g, n in can - ran if g == f)
        print("\n%s: %d of %d executable lines reached; not reached:" % (f, len([1 for g, n in can & ran if g == f]), len([1 for g, n in can if g == f])))
        for n in miss:
            print("  %5d %s" % (n, src[n - 1].strip()[:110]))
if opt.keep:
    print("kept:", TMP)
else:
    shutil.rmtree(TMP, ignore_errors=True)
sys.exit(1 if FAIL else 0)
