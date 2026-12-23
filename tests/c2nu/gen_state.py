"""Synthetic planets.nu results (made up, no real game data) for the c2nu comparison.

gen(seed, **opts) returns a dictionary; dumps() writes it in the style of the server.
"""
import json
import random

TEXTS = [
    "Our ship has arrived at planet Zürich ( 1234, 2345 ) and unloaded 45 clans. All is well there.<br/>The natives greet us; they pay taxes again.",
    "A mine field with 120 mines was laid. ID#33 ID#34<br /> <br>Swept 12 mines at (1500, 1600).",
    "“Quoted” – it’s a long… text with “typographic” characters — and more than forty characters in every line of it, no doubt.",
    "Short.",
    "",
    "Tab\tand\nnewline & <b>bold</b> text 100% sure | pipe",
    "Ein Wort_ohne_Leerzeichen_das_viel_länger_als_vierzig_Zeichen_ist und dann noch etwas mehr Text dahinter",
    "日本語 Ñandú ça été £5 ½ ±3 µ ß ÿ × ÷ €uro ž",
    "back\\slash \"quoted\" / slash",
]
SPECIALS = ["Gravitonic Accelerators - moves twice as far", "Elusive - hard to hit; beams = weak", "Squadron of ships",
            "Planet Immunity - is not attacked by planets", "Class Interdictor - stops warp", "Cloak - invisible", "", None,
            "Terraforming - heats planets \u00fc and something quite long here that goes on and on and on for ever and ever",
            "Chunnel Initiate   -   opens a chunnel"]


