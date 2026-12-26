# perl_compat.gd - Perl semantics needed by the ports of c2nu.pl and c2connect.pl
#
# Part of the GodPlanet port (Godot 4.5, GDScript) of
#   c2nu.pl      (c) 2011-2012,2016,2017 Stefan Reuther, 2023 with additions by Quapla for VPA,
#                changes for VPA64 (C) 2026 by Steffen Frey (MIT licence)
#   c2connect.pl (c) 2023 Stefan Reuther, changes for VPA64 (MIT licence)
# See licenses/LICENSE-c2nu.txt. The port is under the same (MIT) licence.
#
# Representation of Perl values:
#   byte string  -> String whose characters are the bytes 1..255; the byte 0 is
#                   U+0100, because a Godot String cannot hold NUL. Binary file
#                   data is PackedByteArray.
#   number       -> int or float; canonical integers of a JSON text are int,
#                   everything else stays a String until it is used as a number
#   undef        -> null;  array/hash reference -> Array/Dictionary (String keys)
#
# die/exit: GDScript has no exceptions. die_() and exit_() set `dead`; from then on
# everything with an effect outside (output, files, network, sleep) does nothing,
# and the callers return as soon as they see it.
extends RefCounted

const NUL := "\u0100"

## One complete line of STDOUT or STDERR (without line end), readable text.
signal output(line: String)
## The same bytes as the Perl script writes, unconverted.
signal raw_output(data: PackedByteArray, is_err: bool)

## Input for STDIN. Neither original script reads STDIN; kept for the interface.
var input: Callable = Callable()
## $0 in the messages
var program_name := "perl.pl"
## Text files without binmode: Perl for Windows writes CR LF and reads CR LF as LF.
var text_crlf := OS.get_name() == "Windows"
## Open existing files regardless of case (as Windows does); off = like Perl on this system.
var ignore_case := false
## TLS options for https (null = system/bundled certificates)
var tls_options: TLSOptions = null

var cwd := ""
var dead := false
var exit_code := 0
var errno := 0
var catching := false                 # inside eval { ... }: die_ keeps the message in caught
var caught := ""
var _stop := false
var _raw_wanted := false
var _line := ["", ""]
var _rx := {}
var _pk := {}


## Ends a running command as soon as possible (for "serve", or a network call that hangs).
func stop() -> void:
	_stop = true


func _begin(dir: String) -> void:
	cwd = dir
	if not cwd.is_absolute_path():
		cwd = ProjectSettings.globalize_path("res://").path_join(cwd)
	dead = false
	exit_code = 0
	errno = 0
	catching = false
	caught = ""
	_stop = false
	_line = ["", ""]
	_raw_wanted = not raw_output.get_connections().is_empty()


func _finish() -> int:
	for i in 2:
		if _line[i] != "":
			output.emit(display_text(_line[i]))
			_line[i] = ""
	return exit_code


######################################################################
#  die, exit, output
######################################################################

var quiet := false            # 1.0.28: no output (work done again in memory)


func die_(msg: String) -> void:
	if dead:
		return
	quiet = false
	if catching:               # eval { ... }: see http_try in c2nu_state.gd
		caught = msg
		dead = true
		return
	err(msg)
	exit_code = (errno & 255) if errno & 255 else 255
	dead = true


# die without "\n": Perl adds the place
func die_at(msg: String, line: int) -> void:
	die_("%s at %s line %d.\n" % [msg, program_name, line])


func exit_(code: int) -> void:
	if dead:
		return
	exit_code = code
	dead = true


func out(x: Variant) -> void:
	_emit(S(x), 0)


func err(x: Variant) -> void:
	_emit(S(x), 1)


func _emit(s: String, i: int) -> void:
	if dead or s == "" or quiet:
		return
	if _raw_wanted:
		raw_output.emit(to_bytes(s), i == 1)
	var p := s.rfind("\n")
	if p < 0:
		_line[i] += s
		return
	var full: String = _line[i] + s.substr(0, p)
	_line[i] = s.substr(p + 1)
	for l in full.split("\n"):
		output.emit(display_text(l))


# Bytes as readable text; overridden where code page 437 occurs
func display_text(s: String) -> String:
	return to_bytes(s).get_string_from_utf8()


func sleep_(sec: int) -> void:
	for i in sec * 20:
		if dead or _stop:
			return
		OS.delay_msec(50)


######################################################################
#  Values
######################################################################

# as string
func S(v: Variant) -> String:
	match typeof(v):
		TYPE_STRING:
			return v
		TYPE_INT:
			return str(v)
		TYPE_NIL:
			return ""
		TYPE_FLOAT:
			return _float_str(v)
		TYPE_BOOL:
			return "1" if v else ""
		TYPE_DICTIONARY:
			return "HASH(0x%x)" % (0x55d000000000 + (v.hash() & 0xfffffff8))
		TYPE_ARRAY:
			return "ARRAY(0x%x)" % (0x55d000000000 + (v.hash() & 0xfffffff8))
		TYPE_PACKED_BYTE_ARRAY:
			return from_bytes(v)
	return str(v)


