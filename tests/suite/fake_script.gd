extends RefCounted
## Stands in for GPC2Nu / GPC2Connect (run, output, input).
signal output(line: String)
var input: Callable

func run(args: PackedStringArray, cwd: String) -> int:
	OS.delay_msec(30)
	output.emit(args[0] + " in " + cwd)
	if args[0] == "login":
		output.emit("Login succeeded")
	return 7 if args[0] == "fail" else 0
