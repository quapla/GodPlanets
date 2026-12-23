# c2nu_cli.gd - command line for the ports of c2nu.pl and c2connect.pl
# (part of GodPlanet, MIT licence, see licenses/LICENSE-c2nu.txt)
#
#   godot --headless --path PROJECT -s c2nu/c2nu_cli.gd -- [--connect] [--cwd=DIR] ARGS...
#
# --connect  c2connect instead of c2nu
# --cwd=DIR  directory of the game (default: the directory Godot was started from)
# The environment variables C2NU_STDOUT/C2NU_STDERR name files that get the exact
# bytes (used by tests/c2nu); the terminal gets readable text.
extends SceneTree


func _initialize() -> void:
	var args := OS.get_cmdline_user_args()
	var dir := OS.get_environment("PWD")
	var connect_ := false
	while not args.is_empty():
		if args[0] == "--connect":
			connect_ = true
		elif args[0].begins_with("--cwd="):
			dir = args[0].substr(6)
		else:
			break
		args.remove_at(0)
	var prog: RefCounted = load("res://c2nu/c2connect.gd" if connect_ else "res://c2nu/c2nu.gd").new()
	if OS.has_environment("C2NU_STDOUT"):
		var f := [FileAccess.open(OS.get_environment("C2NU_STDOUT"), FileAccess.WRITE),
			FileAccess.open(OS.get_environment("C2NU_STDERR"), FileAccess.WRITE)]
		prog.raw_output.connect(func(data: PackedByteArray, is_err: bool) -> void:
			f[1 if is_err else 0].store_buffer(data)
			f[1 if is_err else 0].flush())
	else:
		prog.output.connect(func(line: String) -> void: print(line))
	quit(prog.run(args, dir))
