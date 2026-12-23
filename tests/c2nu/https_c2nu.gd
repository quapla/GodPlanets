# https of c2nu (started by serve_tests.py)
extends SceneTree


func _initialize() -> void:
	var a := OS.get_cmdline_user_args()
	var c: RefCounted = load("res://c2nu/c2nu.gd").new()
	c.output.connect(func(l: String) -> void: print("  ", l))
	if a[1] != "":
		var cert := X509Certificate.new()
		cert.load(a[1])
		c.tls_options = TLSOptions.client(cert)
	print("RESULT ", c.run([a[0], "list"], a[2]))
	quit()
