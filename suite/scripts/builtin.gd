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


## The library (DLL) of VPA lies next to GodPlanets.pck; config/core_version is the version of its last change.
## "" = it belongs to this version, else its
## version ("?" = before 1.0.1): an update did not replace it, VPA would be the old one.
static func old_core() -> String:
	if not has_core():
		return ""
	var core := new_core()
	var v: String = str(core.call("version")) if core != null and core.has_method("version") else "?"
	return "" if v == str(ProjectSettings.get_setting("application/config/core_version", "")) else v


static func old_core_text() -> String:
	var want := str(ProjectSettings.get_setting("application/config/core_version", ""))
	var lib := "libgodplanet.android.so" if OS.get_name() == "Android" else "libgodplanet.windows.x86_64.dll" if OS.get_name() == "Windows" else "libgodplanet.linux.x86_64.so"
	var v := old_core()
	return L.t("Der Rechenkern von VPA ist nicht aktuell: %s gehört zu %s, nötig ist %s.\n\nGodPlanets ganz schließen und die ZIP noch einmal über den Ordner entpacken (die Datei lag vermutlich noch im Zugriff), oder in einen neuen, leeren Ordner.",
		"The core of VPA is out of date: %s belongs to %s, needed is %s.\n\nClose GodPlanets completely and unpack the ZIP over the folder again (the file was probably still in use), or into a new, empty folder.") % [lib, L.t("einer älteren Fassung", "an older version") if v == "?" else v, want]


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