# %.15g
func _float_str(x: float) -> String:
	if is_nan(x):
		return "NaN"
	if is_inf(x):
		return "Inf" if x > 0 else "-Inf"
	if x == 0.0:
		return "0"
	if x == floorf(x) and absf(x) < 1e15:
		return str(int(x))
	var a := absf(x)
	var e := floori(log(a) / log(10.0))
	if pow(10.0, e + 1) <= a:
		e += 1
	elif pow(10.0, e) > a:
		e -= 1
	var sg := "-" if x < 0 else ""
	if e < -4 or e >= 15:
		var m := String.num(a / pow(10.0, e), 14)
		if m.begins_with("10"):
			m = "1"
			e += 1
		return sg + _strip0(m) + "e" + ("-" if e < 0 else "+") + str(absi(e)).pad_zeros(2)
	return sg + _strip0(String.num(a, 14 - e))


func _strip0(s: String) -> String:
	if s.contains("."):
		s = s.rstrip("0")
		s = s.trim_suffix(".")
	return s


# as number (int or float)
func N(v: Variant) -> Variant:
	match typeof(v):
		TYPE_INT, TYPE_FLOAT:
			return v
		TYPE_NIL:
			return 0
		TYPE_BOOL:
			return 1 if v else 0
		TYPE_STRING:
			if v == "":
				return 0
			var r: RegExMatch = m(v, "^\\s*([-+]?(?:\\d+(\\.\\d*)?|(\\.\\d+))([eE][-+]?\\d+)?)")
			if r == null:
				return 0
			var t := r.get_string(1)
			if r.get_string(2) == "" and r.get_string(3) == "" and r.get_string(4) == "" and t.length() <= 18:
				return t.to_int()
			return t.to_float()
	return 1


# int(): truncated towards 0
func I(v: Variant) -> int:
	if typeof(v) == TYPE_INT:
		return v
	var n: Variant = N(v)
	if typeof(n) == TYPE_FLOAT:
		if n >= 9.2e18:
			return 9223372036854775807
		if n <= -9.2e18:
			return -9223372036854775807 - 1
		return int(n)
	return n


# true?
func T(v: Variant) -> bool:
	match typeof(v):
		TYPE_NIL:
			return false
		TYPE_INT:
			return v != 0
		TYPE_FLOAT:
			return v != 0.0
		TYPE_STRING:
			return v != "" and v != "0"
		TYPE_BOOL:
			return v
	return true


# a || b
func O(a: Variant, b: Variant) -> Variant:
	return a if T(a) else b


# division as in Perl (never an integer division)
func div(a: Variant, b: Variant) -> float:
	return float(N(a)) / float(N(b))


func is_hash(v: Variant) -> bool:
	return typeof(v) == TYPE_DICTIONARY


func is_array(v: Variant) -> bool:
	return typeof(v) == TYPE_ARRAY


# $x->{k}
func G(x: Variant, k: String) -> Variant:
	if typeof(x) == TYPE_DICTIONARY:
		return x.get(k)
	if x == null:
		return null
	if typeof(x) == TYPE_ARRAY:
		die_("Not a HASH reference.\n")
	else:
		die_("Can't use string (\"%s\") as a HASH ref while \"strict refs\" in use.\n" % S(x).substr(0, 32))
	return null


# $x->{a}{b}, $x->{a}{b}{c}
func G2(x: Variant, a: String, b: String) -> Variant:
	return G(G(x, a), b)


func G3(x: Variant, a: String, b: String, c: String) -> Variant:
	return G(G(G(x, a), b), c)


# exists $x->{k}
func has(x: Variant, k: String) -> bool:
	if typeof(x) == TYPE_DICTIONARY:
		return x.has(k)
	G(x, k)
	return false


# @$x where undef becomes an empty list (foreach)
func L(x: Variant) -> Array:
	if typeof(x) == TYPE_ARRAY:
		return x
	if x != null:
		die_("Not an ARRAY reference.\n")
	return []


# @$x where undef is an error (list on the right hand side)
func LR(x: Variant) -> Array:
	if x == null:
		die_("Can't use an undefined value as an ARRAY reference.\n")
	return L(x)


# $a[i], also for negative i or outside
func aget(a: Array, i: int) -> Variant:
	if i < 0:
		i += a.size()
	return a[i] if i >= 0 and i < a.size() else null


# $a[i] = v; the array grows as needed
func aset(a: Array, i: int, v: Variant) -> void:
	if i < 0:
		if i + a.size() < 0:
			die_("Modification of non-creatable array value attempted, subscript %d.\n" % i)
			return
		i += a.size()
	if i >= a.size():
		a.resize(i + 1)
	a[i] = v


# $h->{k} += v
func hadd(h: Dictionary, k: String, v: Variant) -> void:
	h[k] = N(h.get(k)) + N(v)


func sorted_keys(h: Dictionary) -> Array:
	var k := h.keys()
	k.sort()
	return k


# sort { $a <=> $b } keys
func sorted_num_keys(h: Dictionary) -> Array:
	return sort_stable(sorted_keys(h), func(a: Variant, b: Variant) -> int: return cmp_num(a, b))


