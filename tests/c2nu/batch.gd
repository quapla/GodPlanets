# runs many c2nu/c2connect calls in one Godot process for check.py: one JSON line per call on stdin, "\nDONE code" on stdout
extends SceneTree


func _initialize() -> void:
	while true:
		var l := OS.read_string_from_stdin(1 << 20).strip_edges()
		if l.is_empty():
			break
		var q: Dictionary = JSON.parse_string(l)
		var prog: RefCounted = load("res://c2nu/c2connect.gd" if q.connect else "res://c2nu/c2nu.gd").new()
		var f := [FileAccess.open(q.o, FileAccess.WRITE), FileAccess.open(q.e, FileAccess.WRITE)]
		prog.raw_output.connect(func(data: PackedByteArray, is_err: bool) -> void: f[1 if is_err else 0].store_buffer(data))
		var code: int = prog.run(PackedStringArray(q.args), q.cwd)
		f[0].close()
		f[1].close()
		print("\nDONE %d" % code)
	quit(0)
