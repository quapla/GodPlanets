#!/usr/bin/env python3
"""Erzeugt documentation/FUNCTION_MATRIX.md: jede Prozedur und Funktion der Pascal-Units.

Aufruf: function_matrix.py [--src ORDNER] [--out DATEI]
Status kommt aus PORTING_MATRIX.md (tests/coverage.py)."""
import argparse, os, re

HEAD = re.compile(r"\b(?:class\s+)?(procedure|function|constructor|destructor|operator)\s+([A-Za-z_]\w*(?:\.\w+)?)?", re.I)
TOK = re.compile(r"\b(begin|end|case|asm|try|record|object|class|procedure|function|constructor|destructor|forward|external|implementation|interface|program|unit)\b|;", re.I)


def blank(src):
    """Kommentare und Zeichenketten durch Leerzeichen ersetzen (Zeilen bleiben erhalten)."""
    out, i, n = [], 0, len(src)
    keep = lambda t: "".join(c if c == "\n" else " " for c in t)
    while i < n:
        c = src[i]
        if c == "{":
            j = src.find("}", i); j = n if j < 0 else j + 1
        elif src.startswith("(*", i):
            j = src.find("*)", i + 2); j = n if j < 0 else j + 2
        elif src.startswith("//", i):
            j = src.find("\n", i); j = n if j < 0 else j
        elif c == "'":
            j = i + 1
            while j < n and src[j] not in "'\n":
                j += 1
            j = min(n, j + 1)
        else:
            out.append(c); i += 1; continue
        out.append(keep(src[i:j])); i = j
    return "".join(out)


def routines(text):
    """(Name, Zeile, letzte Zeile, Tiefe) aller Routinen mit Rumpf."""
    t = blank(text)
    m = re.search(r"\bimplementation\b", t, re.I)
    pos = m.end() if m else 0
    line = lambda p: t.count("\n", 0, p) + 1
    res, stack = [], []                      # stack: [name, start, tiefe_begin, offen]
    paren = 0
    while True:
        m = TOK.search(t, pos)
        if not m:
            break
        w, pos = m.group(0).lower(), m.end()
        if w in ("procedure", "function", "constructor", "destructor"):
            h = HEAD.match(t, m.start())
            if not h or not h.group(2):
                continue                     # Prozedurtyp
            if stack and stack[-1][2] == -1:
                stack[-1][2] = 0 if stack[-1][3] else -1
            # Kopf bis zum Semikolon ausserhalb der Klammern
            p, d = h.end(), 0
            while p < len(t) and not (t[p] == ";" and d == 0):
                d += {"(": 1, ")": -1}.get(t[p], 0); p += 1
            # Direktiven: forward/external = kein Rumpf
            q, nobody = p + 1, False
            while True:
                k = re.match(r"\s*(forward|external|far|near|virtual|cdecl|stdcall|assembler|inline|overload|interrupt|override|abstract|register|export|static)\b[^;]*;", t[q:], re.I)
                if not k:
                    break
                nobody |= k.group(1).lower() in ("forward", "external", "abstract")
                q += k.end()
            pos = q
            before = t[max(0, m.start() - 40):m.start()]
            if nobody or re.search(r"[=:(,]\s*$", before):
                continue
            if types and types[-1] > 0:
                continue
            stack.append([h.group(2), m.start(), -1, False])
            continue
        if w in ("record", "object", "class"):
            if not stack or stack[-1][2] <= 0:
                if re.search(r"=\s*(packed\s+)?$|:\s*(packed\s+)?$|\bof\s+(packed\s+)?$", t[max(0, m.start() - 30):m.start()], re.I):
                    if w == "class" and re.match(r"\s*(of\b|;)", t[pos:], re.I):
                        continue
                    types.append(1)
            continue
        if types and types[-1] > 0:
            if w == "end":
                types.pop()
            continue
        if w in ("begin", "case", "asm", "try"):
            if stack:
                if stack[-1][2] < 0:
                    stack[-1][2] = 0
                stack[-1][2] += 1
        elif w == "end" and stack and stack[-1][2] > 0:
            stack[-1][2] -= 1
            if stack[-1][2] == 0:
                nm, st, *_ = stack.pop()
                res.append((nm, line(st), line(m.start()), len(stack)))
    return sorted(res, key=lambda r: r[1])