# sort { $a->{key} <=> $b->{key} }
func sort_by(a: Array, key: String) -> Array:
	return sort_stable(a, func(x: Variant, y: Variant) -> int: return cmp_num(G(x, key), G(y, key)))


func cmp_num(a: Variant, b: Variant) -> int:
	var x: Variant = N(a)
	var y: Variant = N(b)
	return -1 if x < y else (1 if x > y else 0)


func cmp_str(a: String, b: String) -> int:
	return -1 if a < b else (1 if b < a else 0)


# Perl's sort is stable, Godot's is not
func sort_stable(a: Array, cmp: Callable) -> Array:
	var t := []
	for i in a.size():
		t.append([a[i], i])
	t.sort_custom(func(x: Array, y: Array) -> bool:
		var c: int = cmp.call(x[0], y[0])
		return c < 0 or (c == 0 and x[1] < y[1]))
	var r := []
	for x: Array in t:
		r.append(x[0])
	return r


######################################################################
#  Strings
######################################################################

func from_bytes(b: PackedByteArray) -> String:
	if b.is_empty():
		return ""
	if b.find(0) < 0:
		return b.get_string_from_ascii()
	var parts := PackedStringArray()
	var p := 0
	while true:
		var q := b.find(0, p) if p < b.size() else -1
		if q < 0:
			parts.append(b.slice(p).get_string_from_ascii() if p < b.size() else "")
			break
		parts.append(b.slice(p, q).get_string_from_ascii() if q > p else "")
		p = q + 1
	return NUL.join(parts)


func to_bytes(v: Variant) -> PackedByteArray:
	if typeof(v) == TYPE_PACKED_BYTE_ARRAY:
		return v
	var s := S(v)
	var b := s.to_utf8_buffer()
	if b.size() == s.length():
		return b
	var n := s.length()
	b.resize(n)
	for i in n:
		b[i] = s.unicode_at(i) & 255
	return b


func chr_(c: int) -> String:
	c &= 255
	return char(c) if c else NUL


func ord_(s: String) -> int:
	return s.unicode_at(0) & 255 if s != "" else 0


# substr($bytes, ofs, len); null when outside
func substr_b(b: PackedByteArray, ofs: int, n: int) -> Variant:
	if ofs < 0:
		ofs += b.size()
	if ofs < 0 or ofs > b.size():
		return null
	return b.slice(ofs, mini(ofs + n, b.size()))


func rx(pat: String) -> RegEx:
	var r: RegEx = _rx.get(pat)
	if r == null:
		r = RegEx.create_from_string(pat)
		_rx[pat] = r
	return r


# $s =~ /pat/
func m(s: String, pat: String) -> RegExMatch:
	return rx(pat).search(s)


# s/pat/rep/ (all: /g); rep may use $1
func rs(s: String, pat: String, rep: String, all := true) -> String:
	return rx(pat).sub(s, rep, all)


# s/pat/f($&...)/eg
func rf(s: String, pat: String, f: Callable) -> String:
	var ms := rx(pat).search_all(s)
	if ms.is_empty():
		return s
	var parts := PackedStringArray()
	var p := 0
	for r in ms:
		parts.append(s.substr(p, r.get_start() - p))
		parts.append(f.call(r))
		p = r.get_end()
	parts.append(s.substr(p))
	return "".join(parts)


# split /pat/, $s, limit
func split_(pat: String, s: String, limit := 0) -> Array:
	var r := []
	if s == "":
		return r
	var p := 0
	for x in rx(pat).search_all(s):
		if limit > 0 and r.size() >= limit - 1:
			break
		if x.get_end() == 0:
			continue
		r.append(s.substr(p, x.get_start() - p))
		p = x.get_end()
	r.append(s.substr(p))
	if limit == 0:
		while not r.is_empty() and r[-1] == "":
			r.pop_back()
	return r


func join_(sep: String, a: Array) -> String:
	var p := PackedStringArray()
	for x: Variant in a:
		p.append(S(x))
	return sep.join(p)


func sprintf(fmt: String, args: Array) -> String:
	var i := [0]
	return rf(fmt, "%([-0 +]*)(\\d*)(?:\\.(\\d+))?([sdXx%])", func(r: RegExMatch) -> String:
		var c := r.get_string(4)
		if c == "%":
			return "%"
		var a: Variant = args[i[0]] if i[0] < args.size() else null
		i[0] += 1
		var fl := r.get_string(1)
		var w := r.get_string(2).to_int()
		var t := ""
		var sg := ""
		if c == "s":
			t = S(a)
			if r.get_string(3) != "":
				t = t.left(r.get_string(3).to_int())
		else:
			var n := I(a)
			if c == "d":
				if n < 0:
					sg = "-"
				elif fl.contains("+"):
					sg = "+"
				t = str(n).trim_prefix("-")
			else:
				t = String.num_uint64(n, 16, c == "X")
		var pad := w - t.length() - sg.length()
		if pad <= 0:
			return sg + t
		if fl.contains("-"):
			return sg + t + " ".repeat(pad)
		if fl.contains("0"):
			return sg + "0".repeat(pad) + t
		return " ".repeat(pad) + sg + t)


