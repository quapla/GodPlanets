#!/bin/sh
# GodPlanets in the browser, only on this computer: http://localhost:8070/
# The port is always the same: the browser keeps the games for this address.
cd "$(dirname "$0")" || exit 1
command -v python3 >/dev/null || { echo "Python 3 is needed (package python3). / Python 3 fehlt (Paket python3)."; exit 1; }
exec python3 - "$PWD" <<'PY'
import functools, http.server, sys, threading, webbrowser, os
URL = 'http://localhost:8070/'
class H(http.server.SimpleHTTPRequestHandler):
    extensions_map = {**http.server.SimpleHTTPRequestHandler.extensions_map, '.wasm': 'application/wasm', '.js': 'text/javascript'}
    def end_headers(self): self.send_header('Cache-Control', 'no-cache'); super().end_headers()
    def list_directory(self, path): self.send_error(404)
    def log_message(self, *a): pass
class S(http.server.ThreadingHTTPServer): allow_reuse_address = True
try: s = S(('127.0.0.1', 8070), functools.partial(H, directory=sys.argv[1]))
except OSError as e: sys.exit('Port 8070 is in use / ist belegt: %s\nIs GodPlanets running in another window? / Laeuft GodPlanets schon in einem anderen Fenster?' % e)
print('GodPlanets: ' + URL + '   (Ctrl-C = end / Strg-C = beenden)')
if not os.environ.get('GP_NOBROWSER'): threading.Timer(0.5, webbrowser.open, (URL,)).start()
try: s.serve_forever()
except KeyboardInterrupt: print()
PY
