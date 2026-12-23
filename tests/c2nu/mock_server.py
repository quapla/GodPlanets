"""Local stand-in for planets.nu and planetscentral.com (only 127.0.0.1).

Answers come from the file <dir>/<path with / as _> (raw body), modified by
<name>.mode: words "gzip", "multi", "nolength", "status=NNN", "cookie", "broken", "plain".
Every request is appended byte for byte to <dir>/requests.log.
"""
import gzip
import os
import socket
import sys
import threading
import time


def answer(d, path):
    path = path.split("?")[0]
    f = os.path.join(d, path.strip("/").replace("/", "_"))
    n = f + ".count"
    k = int(open(n).read()) + 1 if os.path.exists(n) else 1
    open(n, "w").write(str(k))
    if os.path.exists("%s.%d" % (f, k)):
        f = "%s.%d" % (f, k)
    if not os.path.exists(f):
        return b"HTTP/1.1 404 Not Found\r\nContent-Length: 2\r\n\r\n{}"
    body = open(f, "rb").read()
    mode = open(f + ".mode").read().split() if os.path.exists(f + ".mode") else []
    status, head = "200", []
    for w in mode:
        if w == "gzip":
            body = gzip.compress(body)
            head.append("Content-Encoding: gzip")
        elif w == "multi":
            h = len(body) // 2
            body = gzip.compress(body[:h]) + gzip.compress(body[h:])
            head.append("content-encoding: GZIP")
        elif w == "plain":
            head.append("Content-Encoding: gzip")
        elif w.startswith("status="):
            status = w[7:]
        elif w == "cookie":
            head += ["Set-Cookie: sid=abc=def; path=/", "set-cookie: lang=de; expires=never", "Set-Cookie: nosemicolon=1"]
        elif w == "cut":            # fewer bytes than announced
            return b"HTTP/1.1 200 OK\r\nContent-Length: 999\r\n\r\n" + body
        elif w == "nohttp":
            return b"hello"
        elif w == "empty":
            return b""
        elif w == "hang":
            time.sleep(35)
        elif w == "broken":
            head.append("thisisnoheader")
    if "nolength" not in mode:
        head.append("Content-Length: %d" % len(body))
    return ("HTTP/1.1 %s OK\r\n" % status + "".join(h + "\r\n" for h in head) + "\r\n").encode() + body


def serve(where, port=0, ssl_ctx=None):
    """where: list with one element, the directory of the side that runs now"""
    s = socket.socket()
    s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    s.bind(("127.0.0.1", port))
    s.listen(20)

    def client(c):
        try:
            if ssl_ctx:
                c = ssl_ctx.wrap_socket(c, server_side=True)
            f = c.makefile("rb")
            raw = b""
            n = 0
            path = "/"
            while True:
                line = f.readline()
                raw += line
                if raw == line:
                    path = line.split(b" ")[1].decode("latin1")
                if line.lower().startswith(b"content-length:"):
                    n = int(line.split(b":")[1])
                if line.strip() == b"" or not line:
                    break
            raw += f.read(n)
            d = where[0]
            with open(os.path.join(d, "requests.log"), "ab") as g:
                g.write(raw + b"\n=====\n")
            c.sendall(answer(d, path))
            c.close()
        except OSError as e:
            print("mock:", e, file=sys.stderr)

    def loop():
        while True:
            try:
                c, _ = s.accept()
            except OSError:
                return
            threading.Thread(target=client, args=(c,), daemon=True).start()
    threading.Thread(target=loop, daemon=True).start()
    return s, s.getsockname()[1]
