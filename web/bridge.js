// GodPlanets in the browser: between Godot (web/web_core.gd, web/web_c2nu.gd) and VPA64 (vpa64.js).
// (C) 2026 GodPlanet project. MPL 2.0.
"use strict";
window.GP = (() => {
  const API = ["https://api.planets.nu"];                       // the only server that gets a request; ?api= only on localhost, for tests
  const local = ["localhost", "127.0.0.1"].includes(location.hostname);
  const test = local && new URLSearchParams(location.search).get("api");
  if (test && /^http:\/\/(localhost|127\.0\.0\.1)(:\d+)?$/.test(test)) API[0] = test;
  const b64 = u => { let s = ""; for (let i = 0; i < u.length; i += 32768) s += String.fromCharCode.apply(null, u.subarray(i, i + 32768)); return btoa(s); };
  const un64 = t => { const s = atob(t), u = new Uint8Array(s.length); for (let i = 0; i < s.length; i++) u[i] = s.charCodeAt(i); return u; };
  const own = {};                                                 // files of vpa64/ as they came from the server
  let wasm = null, m = null, busy = false, code = 0, fail = "", put = {}, seen = {};
  const NAMES = ["DISTTABL.DAT", "FCODES.TXT", "PICTURES.GP", "VPA64.HLP", "VPA64.INI", "VPA64.MSG", "VPA64RUS.FNT", "VPA64_RUS.HLP"];
  const get = async n => { const r = await fetch(n); if (!r.ok) throw new Error(n + ": HTTP " + r.status); return new Uint8Array(await r.arrayBuffer()); };
  const load = async () => { wasm = wasm || await get("vpa64.wasm"); await Promise.all(NAMES.map(async n => { own[n] = own[n] || await get("vpa64/" + n); })); };
  const walk = (dir, pre) => { const r = {}; for (const n of m.FS.readdir(dir)) { if (n === "." || n === "..") continue; const p = dir + "/" + n, s = m.FS.stat(p);
    if (m.FS.isDir(s.mode)) { if (pre === "") Object.assign(r, walk(p, n + "/")); } else r[pre + n] = +s.mtime + ":" + s.size; } return r; };
  let picked = null;
  return {
    // a request to planets.nu, waiting for the answer (c2nu is written that way) -> JSON {status, body (base64), error}
    http(method, path, body) {
      const x = new XMLHttpRequest();
      try { x.open(method, API[0] + path, false); x.overrideMimeType("text/plain; charset=x-user-defined"); if (method === "POST") x.setRequestHeader("Content-Type", "application/x-www-form-urlencoded; charset=UTF-8");
        x.send(method === "POST" ? body : null); const t = x.responseText, u = new Uint8Array(t.length); for (let i = 0; i < t.length; i++) u[i] = t.charCodeAt(i) & 255; return JSON.stringify({status: x.status, body: b64(u)}); }
      catch (e) { return JSON.stringify({status: 0, error: String(e.message || e)}); } },
    preload() { load().catch(() => {}); },
    put(name, data) { put[name] = un64(data); },
    start(args, width, scale) { if (busy) return false; busy = true; m = null; code = 0; fail = ""; const files = put; put = {};
      (async () => { await load(); m = await VPA64({wasmBinary: wasm}); m.FS.mkdir("/vpa64");
        for (const n in own) m.FS.writeFile("/vpa64/" + n, own[n]);
        for (const n in files) { const d = n.split("/"); if (d.length > 1) try { m.FS.mkdir("/vpa64/" + d[0]); } catch (e) {} m.FS.writeFile("/vpa64/" + n, files[n]); }
        seen = walk("/vpa64", "");
        m.started = true;                                         // with /B it may end before anybody looks
        const p = m.ccall("gp_start", "number", ["string", "string", "string", "number", "number"], [args, "/vpa64", "/vpa64", width, scale], {async: true}); if (p && p.catch) p.catch(e => { if (e !== "unwind") { fail = String(e); console.error(e); } });
      })().catch(e => { if (e !== "unwind") { fail = String(e); console.error(e); } });
      return true; },
    running() { if (!busy) return false; if (fail) { busy = false; code = 255; return false; } if (m && !m._gp_running() && m.started) { busy = false; code = m._gp_code(); return false; } return true; },
    error() { return fail; }, code() { return code; },
    output() { return m && m._gp_output ? b64((p => m.HEAPU8.slice(p, p + m._gp_output_len()))(m._gp_output())) : ""; },
    graphics() { return !!(m && m._gp_graphics()); }, width() { return m._gp_w(); }, height() { return m._gp_h(); }, tone() { return m ? m._gp_tone() : 0; },
    frame() { const p = m ? m._gp_frame() : 0; return p ? m.HEAPU8.slice(p, p + m._gp_w() * m._gp_h() * 4).buffer : null; },
    key(k) { m && m._gp_key(k); }, vkey(k, d) { m && m._gp_vkey(k, d ? 1 : 0); }, mods(x) { m && m._gp_mods(x); }, mouse(x, y, b) { m && m._gp_mouse(x, y, b); }, wheel(d) { m && m._gp_wheel(d); }, warp() { return m ? m._gp_warp() : -1; }, stop() { m && m._gp_stop(); },
    // what the program has written since the last call -> JSON {name: base64, or null = deleted}
    changed() { if (!m || !m.started) return "{}"; const now = walk("/vpa64", ""), r = {}; for (const n in now) if (now[n] !== seen[n]) r[n] = b64(m.FS.readFile("/vpa64/" + n)); for (const n in seen) if (!(n in now)) r[n] = null; seen = now; return JSON.stringify(r); },
    // files of the person: pick() opens the dialog, picked() -> "" while it is open, then JSON [{name, data}] ([] = none)
    pick(accept) { picked = null; const i = document.createElement("input"); i.type = "file"; i.multiple = true; i.accept = accept;
      i.onchange = async () => { const r = []; for (const f of i.files) r.push({name: f.name, data: b64(new Uint8Array(await f.arrayBuffer()))}); picked = JSON.stringify(r); };
      i.oncancel = () => { picked = "[]"; }; i.click(); },
    picked() { return picked || ""; },
    // full screen: there the browser leaves Ctrl-N, Ctrl-T, Ctrl-W and Ctrl-Tab to VPA (Chrome, Edge); hold Esc to leave
    async full() { try { if (document.fullscreenElement) { await document.exitFullscreen(); return; } await document.documentElement.requestFullscreen(); if (navigator.keyboard && navigator.keyboard.lock) await navigator.keyboard.lock(); } catch (e) { console.warn(e); } },
    save(name, data) { const a = document.createElement("a"); a.href = URL.createObjectURL(new Blob([un64(data)])); a.download = name; a.click(); setTimeout(() => URL.revokeObjectURL(a.href), 60000); }
  };
})();
addEventListener("beforeunload", e => { if (window.GP.running()) e.preventDefault(); });
// Ctrl-N, Ctrl-T and Ctrl-W belong to the browser outside of full screen: Ctrl-Alt-N, Ctrl-Alt-T, Ctrl-Alt-W do the same
addEventListener("keydown", e => { const c = {KeyN: 14, KeyT: 20, KeyW: 23}[e.code]; if (c && e.ctrlKey && e.altKey && window.GP.running()) { e.preventDefault(); e.stopImmediatePropagation(); window.GP.key(c); } }, true);
// F1, Alt+letter, Tab ... belong to VPA while it runs
addEventListener("keydown", e => { if (window.GP.running() && (e.altKey || /^(F\d+|Tab|Backspace| |\/|')$/.test(e.key) || (e.ctrlKey && !/^[cvx]$/i.test(e.key)))) e.preventDefault(); }, true);
