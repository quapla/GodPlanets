extends SceneTree
## Screenshot of the GuideView (needs a display, e.g. Xvfb):
##   DISPLAY=:91 godot --path <project> --rendering-driver opengl3 --script res://tests/suite/shot_guide.gd [-- size=20 scroll=0.3 find=Steuern toc=1 out=/tmp/x.png en=1]

var PKG: String = OS.get_environment("VPA64_REF") + "/" if OS.get_environment("VPA64_REF") != "" else "/opt/godplanets/ref/VPA64/"


func _initialize() -> void:
	create_timer(140.0).timeout.connect(func() -> void: quit(2))
	RenderingServer.render_loop_enabled = false		# drawn only for the picture
	var args: Dictionary = {}
	for a: String in OS.get_cmdline_user_args():
		var kv: PackedStringArray = a.split("=", true, 1)
		args[kv[0]] = kv[1] if kv.size() > 1 else "1"
	root.size = Vector2i(1280, 800)
	DisplayServer.window_set_size(Vector2i(1280, 800))
	var g: Control = load("res://suite/scripts/guide_view.gd").new()
	root.add_child(g)
	if args.has("size"):
		g.font_size = int(args["size"])
	if args.has("page"):			# page=TIPPS.md jump=empire
		g.open(args["page"] if args["page"].begins_with("/") else "res://suite/guide/" + args["page"])
	elif args.has("en"):
		g.open(PKG + "README.md", PKG + "LIESMICH.md")
	else:
		g.open(PKG + "LIESMICH.md", PKG + "README.md")
	for _k: int in 10:
		await process_frame
	if args.has("scroll"):
		var vsb: VScrollBar = g._text.get_v_scroll_bar()
		vsb.value = float(args["scroll"]) * (vsb.max_value - vsb.page)
	if args.has("jump"):
		g._on_meta_clicked("#" + args["jump"])
	if args.has("find"):
		g._search.text = args["find"]
		g._find(args["find"], true)
	if args.has("toc"):
		g._toc_btn.show_popup()
	for _k: int in 12:
		if _k == 8:
			RenderingServer.render_loop_enabled = true
			print("drawing")
		await process_frame
	RenderingServer.force_draw()
	var out: String = args.get("out", "/tmp/guide_shot.png")
	root.get_texture().get_image().save_png(out)
	print("saved ", out)
	quit(0)