######################################################################
#  pack, unpack
######################################################################

func _pack_ops(tpl: String) -> Array:
	var ops: Variant = _pk.get(tpl)
	if ops == null:
		ops = []
		for r in rx("([AvVCL])(\\d+|\\*)?").search_all(tpl):
			var n := r.get_string(2)
			ops.append([r.get_string(1), -1 if n == "*" else (1 if n == "" else n.to_int())])
		_pk[tpl] = ops
	return ops


func pack(tpl: String, args: Array) -> PackedByteArray:
	var b := PackedByteArray()
	var ai := 0
	var na := args.size()
	for op: Array in _pack_ops(tpl):
		var c: String = op[0]
		var cnt: int = op[1]
		if c == "A":
			var s := to_bytes(args[ai] if ai < na else "")
			ai += 1
			if cnt < 0:
				cnt = s.size()
			var had := s.size()
			s = s.slice(0, cnt)
			if had < cnt:
				s.resize(cnt)
				for i in range(had, cnt):
					s[i] = 32
			b.append_array(s)
			continue
		if cnt < 0:
			cnt = maxi(na - ai, 0)
		var w := 2 if c == "v" else (1 if c == "C" else 4)
		var p := b.size()
		b.resize(p + cnt * w)
		for i in cnt:
			var v := I(args[ai]) if ai < na else 0
			ai += 1
			if w == 2:
				b.encode_u16(p, v & 0xFFFF)
			elif w == 4:
				b.encode_u32(p, v & 0xFFFFFFFF)
			else:
				b[p] = v & 255
			p += w
	return b


func pv(v: Variant) -> PackedByteArray:
	return pack("v", [v])


func unpack(tpl: String, data: Variant) -> Array:
	var r := []
	if data == null:
		return r
	var b: PackedByteArray = data
	var p := 0
	var n := b.size()
	for op: Array in _pack_ops(tpl):
		var c: String = op[0]
		var cnt: int = op[1]
		if c == "A":
			var e := n if cnt < 0 else mini(p + cnt, n)
			var q := e
			while q > p and (b[q - 1] == 0 or b[q - 1] == 32 or (b[q - 1] >= 9 and b[q - 1] <= 13)):
				q -= 1
			r.append(from_bytes(b.slice(p, q)))
			p = e
			continue
		var w := 2 if c == "v" else (1 if c == "C" else 4)
		while cnt != 0 and p + w <= n:
			r.append(b.decode_u16(p) if w == 2 else (b.decode_u32(p) if w == 4 else int(b[p])))
			p += w
			cnt -= 1
	return r


func zeros(n: int) -> PackedByteArray:
	var b := PackedByteArray()
	b.resize(n)
	return b


func cat(parts: Array) -> PackedByteArray:
	var b := PackedByteArray()
	for x: Variant in parts:
		b.append_array(to_bytes(x))
	return b


######################################################################
#  Files
######################################################################

class PerlFile:
	var c: Object   # the script object (weak use: only during a run)
	var f: FileAccess
	var data := PackedByteArray()
	var pos := 0
	var text := false

	# print $fh ...
	func p(x: Variant) -> void:
		if c.dead or f == null:
			return
		var b: PackedByteArray = c.to_bytes(x)
		if text:
			b = c.crlf(b)
		if not b.is_empty():
			f.store_buffer(b)

	func tell() -> int:
		return f.get_position() if f else pos

	func seek(n: int) -> void:
		if f:
			f.seek(n)
		else:
			pos = n

	func read(n: int) -> PackedByteArray:
		var b := data.slice(pos, pos + n) if pos < data.size() else PackedByteArray()
		pos += b.size()
		return b

	# <$fh>: one line with its "\n", null at the end
	func line() -> Variant:
		if pos >= data.size():
			return null
		var q := data.find(10, pos)
		var e := data.size() if q < 0 else q + 1
		var b := data.slice(pos, e)
		pos = e
		return c.from_bytes(b)

	func close() -> void:
		if f:
			f.close()
			f = null


func crlf(b: PackedByteArray) -> PackedByteArray:
	if b.find(10) < 0:
		return b
	var r := PackedByteArray()
	var p := 0
	while true:
		var q := b.find(10, p) if p < b.size() else -1
		if q < 0:
			r.append_array(b.slice(p))
			return r
		r.append_array(b.slice(p, q))
		r.append(13)
		r.append(10)
		p = q + 1
	return r


func path_of(f: String) -> String:
	if f.contains(NUL):
		return ""
	f = to_bytes(f).get_string_from_utf8()
	var p := f if f.is_absolute_path() else cwd.path_join(f)
	if ignore_case and not FileAccess.file_exists(p):
		var want := p.get_file().to_lower()
		for x in DirAccess.get_files_at(p.get_base_dir()):
			if x.to_lower() == want:
				return p.get_base_dir().path_join(x)
	return p


