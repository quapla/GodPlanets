# https part of the c2nu tests (started by serve_tests.py)
extends SceneTree


func _initialize() -> void:
	var a := OS.get_cmdline_user_args()
	var cert := X509Certificate.new()
	cert.load(a[1])
	var c: RefCounted = load("res://c2nu/c2connect.gd").new()
	c.output.connect(func(l: String) -> void: print("  ", l))
	c.tls_options = TLSOptions.client(cert)
	print("RESULT ", c.run(["--api=https://localhost:" + a[0], "rst", "u/g", "3"], a[2]))
	print("WRONGNAME ", c.run(["--api=https://127.0.0.1:" + a[0], "rst", "u/g", "4"], a[2]))
	c.tls_options = null
	print("UNTRUSTED ", c.run(["--api=https://localhost:" + a[0], "rst", "u/g", "4"], a[2]))
	quit()