types = []


def port_status(here):
    """Ausf\u00fchrungsanteil je Routine aus PORTING_MATRIX.md (tests/coverage.py); (Unitdatei, letzter Namensteil) -> Liste in Quellreihenfolge"""
    d, p = {}, os.path.join(here, "..", "documentation", "PORTING_MATRIX.md")
    for l in open(p, encoding="utf8") if os.path.exists(p) else []:
        c = [x.strip() for x in l.strip().strip("|").split("|")]
        if len(c) == 5 and ".pas:" in c[2]:
            f, n = c[2].split(":"); d[f.lower(), int(n), c[1].split(".")[-1].lower()] = c[4]
    return d


def status(cov, f, nm, line):
    b = os.path.basename(f).lower(); k = nm.split(".")[-1].lower()
    if f.startswith("vpa64/"):
        for dl in (0, 1, -1, 2, -2, 3, -3):
            if (b, line + dl, k) in cov:
                return ["ja", cov[b, line + dl, k]]
        return ["", ""]
    if f.startswith(("randmax64/", "randgen64/")):  # only in old sources
        return ["ja (\u00fcbersetzt)", "nur als Ganzes: rand_compare.sh"]
    return ["siehe SUITE_PORTING.md", ""]


def main():
    a = argparse.ArgumentParser(); here = os.path.dirname(os.path.abspath(__file__))
    a.add_argument("--src", default="/opt/godplanets/orig/src")
    a.add_argument("--out", default=os.path.join(here, "..", "documentation", "FUNCTION_MATRIX.md"))
    a = a.parse_args()
    files = []
    for d in ("vpa64/src/vpa", "vpa64/src/cc", "vpa64/src/unit", "vpa64/src/vhlp", "randmax64/src", "randgen64", "suite"):
        files += [d + "/" + f for f in sorted(os.listdir(os.path.join(a.src, d))) if f.lower().endswith(".pas")]
    cov = port_status(here); body, summ, tot, totl = [], [], 0, 0
    for f in files:
        text = open(os.path.join(a.src, f), encoding="latin1", newline="").read().replace("\r\n", "\n").replace("\r", "\n")
        types.clear(); rs, cnt = routines(text), {}
        nl = text.count("\n") + 1
        summ.append("| %s | %d | %d |" % (f, nl, len(rs))); tot += len(rs); totl += nl
        body += ["", "## " + f, "", "| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |", "|---|---:|---:|---:|---|---|"]
        for nm, s, e, depth in rs:
            k = nm.lower(); cnt[k] = cnt.get(k, 0) + 1
            st = status(cov, f, nm, s)
            body.append("| %s%s | %d | %d | %d | %s | %s |" % ("&nbsp;" * 2 * depth, nm, s, e - s + 1, depth, *st))
    with open(a.out, "w", encoding="utf8") as o:
        o.write("# Funktionsmatrix\n\nErzeugt von `tools/function_matrix.py` aus `orig/src`; nicht von Hand umsortieren. "
                "Implementiert: ja = \u00fcbersetzt; leer = nicht in der Portierung (abgeschalteter Zweig, durch Laufzeitschicht oder angepasste Unit ersetzt). Getestet: Anteil der Zeilen, die in den Vergleichsszenen ausgef\u00fchrt wurden; leer = nie ausgef\u00fchrt, also ungetestet.\n\n"
                "Ebene 0 = Routine der Unit, ab 1 = verschachtelte Routine. Zeilenzahl von der Kopfzeile bis zum letzten `end`, "
                "bei \u00e4u\u00dferen Routinen samt verschachtelten. `forward`- und Interface-Deklarationen z\u00e4hlen nicht mit; "
                "abgeschaltete `$IFDEF`-Zweige z\u00e4hlen mit.\n\n| Unit | Zeilen | Routinen |\n|---|---:|---:|\n")
        o.write("\n".join(summ) + "\n| **Summe** | **%d** | **%d** |\n" % (totl, tot) + "\n".join(body) + "\n")
    print(len(files), "Units,", tot, "Routinen")


main()