func strerror() -> String:
	match errno:
		0: return ""
		2: return "No such file or directory"
		13: return "Permission denied"
		21: return "Is a directory"
		25: return "Inappropriate ioctl for device"
		111: return "Connection refused"
	return "Error %d" % errno


# open(F, "< name"); null when it fails. text: no binmode follows
func open_read(name: String, text := false) -> PerlFile:
	if dead:
		return null
	var p := path_of(name)
	if not FileAccess.file_exists(p):
		errno = 2
		return null
	var fa := FileAccess.open(p, FileAccess.READ)
	if fa == null:
		errno = 13
		return null
	var h := PerlFile.new()
	h.c = self
	h.data = fa.get_buffer(fa.get_length())
	fa.close()
	if text and text_crlf:
		h.data = _uncrlf(h.data)
	errno = 0      # Perl: 25 by open, 0 again as soon as the end of the file is read
	return h


func _uncrlf(b: PackedByteArray) -> PackedByteArray:
	var r := PackedByteArray()
	var p := 0
	while p < b.size():
		var q := b.find(13, p)
		if q < 0:
			break
		r.append_array(b.slice(p, q))
		if q + 1 >= b.size() or b[q + 1] != 10:
			r.append(13)
		p = q + 1
	if p < b.size():
		r.append_array(b.slice(p))
	return r


# open(F, "> name") / ">> name"
func open_write(name: String, text := false, append := false) -> PerlFile:
	if dead:
		return null
	var p := path_of(name)
	var fa: FileAccess = null
	if DirAccess.dir_exists_absolute(p):
		errno = 21
		return null
	if not DirAccess.dir_exists_absolute(p.get_base_dir()):
		errno = 2
		return null
	if append and FileAccess.file_exists(p):
		fa = FileAccess.open(p, FileAccess.READ_WRITE)
		if fa:
			fa.seek_end()
	else:
		fa = FileAccess.open(p, FileAccess.WRITE)
	if fa == null:
		errno = 13
		return null
	var h := PerlFile.new()
	h.c = self
	h.f = fa
	h.text = text and text_crlf
	errno = 25
	return h


# -e
func file_exists(name: String) -> bool:
	var p := path_of(name)
	if FileAccess.file_exists(p) or DirAccess.dir_exists_absolute(p):
		return true
	errno = 2
	return false


# -s
func file_size(name: String) -> int:
	if not FileAccess.file_exists(path_of(name)):
		errno = 2
		return 0
	var f := FileAccess.open(path_of(name), FileAccess.READ)
	return f.get_length() if f else 0


func unlink(name: String) -> bool:
	if dead:
		return false
	var p := path_of(name)
	if not FileAccess.file_exists(p):
		errno = 2
		return false
	if DirAccess.remove_absolute(p) != OK:
		errno = 13
		return false
	return true


func rename_(a: String, b: String) -> bool:
	if dead:
		return false
	var p := path_of(a)
	if not FileAccess.file_exists(p):
		errno = 2
		return false
	var q := b if b.is_absolute_path() else cwd.path_join(b)
	if DirAccess.rename_absolute(p, q) != OK:
		errno = 13
		return false
	return true


func read_file(name: String) -> String:
	var h := open_read(name, true)
	if h == null:
		die_("%s: %s\n" % [name, strerror()])
		return ""
	return from_bytes(h.data)


######################################################################
#  Network: raw socket like the originals (the request is sent byte for byte)
######################################################################

class Sock:
	var tcp := StreamPeerTCP.new()
	var peer: StreamPeer
	var tls: StreamPeerTLS
	var buf := PackedByteArray()
	var c: Object
	var limit := 0                 # seconds without data, 0 = no limit
	var timed_out := false

	func _alive() -> bool:
		if tls:
			tls.poll()
			return tls.get_status() == StreamPeerTLS.STATUS_CONNECTED
		tcp.poll()
		return tcp.get_status() == StreamPeerTCP.STATUS_CONNECTED

	# waits for more data; false at the end of the connection
	func fill() -> bool:
		var end := Time.get_ticks_msec() + limit * 1000
		while not c._stop:
			if limit > 0 and Time.get_ticks_msec() > end:
				timed_out = true
				return false
			var ok := _alive()
			var n := peer.get_available_bytes() if ok else 0
			if n > 0:
				var r: Array = peer.get_partial_data(n)
				if r[0] != OK:
					return false
				buf.append_array(r[1])
				return true
			if not ok:
				return false
			OS.delay_msec(2)
		return false

	func line() -> Variant:
		var q := buf.find(10)
		while q < 0:
			if not fill():
				break
			q = buf.find(10)
		if buf.is_empty():
			return null
		var e := buf.size() if q < 0 else q + 1
		var l := buf.slice(0, e)
		buf = buf.slice(e)
		return c.from_bytes(l)

	func read(n: int) -> PackedByteArray:
		while buf.size() < n and fill():
			pass
		var b := buf.slice(0, n)
		buf = buf.slice(b.size())
		return b

	func read_all() -> PackedByteArray:
		while fill():
			pass
		var b := buf
		buf = PackedByteArray()
		return b

	func close() -> void:
		if tls:
			tls.disconnect_from_stream()
		tcp.disconnect_from_host()