def gen(seed, turn=17, players=5, planets=40, ships=40, racehulls=16, extra_hulls=25, **opt):
    r = random.Random(seed)
    ri = r.randint
    me = opt.get("me", 3)
    races = opt.get("races") or r.sample(range(1, 12), players)
    settings = dict(turn=turn, name=opt.get("name", "Test Sektor Ä%d" % seed), hoststart=opt.get("hoststart", "8/12/2026 9:00:13 PM"),
                    hostcompleted="8/12/2026 9:02:00 PM", mapwidth=2000, mapheight=opt.get("mapheight", 2000),
                    sphere=bool(seed % 2), unlimitedfuel=False, unlimitedammo=bool(ri(0, 1)), nosupplies=opt.get("nosupplies", False),
                    directtransfermc=opt.get("dtmc", True), directtransferammo=True, nuionstorms=False, buildqueueplanetid=0,
                    victorycountdown=0, fightorfail=5, fofincrement=1, fofaccelrate=0.5, fofbyteam=False, fofaccelstartturn=30,
                    fofaccelstartdate="", cloakfail=1, maxions=4, nebulas=3, stars=2, maxwormholes=2, shipscanrange=300,
                    structuredecayrate=1, maxallies=2, numplanets=planets, shiplimit=500, planetscanrange=10000,
                    campaignmode=opt.get("campaign", False), presetadvantages=False, fascistdoublebeams=True,
                    starbasefightertransfer=True, superspyadvanced=True, cloakandintercept=True, quantumtorpedos=True,
                    galacticpower=False, hardenedmines=True, cloningenabled=True, nowarpwells=False, victoryscorepointsperbonus=25,
                    gamepassword="geheim", nested={"a": 1}, decimals="1.50", d7creplacesd7a=True, birdshaveenlighten=True,
                    empirehasaggregator=True, repairshipreplacessagefrigate=True, sscarrierplusreplacessscarrier=True, id=7, isnull=None)
    pl = [dict(id=i + 1, raceid=races[i], username=["Älfred", "open", "dead one", "bob;=x", "Carol Très Long Nom de Joueur"][i % 5] + ("" if i < 5 else str(i)),
               accountid=1000 + i, isregistered=bool(i % 2), turnready=bool(ri(0, 1)), prioritypoints=ri(0, 50), activeadvantages=opt.get("advs", ""),
               score=dict(capitalships=ri(0, 30), freighters=ri(0, 30), planets=ri(0, 99), starbases=ri(0, 9), militaryscore=ri(0, 999999), prioritypoints=ri(0, 60)))
          for i in range(players)]
    hulls = []
    ids = list(range(1, 106)) if opt.get("allhulls", True) else sorted(r.sample(range(1, 106), 60))
    high = [106, 123, 1003, 1090, 3025, 1073, 1102, 1074, 2076, 2048, 2034, 1058, 2083, 2085] + [4000 + 7 * i for i in range(extra_hulls)]
    for i in ids + high:
        hulls.append(dict(id=i, name="Hull Ö%d CLASS SOMETHING LONG NAME" % i if i % 9 == 0 else "Hull %d" % i, tritanium=ri(0, 300), duranium=ri(0, 300),
                          molybdenum=ri(0, 300), fueltank=ri(1, 2000), crew=ri(1, 2000), engines=ri(1, 8), mass=ri(10, 1000), techlevel=ri(1, 10),
                          cargo=ri(0, 2600), fighterbays=r.choice([0, 0, 3, 9]), launchers=r.choice([0, 0, 4]), beams=r.choice([0, 6]), cost=ri(1, 990),
                          cancloak=(i % 11 == 0), special=r.choice(SPECIALS), parentid=(i % 1000 if 1000 < i < 4000 else (ri(1, 105) if i % 3 == 0 else 0)),
                          isbase=True))
    if opt.get("shuffle"):
        r.shuffle(hulls)
    allids = [h["id"] for h in hulls]
    if racehulls <= len(allids):
        rh = r.sample(allids, racehulls)
        if racehulls and not any(i > 105 for i in rh):
            rh[0] = 1003
    else:
        rh = allids + [9000 + i for i in range(racehulls - len(allids))]
    def cost(**k):
        d = dict(cost=ri(1, 200), tritanium=ri(0, 9), duranium=ri(0, 9), molybdenum=ri(0, 9), mass=ri(1, 9), techlevel=ri(1, 10), crewkill=ri(0, 99), damage=ri(0, 99))
        d.update(k)
        return d
    beams = [cost(id=i, name="Beam %d" % i) for i in range(1, 11)]
    torps = [cost(id=i, name="Torp %d" % i, torpedocost=ri(1, 60), launchercost=ri(1, 200), combatrange=r.choice([300, 340, None, 0])) for i in range(1, 12 if opt.get("quantum", True) else 11)]
    engines = [dict(cost(id=i, name="Engine %d" % i), **{"warp%d" % w: ri(100, 99999) for w in range(1, 10)}) for i in range(1, 10)]
    ps = []
    pos = [(ri(1000, 3000), ri(1000, 3000)) for _ in range(planets)]
    for i in range(1, planets + 1):
        o = r.choice([0, 0, me, me, ri(1, players)])
        known = o == me or ri(0, 2) > 0
        p = dict(id=i, name=r.choice(["Planet %d", "Münze %d", "A very long planet name %d"]) % i, x=pos[i - 1][0], y=pos[i - 1][1], ownerid=o,
                 friendlycode="%03d" % ri(0, 999) if known else "???", temp=ri(0, 100) if known else -1, infoturn=turn, debrisdisk=r.choice([0, 0, 0, 1, 40]),
                 buildingstarbase=(o == me and ri(0, 5) == 0), nativehappychange=ri(-5, 5), colhappychange=ri(-5, 5), colchange=ri(-5, 5), readystatus=ri(0, 2))
        for f in "mines factories defense".split():
            p[f] = ri(0, 200) if known else 0
            p["built" + f] = ri(0, min(9, p[f])) if o == me else 0
            p["target" + f] = ri(0, 100)
        for f in "neutronium tritanium duranium molybdenum supplies megacredits clans".split():
            p[f] = ri(0, 100000 if ri(0, 6) == 0 else 3000) if known else (-1 if ri(0, 1) else 0)
            p["ground" + f] = ri(0, 9000) if known else -1
            p["density" + f] = ri(0, 100) if known else -1
        p["suppliessold"] = ri(0, 50) if o == me else 0
        for f in "colonisttaxrate nativetaxrate nativegovernment nativetype".split():
            p[f] = ri(0, 9)
        p["colonisthappypoints"] = ri(-300, 100)
        p["nativehappypoints"] = ri(-300, 100)
        p["nativeclans"] = r.choice([0, -1 if not known else 5, ri(0, 90000)])
        ps.append(p)
    bases, stock = [], []
    sid = 500
    for p in ps:
        if p["ownerid"] and ri(0, 2) == 0 or (p["ownerid"] == me and len(bases) < 2):
            b = dict(id=100 + p["id"], planetid=p["id"], defense=ri(0, 200), builtdefense=ri(0, 9), damage=ri(0, 5), fighters=ri(0, 60), builtfighters=ri(0, 9),
                     targetshipid=ri(0, 20), shipmission=ri(0, 2), mission=ri(0, 6), isbuilding=ri(0, 2) == 0, starbasetype=ri(0, 3), readystatus=1,
                     buildhullid=r.choice(rh) if rh else 5, buildengineid=ri(1, 9), buildbeamid=ri(0, 10), buildbeamcount=ri(0, 8), buildtorpedoid=ri(0, 10), buildtorpcount=ri(0, 8))
            for t in "engine hull beam torp".split():
                b[t + "techlevel"] = ri(1, 10)
                b[t + "techup"] = ri(0, b[t + "techlevel"] - 1)
            if ri(0, 5) == 0:
                b["buildhullid"] = 77777
            bases.append(b)
            for ty, slots in ((1, rh), (2, range(1, 10)), (3, range(1, 11)), (4, range(1, 12)), (5, range(1, 12))):
                for s in slots:
                    if ri(0, 2) == 0:
                        sid += 1
                        am = ri(0, 30)
                        stock.append(dict(id=sid, starbaseid=b["id"], stocktype=ty, stockid=s, amount=am, builtamount=ri(0, min(am + 2, 6))))
    ss = []
    for i in range(1, ships + 1):
        o = r.choice([me, me, ri(1, players)])
        at = r.choice(pos) if ri(0, 1) else (ri(1000, 3000), ri(1000, 3000))
        bays = r.choice([0, 0, 5])
        s = dict(id=r.choice([i, i, i + 500]), ownerid=o, name=r.choice(["Ship %d", "Größe %d", "A very long ship name indeed %d", "a|b&c %d"]) % i, friendlycode=r.choice(["abc", "mkt", "???", "X"]),
                 warp=ri(0, 9), x=at[0], y=at[1], targetx=at[0] + ri(-200, 200), targety=at[1] + ri(-200, 200), heading=ri(-1, 359), engineid=ri(1, 9),
                 hullid=r.choice(allids), beamid=ri(0, 10), beams=ri(0, 10), bays=bays, torpedoid=ri(0, 10), torps=0 if bays else r.choice([0, 4]), ammo=ri(0, 90),
                 mission=r.choice([-1, 0, 3, 6, 7, 8, 9, 15, 18, 25]), mission1target=ri(0, 40), mission2target=ri(0, 40), enemy=ri(0, players), damage=ri(0, 99),
                 crew=ri(1, 999), clans=ri(0, 200), mass=ri(10, 2000), megacredits=r.choice([0, ri(0, 5000), 70000]), readystatus=ri(0, 2),
                 transfertargettype=r.choice([0, 0, 0, 1, 2, 3]), transfertargetid=ri(0, 30), transfermegacredits=r.choice([0, 0, 0, 250]), transferammo=ri(0, 5))
        for f in "neutronium tritanium duranium molybdenum supplies".split():
            s[f] = ri(0, 900)
        for f in "neutronium tritanium duranium molybdenum clans supplies".split():
            s["transfer" + f] = ri(0, 20) if s["transfertargettype"] else 0
        ss.append(s)
    raceobjs = [dict(id=0, name="Unknown", shortname="Unknown", adjective="Unknown", hulls="")]
    for i in range(1, 13):
        raceobjs.append(dict(id=i, name="The Race of Größe %d" % i, shortname=" Race%d " % i, adjective="Adj%d" % i, hulls=",".join(map(str, r.sample(allids, 12))) + ", 5,x",
                             basehulls=",".join(map(str, r.sample(range(1, 106), 14) + [90, 34, 76])) if i % 4 else "", advantages="1,2,%d" % i, baseadvantages="2,%d,57" % i,
                             taxrate=100, miningrate=ri(50, 200), groundattack=ri(1, 15), grounddefense=ri(1, 15), freefighters=ri(0, 5)))
    side = lambda pid: dict(name="Kämpfer %d" % ri(1, 99), damage=ri(0, 99), crew=ri(0, 999), objectid=ri(1, 500), raceid=ri(1, 11), hullid=r.choice(allids), beamid=ri(0, 10), beamcount=ri(0, 10),
                            baycount=r.choice([0, 6]), torpedoid=ri(0, 10), torpedos=ri(0, 90), fighters=ri(0, 90), launchercount=ri(0, 10), shield=ri(0, 100), mass=ri(10, 1000),
                            temperature=r.choice([0, 50, 100, -1, 120]), beamkillbonus=r.choice([None, 1, 3]), beamchargerate=r.choice([0, 1, 2]), torpchargerate=1, torpmisspercent=r.choice([None, "", 10, 35]), crewdefensepercent=ri(0, 50))
    txt = lambda: r.choice(TEXTS)
    msgs = [dict(id=ri(1, 60), turn=r.choice([turn, turn, turn - 1]), headline=txt(), body=txt() + " " + txt(), messagetype=ri(-1, 23), target=ri(0, 600), ownerid=me,
                 x=r.choice([0, 1500]), y=r.choice([0, 1600])) for _ in range(opt.get("messages", 30))]
    mymsgs = [dict(id=100 + i, turn=turn - i % 3, headline=txt(), body=txt(), messagetype=17, target=ri(1, players), ownerid=r.choice([me, ri(1, players)]), x=0, y=0) for i in range(6)]
    def act(i, depth=0):
        a = dict(id=i, turn=turn - ri(0, 2), sourcetype=r.choice([1, 1, 0]), sourceid=1000 + ri(0, players), scope=r.choice([3, 0]), targetname=r.choice([p["username"] for p in pl]),
                 dateadded="2026-12-%02dT10:%02d:33.123" % (ri(1, 28), ri(0, 59)), message=txt() + "<br/>" + r.choice(["", "&uuml; &#252; &amp;lt; &foo; &#300;", " ".join(txt() for _ in range(12))]), activitytype=5)
        if depth < 2 and ri(0, 2) == 0:
            a["_replies"] = [act(i * 100 + k, depth + 1) for k in range(ri(0, 3))]
        return a
    acts = [act(i) for i in range(2, 2 + opt.get("acts", 12))]
    storm = [dict(id=i, x=ri(1000, 3000), y=ri(1000, 3000), voltage=v, heading=ri(0, 359), warp=ri(1, 9), radius=ri(10, 200), isgrowing=bool(i % 2)) for i, v in enumerate([10, 51, 101, 151, 201, 50.5], 1)]
    mines = [dict(id=i, x=ri(1000, 3000), y=ri(1000, 3000), ownerid=ri(1, players), units=ri(1, 90000), isweb=bool(ri(0, 1)), infoturn=turn - ri(0, 1), friendlycode="mf%d" % (i % 10), radius=ri(1, 150)) for i in range(1, 9)]
    obj = lambda i, **k: dict(id=i, x=ri(1000, 3000), y=ri(1000, 3000), name=r.choice(["Name, A;=", "Größe und noch viel längerer Name", ""]), **k)
    rst = dict(game=dict(id=12345, name="Spiel <Ü>", turn=opt.get("gameturn", turn), status=2, statusname="Running", shortdescription="Kurz", description="Long <br/>description<sub>weg</sub> " + TEXTS[2],
                         hostdays="_M_W_F_", hosttime="20:00", nexthost=opt.get("nexthost", "12/24/2026 10:00:00 PM"), lastloadeddate="12/22/2026 12:30:01 AM", lasthostdate="12/20/2026 1:2:3 PM",
                         timetohost="Next turn\nin 2 days", timetohostshort="2d", masterplanetid=0, datecreated="1/1/2026", wincondition=8, slots=players, winners=opt.get("winners", "")),
               player=pl[me - 1], players=pl, settings=settings, beams=beams, torpedos=torps, engines=engines, hulls=hulls, racehulls=rh, races=raceobjs, planets=ps,
               ships=ss, starbases=bases, stock=stock, ionstorms=storm, minefields=mines, vcrs=[dict(id=i, seed=ri(0, 120), battletype=i % 2, turn=turn, left=side(1), right=side(2)) for i in range(opt.get("vcrs", 5))],
               messages=msgs, mymessages=mymsgs, relations=[dict(id=70 + i, playerid=me, playertoid=i, relationto=ri(-1, 4), relationfrom=ri(-1, 4), conflictlevel=ri(0, 3), color=r.choice([None, "#ff0000"])) for i in range(players, 0, -1)],
               scores=[dict(id=i, ownerid=i, turn=turn, planets=ri(0, 99), starbases=ri(0, 20), capitalships=ri(0, 99), freighters=ri(0, 99), militaryscore=ri(0, 9999999), militarychange=ri(-999, 999),
                            inventoryscore=r.choice([0, ri(0, 9999)]), inventorychange=ri(-99, 99), prioritypoints=ri(0, 60), prioritypointchange=ri(-9, 9), technologicalaccumulator=ri(0, 9), widestreach=1.5,
                            greatestwarrior=ri(0, 9), happybeings=ri(0, 999), victoryscore=ri(0, 999), victorybonuses=r.choice(["", "1,3", "9,2,x", None])) for i in range(players, 0, -1)],
               stars=[obj(i, radius=ri(1, 60), mass=ri(1, 30000), temp=ri(1000, 60000) / 2) for i in (3, 1, 2)], nebulas=[obj(i, radius=ri(1, 60), intensity=ri(1, 50), gas=1) for i in (2, 1)],
               blackholes=[obj(1, coreradius=20, bandradius=11)], wormholes=[obj(i, targetx=ri(0, 3000), targety=0, stability=ri(0, 100), turn=turn) for i in (9, 4)], artifacts=[1, 2],
               advantages=[dict(id=i, name="Adv; %d" % i, description=r.choice(["Desc <b>x</b>;\r\n|y  z ", "Größe", None]), value=r.choice([25, 12.7, -5]), isbase=bool(i % 2)) for i in (57, 36, 62, 63, 79, 77, 70, 3, 2, 1)],
               activebadges=[dict(name="Ziel; Ä", badgetype=1, completed=False, endturn=30, badgelevel=l, achievement=1, planets=20, ships=5, starbases=1, military=0, battleswon=2) for l in (3, 1, 2)] + [dict(name="old", badgetype=1, endturn=1)],
               cutscenes=[dict(title="Intro", text=txt())] if seed % 2 else [], leveltasks=[dict(tag="T1", text=txt())], leveltaskschanged=bool(seed % 2))
    d = dict(rst=rst, savekey="sk-%d+/=" % seed, success=True, activity=acts if seed % 2 else dict(activity=acts))
    if opt.get("vcrowner"):                 # 0.4.45: the players of a fight
        for i, v in enumerate(rst["vcrs"]):
            v.update(leftownerid=i % (players + 1), rightownerid=(i * 3 + 1) % (players + 2))
    for k in opt.get("drop", ()):
        rst.pop(k, None)
    return d


def dumps(d, style=0):
    s = json.dumps(d, ensure_ascii=bool(style & 1), separators=((",", ":") if style & 2 else (", ", ": ")), indent=(1 if style & 4 else None))
    return s.encode("utf-8")


if __name__ == "__main__":
    import sys
    sys.stdout.buffer.write(dumps(gen(int(sys.argv[1]))))
