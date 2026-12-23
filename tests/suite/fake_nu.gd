extends RefCounted
## c2nu that answers by game: 100 = new turn, 200 = hangs until stop(), else an error
signal output(line: String)
static var log := []
var stopped := false

func stop() -> void:
	stopped = true

func run(args: PackedStringArray, cwd: String) -> int:
	log.append([Time.get_ticks_msec(), " ".join(args)])
	if cwd.ends_with("BETA"):
		while not stopped:
			OS.delay_msec(5)
		output.emit("Cancelled.")
		return 255
	OS.delay_msec(200)
	if args[0] == "info":
		output.emit("info.turn=33")
		output.emit("info.timetohost=5 h")
	elif args[0] == "activity":
		output.emit("activity.maxid=7")
	return 0