# IPv4 address or ""
func inet_aton(host: String) -> String:
	if m(host, "^\\d+\\.\\d+\\.\\d+\\.\\d+$"):
		return host if host.is_valid_ip_address() else ""
	if host == "":
		return ""
	return IP.resolve_hostname(host, IP.TYPE_IPV4)


# limit_s: seconds for the connection, 0 = no limit
func connect_(ip: String, port: int, limit_s := 0) -> Sock:
	var end := Time.get_ticks_msec() + limit_s * 1000
	var s := Sock.new()
	s.c = self
	s.peer = s.tcp
	if s.tcp.connect_to_host(ip, port) == OK:
		while not _stop:
			s.tcp.poll()
			var st := s.tcp.get_status()
			if st == StreamPeerTCP.STATUS_CONNECTED:
				s.tcp.set_no_delay(true)
				return s
			if st != StreamPeerTCP.STATUS_CONNECTING:
				break
			if limit_s > 0 and Time.get_ticks_msec() > end:
				s.tcp.disconnect_from_host()
				errno = 110
				return null
			OS.delay_msec(2)
	errno = 111
	return null


# TLS on an open connection; the certificate must match `host`. "" or an error text
func start_tls(s: Sock, host: String, limit_s := 0) -> String:
	var end := Time.get_ticks_msec() + limit_s * 1000
	var t := StreamPeerTLS.new()
	if t.connect_to_stream(s.tcp, host, tls_options) != OK:
		return "SSL connect attempt failed (certificate not trusted, or protocol error)"
	while not _stop:
		t.poll()
		var st := t.get_status()
		if st == StreamPeerTLS.STATUS_CONNECTED:
			s.tls = t
			s.peer = t
			return ""
		if st == StreamPeerTLS.STATUS_ERROR_HOSTNAME_MISMATCH:
			return "hostname verification failed"
		if st != StreamPeerTLS.STATUS_HANDSHAKING:
			return "SSL connect attempt failed (certificate not trusted, or protocol error)"
		if limit_s > 0 and Time.get_ticks_msec() > end:
			return "no answer in time"
		OS.delay_msec(2)
	return "cancelled"


# IO::Uncompress::Gunzip with MultiStream; data that is not gzip passes unchanged.
# null: damaged.
# PackedByteArray.decompress_dynamic() of Godot 4.5.1 never returns when the data is
# cut off or followed by anything, so it is not used: the normal case goes through
# decompress() with the length from the trailer, everything else through _inflate().
func gunzip(b: PackedByteArray) -> Variant:
	if b.size() < 2 or b[0] != 0x1f or b[1] != 0x8b:
		return b
	if b.size() < 18:
		return null
	var n := b.decode_u32(b.size() - 4)
	var again := b.find(0x1f, 18)          # start of a further member?
	while again > 0 and not (b.slice(again + 1, again + 3) == PackedByteArray([0x8b, 8]) and b.decode_u32(again - 4) == n):
		again = b.find(0x1f, again + 1) if again + 1 < b.size() else -1
	if again < 0 and n > 0 and n <= b.size() * 1040:
		var d := b.decompress(n, FileAccess.COMPRESSION_GZIP)
		if d.size() == n and _crc32(d) == b.decode_u32(b.size() - 8):
			return d
	var res := PackedByteArray()
	var p := 0
	while p + 18 <= b.size() and b[p] == 0x1f and b[p + 1] == 0x8b and b[p + 2] == 8:
		# member header
		var fl := b[p + 3]
		p += 10
		if fl & 4:
			p += 2 + b.decode_u16(p)
		for bit: int in [8, 16]:         # file name, comment
			if fl & bit:
				p = b.find(0, p) + 1
				if p == 0:
					return null
		if fl & 2:
			p += 2
		var part := PackedByteArray()
		p = _inflate(b, p, part)
		if p < 0 or p + 8 > b.size() or b.decode_u32(p) != _crc32(part) or b.decode_u32(p + 4) != part.size():
			return null
		p += 8
		res.append_array(part)
	return res if p > 0 else null


var _crc_table := PackedInt64Array()


func _crc32(b: PackedByteArray) -> int:
	if _crc_table.is_empty():
		for i in 256:
			var c := i
			for k in 8:
				c = 0xEDB88320 ^ (c >> 1) if c & 1 else c >> 1
			_crc_table.append(c)
	var r := 0xFFFFFFFF
	for x in b:
		r = _crc_table[(r ^ x) & 255] ^ (r >> 8)
	return r ^ 0xFFFFFFFF


class Huff:
	var count := PackedInt32Array()
	var symbol := PackedInt32Array()

	func _init(lens: Array) -> void:
		count.resize(16)
		for l: int in lens:
			count[l] += 1
		var offs := [0, 0]
		for i in range(1, 15):
			offs.append(offs[i] + count[i])
		symbol.resize(lens.size())
		for s in lens.size():
			if lens[s]:
				symbol[offs[lens[s]]] = s
				offs[lens[s]] += 1


