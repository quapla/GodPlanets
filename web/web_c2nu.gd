# GodPlanet (C) 2026 by Steffen Frey.
# This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
# If a copy of the MPL was not distributed with this file, You can obtain one at
# https://mozilla.org/MPL/2.0/.
class_name GPWebC2Nu
extends GPC2Nu
## c2nu in the browser: the requests go through the browser, straight to planets.nu, and the access to the account stays in
## memory only: it is never written into a file, closing the page ends it.

static var access := {}				## user, apikey
var answer: Variant = null			## the last answer, for the list of games


func state_load() -> void:
	super()
	for k: String in access:
		state_values[k] = access[k]
		state_changed[k] = false


func state_save() -> void:
	for k: String in state_values.keys():
		if k in ["user", "apikey"] or k.begins_with("cookie_"):
			access[k] = state_values[k]
			state_values.erase(k)
			state_changed.erase(k)
	super()


func http_result(reply: Dictionary, any := false) -> Variant:
	answer = super(reply, any)
	return answer


func http_call(head: String, body: String, silent := false) -> Dictionary:
	if dead:
		return {}
	var w := head.split(" ")
	if not silent:
		out("Calling server...\n")
	var r: Variant = JSON.parse_string(str(JavaScriptBridge.get_interface("GP").http(w[0], w[1], body)))
	if not r is Dictionary or int(r.status) == 0:
		http_fail("no answer from planets.nu: " + str(r.get("error", "") if r is Dictionary else ""))
		return {}
	if int(r.status) != 200:
		err("WARNING: HTTP status is %d.\n" % int(r.status))
	return {"STATUS": str(int(r.status)), "BODY": from_bytes(Marshalls.base64_to_raw(r.body))}
