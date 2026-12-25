#!/usr/bin/env python3
"""readme.py [--check]: puts the guide of the suite (suite/guide) into the start pages README.md and LIESMICH.md, between
<!-- guide --> and <!-- /guide -->.  Of the history only the last versions; the head and the end are written by hand."""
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
sys.exit(bad)