class BitReader:
	var b: PackedByteArray
	var p := 0
	var hold := 0
	var n := 0
	var bad := false

	func bits(need: int) -> int:
		while n < need:
			if p >= b.size():
				bad = true
				return 0
			hold |= b[p] << n
			p += 1
			n += 8
		var v := hold & ((1 << need) - 1)
		hold >>= need
		n -= need
		return v

	func decode(h: Huff) -> int:
		var code := 0
		var first := 0
		var index := 0
		for l in range(1, 16):
			code |= bits(1)
			if bad:
				return -1
			var c := h.count[l]
			if code - c < first:
				return h.symbol[index + code - first]
			index += c
			first = (first + c) << 1
			code <<= 1
		bad = true
		return -1


const _LBASE := [3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258]
const _LEXT := [0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0]
const _DBASE := [1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577]
const _DEXT := [0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13]


# RFC 1951: appends to `o`, returns the position after the data or -1
func _inflate(b: PackedByteArray, p: int, o: PackedByteArray) -> int:
	var r := BitReader.new()
	r.b = b
	r.p = p
	while true:
		var last := r.bits(1)
		var type := r.bits(2)
		if r.bad or type == 3:
			return -1
		if type == 0:
			r.hold = 0
			r.n = 0
			if r.p + 4 > b.size():
				return -1
			var l := b.decode_u16(r.p)
			if l != (b.decode_u16(r.p + 2) ^ 0xFFFF) or r.p + 4 + l > b.size():
				return -1
			o.append_array(b.slice(r.p + 4, r.p + 4 + l))
			r.p += 4 + l
		else:
			var lens := []
			var nlen := 288
			if type == 1:
				for i in 288:
					lens.append(8 if i < 144 or i >= 280 else (9 if i < 256 else 7))
				for i in 30:
					lens.append(5)
			else:
				nlen = r.bits(5) + 257
				var total := nlen + r.bits(5) + 1
				var ncode := r.bits(4) + 4
				var cl := []
				cl.resize(19)
				cl.fill(0)
				for i in ncode:
					cl[[16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15][i]] = r.bits(3)
				var ch := Huff.new(cl)
				while lens.size() < total:
					var s := r.decode(ch)
					if r.bad:
						return -1
					if s < 16:
						lens.append(s)
						continue
					var v := 0
					if s == 16:
						if lens.is_empty():
							return -1
						v = lens[-1]
					for i in ([3, 3, 11][s - 16] + r.bits([2, 3, 7][s - 16])):
						lens.append(v)
				if lens.size() > total:
					return -1
			var hl := Huff.new(lens.slice(0, nlen))
			var hd := Huff.new(lens.slice(nlen))
			while true:
				var s := r.decode(hl)
				if r.bad:
					return -1
				if s < 256:
					o.append(s)
				elif s == 256:
					break
				else:
					if s > 285:
						return -1
					var l: int = _LBASE[s - 257] + r.bits(_LEXT[s - 257])
					var ds := r.decode(hd)
					if r.bad or ds > 29:
						return -1
					var from: int = o.size() - _DBASE[ds] - r.bits(_DEXT[ds])
					if r.bad or from < 0:
						return -1
					for i in l:
						o.append(o[from + i])
		if last:
			return r.p
	return -1


func _gunzip_reply(body: PackedByteArray) -> PackedByteArray:
	var u: Variant = gunzip(body)
	if u != null:
		return u
	# as the original: file c2nu.gz and the external program gzip
	var t := open_write("c2nu.gz")
	if t == null:
		die_("Cannot open temporary file: %s\n" % strerror())
		return PackedByteArray()
	t.p(body)
	t.close()
	var o := []
	var code := OS.execute("gzip", ["-dc", path_of("c2nu.gz")], o)
	if code < 0:
		die_("Cannot open gzip: No such file or directory\n")
		return PackedByteArray()
	if code > 0:       # the message of gzip
		var msg := []
		OS.execute("gzip", ["-t", path_of("c2nu.gz")], msg, true)
		for x: String in msg:
			err(from_bytes(x.replace(path_of("c2nu.gz"), "c2nu.gz").to_utf8_buffer()))
	return "".join(PackedStringArray(o)).to_utf8_buffer()


# Reads status, header and body of a reply (the same in both scripts except cookies)
func _http_read_reply(s: Sock, cookies: bool) -> Dictionary:
	var reply := {}
	while true:
		var l: Variant = s.line()
		if l == null:
			break
		var t := rs(l, "[\\r\\n]*$", "", false)
		if t == "":
			break
		var r := m(t, "^HTTP/\\d+\\.\\d+ (\\d+)")
		if r:
			reply["STATUS"] = r.get_string(1)
			continue
		if cookies:
			r = m(t, "(?i)^set-cookie:\\s*(.*?)=(.*?);")
			if r:
				reply["COOKIE-" + r.get_string(1)] = r.get_string(2)
				continue
		r = m(t, "^(.*?):\\s+(.*)")
		if r:
			reply[r.get_string(1).to_lower()] = r.get_string(2)
		else:
			err("Unable to parse reply line '%s'\n" % t)
	var body: PackedByteArray
	if reply.has("content-length"):
		body = s.read(I(reply["content-length"]))
	else:
		body = s.read_all()
	s.close()
	reply["BODY"] = body
	if N(reply.get("STATUS")) != 200:
		err("WARNING: HTTP status is %s.\n" % S(reply.get("STATUS")))
	return reply


