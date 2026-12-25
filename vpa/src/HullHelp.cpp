// Part of GodPlanets. First version translated from vpa64/src/unit/hullhelp.pas (VPA64 4.1.85); this file is the source now.
// VPA64 - 64-bit rewrite 2026: (C) 2026 by Steffen Frey.
// This Source Code Form is subject to the terms of the Mozilla Public License, v. 2.0.
// If a copy of the MPL was not distributed with this file, You can obtain one at
// https://mozilla.org/MPL/2.0/.
#include "HullHelp.h"
#include "AuxF.h"
#include "Building.h"
#include "ccFileUtil.h"
#include "Config.h"
#include "ConfigIO.h"
#include "Details.h"
#include "Dos.h"
#include "ExtFeat.h"
#include "GPHost.h"
#include "Hullfunc.h"
#include "Ini.h"
#include "Keyboard.h"
#include "Manager.h"
#include "Messages.h"
#include "Mouse.h"
#include "MsgRead.h"
#include "MsgWin.h"
#include "NuGame.h"
#include "PcSpk.h"
#include "PHDiplo.h"
#include "PHostM.h"
#include "Plansim.h"
#include "PortWin.h"
#include "ptcgraph.h"
#include "PVCRALG.h"
#include "Report.h"
#include "RST_TRN.h"
#include "Scores.h"
#include "Screen.h"
#include "ScrSaver.h"
#include "Simul.h"
#include "StrF.h"
#include "SVGA.h"
#include "SysUtils.h"
#include "TCombat.h"
#include "TPCompat.h"
#include "UtilExt.h"
#include "UtilFmt.h"
#include "VCS.h"
#include "VHLP.h"
#include "VPA.h"
#include "VPA2.h"
#include "VPA3.h"
#include "VPA4.h"
#include "VPACC.h"
#include "VPAData.h"
#include "VPAExit.h"
#include "VPAInit.h"
namespace GodPlanet {
namespace uHullHelp {
constexpr int N = 78;
rt::PStr<255> Key(const rt::PStr<255>& s);
#pragma pack(push,1)
struct PC {
  rt::Arr<rt::Arr<rt::PStr<200>,1,2>,1,78> T = {{
        {{rt::PStr<200>(rt::lit("alchemyship")), 
        rt::PStr<200>(rt::lit("Turns cargo into other goods each turn: classic alchemy 3 supplies into 1 mineral; some planets.nu ships make fuel instead (see the text below)."))}}, 
        {{rt::PStr<200>(rt::lit("alchemy")), 
        rt::PStr<200>(rt::lit("Turns 3 supplies in the cargo hold into 1 mineral each turn (friendly codes alt, ald, alm choose the mineral; NAL stops it)."))}}, 
        {{rt::PStr<200>(rt::lit("advancedrefinery")), rt::PStr<200>(rt::lit("Turns minerals in the cargo hold into neutronium (fuel) without supplies."))}}, 
        {{rt::PStr<200>(rt::lit("refinery")), rt::PStr<200>(rt::lit("Turns minerals and supplies in the cargo hold into neutronium (fuel)."))}}, 
        {{rt::PStr<200>(rt::lit("heatsto50")), rt::PStr<200>(rt::lit("Terraforming: warms the planet it orbits by 1 degree per turn up to 50."))}}, 
        {{rt::PStr<200>(rt::lit("coolsto50")), rt::PStr<200>(rt::lit("Terraforming: cools the planet it orbits by 1 degree per turn down to 50."))}}, 
        {{rt::PStr<200>(rt::lit("heatsto100")), rt::PStr<200>(rt::lit("Terraforming: warms the planet it orbits by 1 degree per turn up to 100."))}}, 
        {{rt::PStr<200>(rt::lit("terraformship")), 
        rt::PStr<200>(rt::lit("Terraforming: changes the temperature of the planet it orbits by 1 degree per turn (see the text below for the direction)."))}}, 
        {{rt::PStr<200>(rt::lit("hyperdrive")), 
        rt::PStr<200>(rt::lit("Jumps about 350 ly through hyperspace for 50 fuel: friendly code HYP, a waypoint and warp > 0. Not out of a warp well."))}}, 
        {{rt::PStr<200>(rt::lit("hyperjump")), 
        rt::PStr<200>(rt::lit("Jumps about 350 ly through hyperspace for 50 fuel: friendly code HYP, a waypoint and warp > 0. Not out of a warp well."))}}, 
        {{rt::PStr<200>(rt::lit("gravitonic")), rt::PStr<200>(rt::lit("Gravitonic accelerator: flies twice as far as other ships at the same warp."))}}, 
        {{rt::PStr<200>(rt::lit("scansallwormholes")), rt::PStr<200>(rt::lit("Sees all wormholes of the map."))}}, 
        {{rt::PStr<200>(rt::lit("gamblingship")), rt::PStr<200>(rt::lit("Casino on board: makes 1 MC per turn for each clan of colonists it carries."))}}, 
        {{rt::PStr<200>(rt::lit("gambling")), rt::PStr<200>(rt::lit("Casino on board: makes 1 MC per turn for each clan of colonists it carries."))}}, 
        {{rt::PStr<200>(rt::lit("advancedanticloak")), rt::PStr<200>(rt::lit("Anti-cloak that also uncovers ships with an advanced cloak."))}}, 
        {{rt::PStr<200>(rt::lit("anticloakimmunity")), rt::PStr<200>(rt::lit("Anti-cloak devices do not uncover this ship."))}}, 
        {{rt::PStr<200>(rt::lit("anticloak")), rt::PStr<200>(rt::lit("Uncovers cloaked enemy ships near it; they cannot stay cloaked."))}}, 
        {{rt::PStr<200>(rt::lit("tachyondevice")), rt::PStr<200>(rt::lit("Decloaks every cloaked enemy ship within 10 ly."))}}, 
        {{rt::PStr<200>(rt::lit("imperialassault")), rt::PStr<200>(rt::lit("Imperial assault: drop 10 clans on any planet and it is yours."))}}, 
        {{rt::PStr<200>(rt::lit("chunnelinitiator")), 
        rt::PStr<200>(rt::lit("Opens a chunnel (wormhole) to another chunnel ship: friendly code = id of the target; ships with it go along."))}}, 
        {{rt::PStr<200>(rt::lit("chunnelself")), rt::PStr<200>(rt::lit("Can chunnel itself to a chunnel target (friendly code = id of the target)."))}}, 
        {{rt::PStr<200>(rt::lit("chunnelothers")), rt::PStr<200>(rt::lit("Can send other ships through a chunnel without going itself."))}}, 
        {{rt::PStr<200>(rt::lit("chunneltarget")), rt::PStr<200>(rt::lit("Ships that can chunnel may jump to this ship."))}}, 
        {{rt::PStr<200>(rt::lit("chunnelstabilizer")), rt::PStr<200>(rt::lit("Lets ships in the area start chunnels while they are moving."))}}, 
        {{rt::PStr<200>(rt::lit("chunneling")), 
        rt::PStr<200>(rt::lit("Opens a chunnel (wormhole) to another chunnel ship: friendly code = id of the target, enough fuel, minimum distance."))}}, 
        {{rt::PStr<200>(rt::lit("stargate")), rt::PStr<200>(rt::lit("Ships can chunnel from here to any other stargate or chunnel target."))}}, 
        {{rt::PStr<200>(rt::lit("ramscoop")), rt::PStr<200>(rt::lit("Collects neutronium from space while it flies."))}}, 
        {{rt::PStr<200>(rt::lit("fullbioscan")), rt::PStr<200>(rt::lit("Finds all native life of a planet when it sensor sweeps."))}}, 
        {{rt::PStr<200>(rt::lit("advancedbioscan")), rt::PStr<200>(rt::lit("Finds all native life of a planet when it sensor sweeps."))}}, 
        {{rt::PStr<200>(rt::lit("bioscan")), rt::PStr<200>(rt::lit("Finds some native life (about 20%) on planets when it sensor sweeps."))}}, 
        {{rt::PStr<200>(rt::lit("advancedcloak")), rt::PStr<200>(rt::lit("Cloaks without burning fuel (planets.nu: also in ion storms)."))}}, 
        {{rt::PStr<200>(rt::lit("hardenedcloak")), 
        rt::PStr<200>(rt::lit("PHost: a cloak that is harder to break than the normal one (see the PHost documentation)."))}}, 
        {{rt::PStr<200>(rt::lit("blinkcloak")), rt::PStr<200>(rt::lit("Can cloak for one turn, then has to stay uncloaked for one turn."))}}, 
        {{rt::PStr<200>(rt::lit("webcloak")), rt::PStr<200>(rt::lit("Is cloaked while it starts the turn in its owner's web mines."))}}, 
        {{rt::PStr<200>(rt::lit("recloakintercept")), rt::PStr<200>(rt::lit("Cloaks again right after a cloak-intercept attack (if undamaged)."))}}, 
        {{rt::PStr<200>(rt::lit("cloakedfighterbays")), rt::PStr<200>(rt::lit("While cloaked, adds its bays and fighters to own carriers in the same fight."))}}, 
        {{rt::PStr<200>(rt::lit("cloak")), 
        rt::PStr<200>(rt::lit("Can become invisible with the cloak mission. Burns fuel while cloaked; ion storms and anti-cloak uncover it."))}}, 
        {{rt::PStr<200>(rt::lit("glorydevicelowdamage")), rt::PStr<200>(rt::lit("Can blow itself up (friendly code pop) and damages the ships at its place."))}}, 
        {{rt::PStr<200>(rt::lit("glorydevicehighdamage")), 
        rt::PStr<200>(rt::lit("Can blow itself up (friendly code pop) and badly damages the ships at its place."))}}, 
        {{rt::PStr<200>(rt::lit("glorydevice")), rt::PStr<200>(rt::lit("Can blow itself up (friendly code pop) and damages the ships at its place."))}}, 
        {{rt::PStr<200>(rt::lit("unclonable")), rt::PStr<200>(rt::lit("This hull cannot be cloned."))}}, 
        {{rt::PStr<200>(rt::lit("cloneonce")), rt::PStr<200>(rt::lit("This hull can be cloned only once."))}}, 
        {{rt::PStr<200>(rt::lit("ungiveable")), rt::PStr<200>(rt::lit("This ship cannot be given to another player."))}}, 
        {{rt::PStr<200>(rt::lit("giveonce")), rt::PStr<200>(rt::lit("This ship can be given away only once."))}}, 
        {{rt::PStr<200>(rt::lit("level2tow")), rt::PStr<200>(rt::lit("PHost: a strong tractor beam that can also tow ships that try to escape."))}}, 
        {{rt::PStr<200>(rt::lit("tow")), rt::PStr<200>(rt::lit("Has a tractor beam to tow other ships (tow mission)."))}}, 
        {{rt::PStr<200>(rt::lit("planetimmunity")), rt::PStr<200>(rt::lit("Planets cannot attack this ship."))}}, 
        {{rt::PStr<200>(rt::lit("orecondenser")), rt::PStr<200>(rt::lit("Raises the mineral density of the planet it orbits by 5% per turn (up to 50%)."))}}, 
        {{rt::PStr<200>(rt::lit("boarding")), rt::PStr<200>(rt::lit("PHost: can capture enemy ships by boarding them."))}}, 
        {{rt::PStr<200>(rt::lit("academy")), rt::PStr<200>(rt::lit("PHost: trains crew - ships gain experience faster."))}}, 
        {{rt::PStr<200>(rt::lit("repairship")), rt::PStr<200>(rt::lit("Repairs other ships in space with the Repair Ship mission (no crew added)."))}}, 
        {{rt::PStr<200>(rt::lit("repairs")), rt::PStr<200>(rt::lit("Repairs other ships in space."))}}, 
        {{rt::PStr<200>(rt::lit("fullweaponry")), rt::PStr<200>(rt::lit("PHost: keeps its full weapons even when damaged."))}}, 
        {{rt::PStr<200>(rt::lit("hardenedengines")), rt::PStr<200>(rt::lit("PHost: damage does not slow the engines down."))}}, 
        {{rt::PStr<200>(rt::lit("commander")), rt::PStr<200>(rt::lit("PHost: gives experience to the other ships of its fleet."))}}, 
        {{rt::PStr<200>(rt::lit("commandship")), 
        rt::PStr<200>(rt::lit("Own ships at its place (not intercepting) move before enemy ships and before mine laying."))}}, 
        {{rt::PStr<200>(rt::lit("ionshield")), rt::PStr<200>(rt::lit("Ion storms do not harm, drag or uncover it."))}}, 
        {{rt::PStr<200>(rt::lit("webmineimmunity")), rt::PStr<200>(rt::lit("Web mines do not stop or drain it, nor the ships travelling with it."))}}, 
        {{rt::PStr<200>(rt::lit("radiationshielding")), rt::PStr<200>(rt::lit("Loses no crew or colonists in star cluster radiation."))}}, 
        {{rt::PStr<200>(rt::lit("elusive")), rt::PStr<200>(rt::lit("Torpedoes hit it only rarely (planets.nu: 10%)."))}}, 
        {{rt::PStr<200>(rt::lit("squadron")), rt::PStr<200>(rt::lit("A few long range fighters: a defeat costs only one of them, the others attack again."))}}, 
        {{rt::PStr<200>(rt::lit("pod")), rt::PStr<200>(rt::lit("Horwasp pod: hard to see and must be intercepted to be attacked."))}}, 
        {{rt::PStr<200>(rt::lit("swarm")), rt::PStr<200>(rt::lit("Can split apart and spread its clans to all planets within 100 ly."))}}, 
        {{rt::PStr<200>(rt::lit("heavyhull")), rt::PStr<200>(rt::lit("Fighters hardly get through its heavy hull."))}}, 
        {{rt::PStr<200>(rt::lit("deepscanner")), 
        rt::PStr<200>(rt::lit("Deep scan: may find moving ships within 200 ly. It must stand still, away from planets and warp wells."))}}, 
        {{rt::PStr<200>(rt::lit("nebulascanner")), rt::PStr<200>(rt::lit("Sees ships and planets inside nebulas up to 100 ly away, whatever the intensity."))}}, 
        {{rt::PStr<200>(rt::lit("chameleondevice")), rt::PStr<200>(rt::lit("Can look like any other ship type (10 fuel per turn)."))}}, 
        {{rt::PStr<200>(rt::lit("educator")), rt::PStr<200>(rt::lit("Raises the government of the natives by 5% per turn, up to Representative."))}}, 
        {{rt::PStr<200>(rt::lit("disruptionfield")), 
        rt::PStr<200>(rt::lit("Makes enemy ships start the fight with weapons uncharged and 2 fighter bays less (not the Federation)."))}}, 
        {{rt::PStr<200>(rt::lit("emorksspiritbonus")), rt::PStr<200>(rt::lit("One more fighter bay for each homeworld you hold."))}}, 
        {{rt::PStr<200>(rt::lit("tantrumdevice")), rt::PStr<200>(rt::lit("Charges up in ion storms and releases a kinetic blast."))}}, 
        {{rt::PStr<200>(rt::lit("temporallance")), 
        rt::PStr<200>(rt::lit("Throws itself and the ships with it forward in time and space; they come back elsewhere turns later."))}}, 
        {{rt::PStr<200>(rt::lit("sunburstdevice")), rt::PStr<200>(rt::lit("Heats a planet within 200 ly by up to 2 degrees."))}}, 
        {{rt::PStr<200>(rt::lit("moveminefields")), rt::PStr<200>(rt::lit("Can push and pull minefields (Push / Pull Minefield missions)."))}}, 
        {{rt::PStr<200>(rt::lit("trailer")), rt::PStr<200>(rt::lit("Has no engines: cannot move or intercept by itself, it must be towed."))}}, 
        {{rt::PStr<200>(rt::lit("interdictor")), 
        rt::PStr<200>(rt::lit("Interdict mission: lighter ships in the field cannot move away, and nobody can tow there."))}}, 
        {{rt::PStr<200>(rt::lit("shieldgenerator")), rt::PStr<200>(rt::lit("Gives your other ships at its place extra shields."))}}, 
        {{rt::PStr<200>(rt::lit("stealtharmor")), rt::PStr<200>(rt::lit("Harder to see - the slower it flies, the less visible."))}}}};
};
#pragma pack(pop)
static PC pc;

// 4.1.78
rt::PStr<255> Key(const rt::PStr<255>& s) {
  i16 i;
  rt::PStr<255> r;
  rt::PStr<255> Key_r;
  r.len = 0;
  i = 1;
  while (i <= s.len) {
    if (s[i] == '(') {
      break;
    }
    // " (L1)" experience levels
    if (rt::in(s[i], {{'a','z'}, {'0','9'}})) {
      rt::sassign(r, rt::cat(rt::sv(r), rt::chs(s[i])));
    } else if (rt::in(s[i], {{'A','Z'}})) {
      rt::sassign(r, rt::cat(rt::sv(r), rt::chs((Char)(s[i] + 32))));
    }
    ++i;
  }
  rt::sassign(Key_r, rt::sv(r));
  return Key_r;
}

rt::PStr<255> HullFnText(const rt::PStr<255>& name) {
  rt::PStr<255> k;
  i16 i;
  rt::PStr<255> HullFnText_r;
  HullFnText_r.len = 0;
  rt::sassign(k, rt::sv(uHullHelp::Key(name)));
  if (rt::empty(k)) {
    return HullFnText_r;
  }
  if (rt::cmp(rt::sv(k), rt::lit("webmineimmunity")) == 0 && uNuGame::NuSetOn(rt::AStr(rt::lit("sapphirenowebimmunity")))) {
    // 4.1.78
    rt::sassign(HullFnText_r, rt::lit("Switched off in this game: web mines stop and drain it like any other ship."));
    return HullFnText_r;
  }
  if (rt::cmp(rt::sv(k), rt::lit("stealtharmor")) == 0 && uNuGame::NuSetInt(rt::AStr(rt::lit("simplestealtharmordist"))) > 0) {
    // 4.1.78
    rt::str(rt::fi(uNuGame::NuSetInt(rt::AStr(rt::lit("simplestealtharmordist")))), k);
    rt::sassign(HullFnText_r, rt::cat(rt::lit("Enemy ships see it only within "), rt::sv(k), rt::lit(" ly. Not while it is damaged, out of fuel or irradiated.")));
    return HullFnText_r;
  }
  for (rt::Up f1(i, 1, uHullHelp::N); f1.go; f1.next()) {
    if (rt::cmp(rt::sv(k), rt::sv(uHullHelp::pc.T[i][1])) == 0) {
      rt::sassign(HullFnText_r, rt::sv(uHullHelp::pc.T[i][2]));
      return HullFnText_r;
    }
  }
  for (rt::Up f2(i, 1, uHullHelp::N); f2.go; f2.next()) {
    // "Chunnel Initiator ..." and the like
    if (rt::cmp(rt::sv(rt::copy(rt::sv(k), 1, uHullHelp::pc.T[i][1].len)), rt::sv(uHullHelp::pc.T[i][1])) == 0) {
      rt::sassign(HullFnText_r, rt::sv(uHullHelp::pc.T[i][2]));
      return HullFnText_r;
    }
  }
  if (rt::cmp(rt::sv(rt::copy(rt::sv(k), 1, 7)), rt::lit("enables")) == 0) {
    rt::sassign(HullFnText_r, rt::lit("Trade station: starbases within 100 ly can send and receive money. It must stand still, away from planets."));
  } else if (rt::cmp(rt::sv(rt::copy(rt::sv(k), 1, 9)), rt::lit("recharges")) == 0) {
    rt::sassign(HullFnText_r, rt::lit("Refuels the ships at its place every turn."));
  } else if (rt::cmp(rt::sv(rt::copy(rt::sv(k), 1, 11)), rt::lit("accelerates")) == 0) {
    rt::sassign(HullFnText_r, rt::lit("Accelerates pods sent through it and refuels the ships at its place."));
  }
  return HullFnText_r;
}

void init_() {
}

void fini_() {
}
void reset_() {
  rt::reinit(pc);
}
}}
