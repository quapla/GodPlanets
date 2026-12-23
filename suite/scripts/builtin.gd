# GodPlanet (C) 2026 by Steffen Frey.
# This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
# If a copy of the MPL was not distributed with this file, You can obtain one at
# https://mozilla.org/MPL/2.0/.
class_name GPBuiltin
extends RefCounted
## The programs GodPlanets brings along: VPA64 (native class GodPlanetCore), c2nu
## and c2connect (res://c2nu/).  The planet manager of VPA64 (Alt-R) has taken
## the place of Randgen and Randmax.
##
## They are always used; the programs named in VPA64SUITE.INI only with
## [Global] BuiltIn=0.

const SCRIPTS := {"c2nu": "res://c2nu/c2nu.gd", "c2connect": "res://c2nu/c2connect.gd"}

## for tests: something else instead of ClassDB.instantiate("GodPlanetCore")
static var core_factory: Callable = Callable()
static var script_source := {}       ## kind -> script


static func has_core() -> bool:
	return core_factory.is_valid() or ClassDB.class_exists("GodPlanetCore")


static func new_core() -> Object:
	if core_factory.is_valid():
		return core_factory.call()
	if not ClassDB.class_exists("GodPlanetCore"):
		return null
	return ClassDB.instantiate("GodPlanetCore")


## the script of c2nu / c2connect ("" = not there)
static func script_path(kind: String) -> String:
	if script_source.has(kind):
		return script_source[kind]
	var p: String = SCRIPTS.get(kind, "")
	return p if p != "" and ResourceLoader.exists(p) else ""


static func available(kind: String) -> bool:
	match kind:
		"vpa":
			return has_core()
		"c2nu", "c2connect":
			return script_path(kind) != ""
	return false