func http_escape(v: Variant) -> String:
	var x := S(v)
	x = rf(x, "[&+%\\r\\n]", func(r: RegExMatch) -> String: return "%%%02X" % ord_(r.get_string()))
	return x.replace(" ", "+")


# alternating keys and values
func http_build_query(a: Array) -> String:
	var l := PackedStringArray()
	for i in range(0, a.size(), 2):
		l.append(S(a[i]) + "=" + http_escape(a[i + 1] if i + 1 < a.size() else null))
	return "&".join(l)


######################################################################
#  JSON (the tolerant parser of the scripts)
######################################################################

var _js := ""
var _jp := 0
var _jbs := -2
var _jerr := ""


func json_parse(v: Variant) -> Variant:
	var r: Variant = json_try(v)
	if _jerr != "":
		die_(_jerr)
		return null
	return r


# as eval { jsonParse(...) }: null on an error
func json_try(v: Variant) -> Variant:
	_js = S(v)
	_jp = 0
	_jbs = -2
	_jerr = ""
	var r: Variant = json_parse1()
	_js = ""
	return r if _jerr == "" else null


func _json_fail(what: String) -> void:
	_jerr = "JSON syntax error: expecting %s, got '%s'.\n" % [what, _js.substr(_jp, 20)]


func _json_ws() -> void:
	while _jp < _js.length():
		var c := _js.unicode_at(_jp)
		if c != 32 and (c < 9 or c > 13):
			return
		_jp += 1


# contents of a JSON string -> value; overridden in c2nu
func _json_string(s: String, esc: bool) -> String:
	if esc:
		s = rf(s, "\\\\(.)", func(r: RegExMatch) -> String: return state_unquote(r.get_string(1)))
	return s


func json_parse1() -> Variant:
	_json_ws()
	var n := _js.length()
	if _jp >= n:
		_json_fail("element")
		return null
	var c := _js.unicode_at(_jp)
	if c == 34:
		var i := _jp + 1
		var esc := false
		while true:
			var q := _js.find("\"", i)
			if q < 0:
				_json_fail("element")
				return null
			if _jbs != -1 and _jbs < i:
				_jbs = _js.find("\\", i)
			if _jbs == -1 or _jbs > q:
				var s := _js.substr(_jp + 1, q - _jp - 1)
				_jp = q + 1
				return _json_string(s, esc)
			if _js.unicode_at(_jbs + 1) == 10:
				_json_fail("element")
				return null
			esc = true
			i = _jbs + 2
	if c == 123:
		_jp += 1
		var h := {}
		while true:
			_json_ws()
			c = _js.unicode_at(_jp) if _jp < n else 0
			if c == 125:
				_jp += 1
				return h
			if c == 44:
				_jp += 1
				continue
			var k: Variant = json_parse1()
			if _jerr != "":
				return null
			_json_ws()
			if _jp >= n or _js.unicode_at(_jp) != 58:
				_json_fail("':'")
				return null
			_jp += 1
			var v: Variant = json_parse1()
			if _jerr != "":
				return null
			h[S(k)] = v
	if c == 91:
		_jp += 1
		var a := []
		while true:
			_json_ws()
			c = _js.unicode_at(_jp) if _jp < n else 0
			if c == 93:
				_jp += 1
				return a
			if c == 44:
				_jp += 1
				continue
			a.append(json_parse1())
			if _jerr != "":
				return null
	# numbers
	var p := _jp
	if c == 45 or c == 43:
		p += 1
	var d := p
	while p < n and _js.unicode_at(p) >= 48 and _js.unicode_at(p) <= 57:
		p += 1
	var nd := p - d
	if p < n and _js.unicode_at(p) == 46:
		var e := p + 1
		while e < n and _js.unicode_at(e) >= 48 and _js.unicode_at(e) <= 57:
			e += 1
		if nd > 0 or e > p + 1:
			var f := _js.substr(_jp, e - _jp)
			_jp = e
			return f
	elif nd > 0:
		var t := _js.substr(_jp, p - _jp)
		_jp = p
		if nd <= 18 and c != 43 and (nd == 1 or _js.unicode_at(d) != 48) and t != "-0":
			return t.to_int()
		return t
	for w: Array in [["true", 1], ["false", 0], ["null", null]]:
		var k: String = w[0]
		if _js.substr(_jp, k.length()) == k and not m(_js.substr(_jp + k.length(), 1), "\\w"):
			_jp += k.length()
			return w[1]
	_json_fail("element")
	return null


######################################################################
#  State file helpers used by the JSON parser
######################################################################

func state_unquote(x: String) -> String:
	if x == "n":
		return "\n"
	if x == "t":
		return "\t"
	if x == "r":
		return "\r"
	return x
