#!/usr/bin/env python3
"""readme.py [--check]: puts the guide of the suite (suite/guide) into the start pages README.md and LIESMICH.md, between
<!-- guide --> and <!-- /guide -->.  Of the history only the last versions; the head and the end are written by hand.
1.0.50: also writes the help pages "1st start" (START_*.md, from tools/release/start_*.md) and "History" (HISTORY_*.md).
readme.py --release: prints the text for the release on GitHub, English first."""
import os, re, sys
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
LAST = 3
bad = 0
for name, first, news, authors, older in [
        ("LIESMICH.md", "## Was ist das?", "## Was neu ist", "## Autoren", "Alle früheren Versionen"),
        ("README.md", "## What is this?", "## What is new", "## Authors", "All earlier versions")]:
    g = open("suite/guide/" + name, encoding="utf-8").read()
    body = g[g.index(first):g.index(news)]
    versions = re.split(r"(?m)^(?=### )", g[g.index(news):g.index(authors)])[1:LAST + 1]
    text = body + news + "\n\n" + "".join(versions).rstrip() + "\n\n%s: [suite/guide/%s](suite/guide/%s)\n\n---\n\n" % (older, name, name) + g[g.index(authors):].rstrip() + "\n"
    s = open(name, encoding="utf-8").read()
    a, b = s.index("<!-- guide -->\n") + 15, s.index("<!-- /guide -->")
    n = s[:a] + "\n" + text + "\n" + s[b:]
    if n != s:
        if "--check" in sys.argv:
            print(name, "is older than the guide: python3 tools/readme.py"); bad = 1
        else:
            open(name, "w", encoding="utf-8").write(n); print("written:", name)


def put(name, n):
    global bad
    s = open(name, encoding="utf-8").read() if os.path.exists(name) else ""
    if n == s: return
    if "--check" in sys.argv: print(name, "is older than the guide: python3 tools/readme.py"); bad = 1
    else: open(name, "w", encoding="utf-8").write(n); print("written:", name)

RELEASED = "1.0.50"		# the last release on GitHub; its news stand by hand in start_*.md
version = re.search(r'config/version="([^"]+)"', open("project.godot", encoding="utf-8").read())[1]
starts = {}
for lang, name, news, authors, new_in, since, more in [
        ("DE", "LIESMICH.md", "## Was neu ist", "## Autoren", "Neu in %s", "Neu seit %s", "Genauer steht es in der [History](HISTORY_DE.md)."),
        ("EN", "README.md", "## What is new", "## Authors", "New in %s", "New since %s", "The details are in the [History](HISTORY_EN.md).")]:
    g = open("suite/guide/" + name, encoding="utf-8").read()
    h = g[g.index(news) + len(news):g.index(authors)].strip()
    put("suite/guide/HISTORY_%s.md" % lang, "# History\n\n" + re.sub(r"(?m)^### ", "## ", h) + "\n")
    vs = re.split(r"(?m)^(?=### )", h)[1:]
    num = lambda v: v.split("\n")[0].split("V")[-1].strip()
    if num(vs[0]) != version: print(name, "has no history of", version); bad = 1
    text = "## " + new_in % num(vs[0]) + "\n\n" + vs[0].split("\n", 1)[1].strip()
    rest = []
    for v in vs[1:]:
        if num(v) == RELEASED: break
        lead = [re.sub(r"\s+", " ", x).strip(" :.") for x in re.findall(r"(?ms)^- \*\*(.+?)\*\*", v)]
        rest.append("- **%s:** %s" % (num(v), " · ".join(x for x in lead if x not in ("Behoben", "Fixed"))))
    if rest: text += "\n\n## " + since % RELEASED + "\n\n" + "\n".join(rest) + "\n\n" + more
    starts[lang] = open("tools/release/start_%s.md" % lang.lower(), encoding="utf-8").read().replace("{VERSION}", version).replace("{NEWS}", text)
    tips = open("tools/release/beginner_%s.md" % lang.lower(), encoding="utf-8").read().strip()		# 1.0.52: only in the help, not in the text of the release
    put("suite/guide/START_%s.md" % lang, starts[lang].replace("{BEGINNER}", tips))
    starts[lang] = starts[lang].replace("{BEGINNER}\n\n", "")
if "--release" in sys.argv:
    print(re.sub(r"\]\(([A-Z_]+\.md)", r"](https://github.com/quapla/godplanets/blob/main/suite/guide/\1", re.sub(r"(?m)^[^\n]*releases/latest[^\n]*\n\n", "", starts["EN"] + "\n---\n\n" + starts["DE"]).replace("-…-", "-%s-" % version)))
sys.exit(bad)
