# Portierungsmatrix VPA

Erzeugt von `tests/coverage.py`. Jede Routine wurde Anweisung für Anweisung übersetzt. „Ausgeführt“ = Anteil der Zeilen, die in den Vergleichsszenen
durchlaufen wurden (Bilder und Dateien der Szenen sind mit dem Original verglichen). **Leer = übersetzt, aber noch nie ausgeführt, also ungetestet.**

| Unit | Routinen | davon ausgeführt |
|---|---:|---:|
| TPCompat | 27 | 20 |
| PcSpk | 2 | 0 |
| AuxF | 13 | 8 |
| StrF | 27 | 24 |
| Keyboard | 7 | 6 |
| Mouse | 24 | 20 |
| UtilExt | 28 | 16 |
| PVCRALG | 76 | 59 |
| TCombat | 56 | 55 |
| ConfigIO | 6 | 2 |
| NuGame | 35 | 31 |
| PortWin | 4 | 3 |
| ccFileUtil | 10 | 4 |
| Hullfunc | 40 | 25 |
| MsgRead | 53 | 28 |
| MsgWin | 12 | 0 |
| PHDiplo | 56 | 28 |
| Scores | 61 | 23 |
| Report | 9 | 2 |
| RST_TRN | 20 | 15 |
| SVGA | 1 | 0 |
| VPAInit | 35 | 29 |
| Ini | 19 | 16 |
| VPA4 | 39 | 27 |
| VPA3 | 96 | 66 |
| ExtFeat | 178 | 116 |
| HullHelp | 2 | 0 |
| Building | 74 | 57 |
| VCS | 58 | 46 |
| Simul | 81 | 43 |
| Plansim | 43 | 38 |
| VPA2 | 153 | 76 |
| VPACC | 19 | 10 |
| PHostM | 36 | 15 |
| Messages | 74 | 45 |
| Config | 25 | 18 |
| VPAData | 183 | 137 |
| VHLP | 2 | 2 |
| Screen | 71 | 54 |
| VPAExit | 13 | 10 |
| ScrSaver | 1 | 0 |
| Details | 8 | 0 |
| VPA | 2 | 1 |
| **Summe** | 1779 | 1175 |

| Unit | Routine | Quelle | Ziel | Ausgeführt |
|---|---|---|---|---:|
| TPCompat | V64Names | tpcompat.pas:73 | TPCompat.cpp | 85 % |
| TPCompat | V64CopyFile | tpcompat.pas:102 | TPCompat.cpp |  |
| TPCompat | V64Do | tpcompat.pas:133 | TPCompat.cpp | 46 % |
| TPCompat | FileExistsDos | tpcompat.pas:154 | TPCompat.cpp | 100 % |
| TPCompat | V64 | tpcompat.pas:157 | TPCompat.cpp | 100 % |
| TPCompat | V64Newer | tpcompat.pas:160 | TPCompat.cpp | 100 % |
| TPCompat | MaxAvail | tpcompat.pas:163 | TPCompat.cpp | 100 % |
| TPCompat | MemAvail | tpcompat.pas:164 | TPCompat.cpp | 100 % |
| TPCompat | AnyNonZero | tpcompat.pas:166 | TPCompat.cpp | 100 % |
| TPCompat | RolSum16 | tpcompat.pas:174 | TPCompat.cpp | 100 % |
| TPCompat | BiosTicks | tpcompat.pas:184 | TPCompat.cpp | 100 % |
| TPCompat | SleepMs | tpcompat.pas:189 | TPCompat.cpp |  |
| TPCompat | PreciseDelay | tpcompat.pas:194 | TPCompat.cpp | 100 % |
| TPCompat | MsTimer | tpcompat.pas:199 | TPCompat.cpp |  |
| TPCompat | DosOpen | tpcompat.pas:204 | TPCompat.cpp | 76 % |
| TPCompat | Valid | tpcompat.pas:230 | TPCompat.cpp | 100 % |
| TPCompat | DosClose | tpcompat.pas:235 | TPCompat.cpp | 80 % |
| TPCompat | DosRead | tpcompat.pas:242 | TPCompat.cpp | 79 % |
| TPCompat | DosWrite | tpcompat.pas:254 | TPCompat.cpp | 79 % |
| TPCompat | DosSeek | tpcompat.pas:266 | TPCompat.cpp |  |
| TPCompat | DosGetAttr | tpcompat.pas:276 | TPCompat.cpp |  |
| TPCompat | DosErase | tpcompat.pas:284 | TPCompat.cpp | 83 % |
| TPCompat | DosRename | tpcompat.pas:289 | TPCompat.cpp |  |
| TPCompat | FindShared | tpcompat.pas:294 | TPCompat.cpp | 73 % |
| TPCompat | WriteSharedPlaces | tpcompat.pas:315 | TPCompat.cpp |  |
| TPCompat | SecondsSinceProcessStart | tpcompat.pas:326 | TPCompat.cpp | 100 % |
| TPCompat | EarlyLog | tpcompat.pas:329 | TPCompat.cpp | 90 % |
| PcSpk | SpkSound | pcspk.pas:8 | PcSpk.cpp |  |
| PcSpk | SpkNoSound | pcspk.pas:9 | PcSpk.cpp |  |
| AuxF | IIF | auxf.pas:42 | AuxF.cpp | 100 % |
| AuxF | IIFL | auxf.pas:47 | AuxF.cpp |  |
| AuxF | Within | auxf.pas:52 | AuxF.cpp |  |
| AuxF | Sign | auxf.pas:58 | AuxF.cpp | 88 % |
| AuxF | Min | auxf.pas:64 | AuxF.cpp | 100 % |
| AuxF | Max | auxf.pas:69 | AuxF.cpp | 100 % |
| AuxF | MinL | auxf.pas:74 | AuxF.cpp | 100 % |
| AuxF | MaxL | auxf.pas:79 | AuxF.cpp | 100 % |
| AuxF | Diff | auxf.pas:84 | AuxF.cpp | 100 % |
| AuxF | Delay | auxf.pas:89 | AuxF.cpp |  |
| AuxF | Sound | auxf.pas:94 | AuxF.cpp |  |
| AuxF | NoSound | auxf.pas:99 | AuxF.cpp |  |
| AuxF | Timer | auxf.pas:104 | AuxF.cpp | 100 % |
| StrF | LTrim | strf.pas:77 | StrF.cpp | 100 % |
| StrF | RTrim | strf.pas:83 | StrF.cpp | 100 % |
| StrF | Trim | strf.pas:89 | StrF.cpp | 100 % |
| StrF | ITrim | strf.pas:95 | StrF.cpp | 100 % |
| StrF | RLen | strf.pas:98 | StrF.cpp | 100 % |
| StrF | LPad | strf.pas:105 | StrF.cpp | 100 % |
| StrF | RPad | strf.pas:111 | StrF.cpp | 100 % |
| StrF | Upper | strf.pas:117 | StrF.cpp | 100 % |
| StrF | Lower | strf.pas:124 | StrF.cpp |  |
| StrF | Capitalize | strf.pas:131 | StrF.cpp | 92 % |
| StrF | ProcessTabs | strf.pas:145 | StrF.cpp | 60 % |
| StrF | Value | strf.pas:160 | StrF.cpp | 93 % |
| StrF | NStr | strf.pas:175 | StrF.cpp | 100 % |
| StrF | NStr0 | strf.pas:183 | StrF.cpp | 100 % |
| StrF | NStr0Pad | strf.pas:191 | StrF.cpp |  |
| StrF | NStr00 | strf.pas:200 | StrF.cpp | 100 % |
| StrF | NSStr | strf.pas:208 | StrF.cpp | 100 % |
| StrF | NStrMax | strf.pas:216 | StrF.cpp | 100 % |
| StrF | NStrDiff | strf.pas:229 | StrF.cpp |  |
| StrF | Proper | strf.pas:246 | StrF.cpp | 100 % |
| StrF | LeftWord | strf.pas:254 | StrF.cpp | 100 % |
| StrF | Parse | strf.pas:266 | StrF.cpp | 100 % |
| StrF | StrSubst | strf.pas:286 | StrF.cpp | 100 % |
| StrF | StrCmp | strf.pas:300 | StrF.cpp | 100 % |
| StrF | PosInStr | strf.pas:312 | StrF.cpp | 100 % |
| StrF | ItemPos | strf.pas:334 | StrF.cpp | 100 % |
| StrF | ItemStr | strf.pas:351 | StrF.cpp | 100 % |
| Keyboard | StuffKey | keyboard.pas:37 | Keyboard.cpp | 86 % |
| Keyboard | Pump | keyboard.pas:46 | Keyboard.cpp | 100 % |
| Keyboard | FastKeyPressed | keyboard.pas:59 | Keyboard.cpp | 100 % |
| Keyboard | KeyPressed | keyboard.pas:65 | Keyboard.cpp | 100 % |
| Keyboard | ReadKey | keyboard.pas:72 | Keyboard.cpp | 100 % |
| Keyboard | PreviewKey | keyboard.pas:88 | Keyboard.cpp |  |
| Keyboard | KbdFlags | keyboard.pas:94 | Keyboard.cpp | 100 % |
| Mouse | InGraphMode | mouse.pas:97 | Mouse.cpp | 100 % |
| Mouse | Dispatch | mouse.pas:102 | Mouse.cpp | 84 % |
| Mouse | IsProgMove | mouse.pas:131 | Mouse.cpp | 82 % |
| Mouse | PollMouse | mouse.pas:143 | Mouse.cpp | 51 % |
| Mouse | LockScreen | mouse.pas:197 | Mouse.cpp | 80 % |
| Mouse | UnlockScreen | mouse.pas:204 | Mouse.cpp | 80 % |
| Mouse | SuspendScreenLock | mouse.pas:211 | Mouse.cpp | 83 % |
| Mouse | ResumeScreenLock | mouse.pas:217 | Mouse.cpp | 60 % |
| Mouse | FlushMouse | mouse.pas:224 | Mouse.cpp | 70 % |
| Mouse | EnableMouse | mouse.pas:232 | Mouse.cpp | 88 % |
| Mouse | DisableMouse | mouse.pas:242 | Mouse.cpp | 100 % |
| Mouse | ShowMouse | mouse.pas:248 | Mouse.cpp | 100 % |
| Mouse | HideMouse | mouse.pas:249 | Mouse.cpp | 100 % |
| Mouse | SuspendMouse | mouse.pas:250 | Mouse.cpp |  |
| Mouse | ResumeMouse | mouse.pas:251 | Mouse.cpp |  |
| Mouse | HookMouseEvent | mouse.pas:253 | Mouse.cpp | 88 % |
| Mouse | UnHookMouseEvent | mouse.pas:262 | Mouse.cpp |  |
| Mouse | SetPointerShape | mouse.pas:267 | Mouse.cpp | 100 % |
| Mouse | SetMouseSensitivity | mouse.pas:271 | Mouse.cpp |  |
| Mouse | SetMouseRange | mouse.pas:275 | Mouse.cpp | 100 % |
| Mouse | MoveMouse | mouse.pas:280 | Mouse.cpp | 100 % |
| Mouse | AllocateStatusBuffer | mouse.pas:295 | Mouse.cpp | 100 % |
| Mouse | SaveMouseStatus | mouse.pas:296 | Mouse.cpp | 100 % |
| Mouse | RestoreMouseStatus | mouse.pas:297 | Mouse.cpp | 100 % |
| UtilExt | UtilXIsPHost | utilext.pas:120 | UtilExt.cpp | 100 % |
| UtilExt | StrIf | utilext.pas:125 | UtilExt.cpp |  |
| UtilExt | ClearAll | utilext.pas:130 | UtilExt.cpp | 92 % |
| UtilExt | UtilXBegin | utilext.pas:147 | UtilExt.cpp | 100 % |
| UtilExt | UtilXAddBang | utilext.pas:157 | UtilExt.cpp |  |
| UtilExt | UtilXSetUfo | utilext.pas:173 | UtilExt.cpp |  |
| UtilExt | UtilXLoadSkore | utilext.pas:180 | UtilExt.cpp | 40 % |
| UtilExt | UtilXFindScore | utilext.pas:210 | UtilExt.cpp | 22 % |
| UtilExt | UtilXHaveScores | utilext.pas:233 | UtilExt.cpp | 100 % |
| UtilExt | SetDefaults | utilext.pas:240 | UtilExt.cpp | 100 % |
| UtilExt | UtilXConfigLine.GetList | utilext.pas:261 | UtilExt.cpp |  |
| UtilExt | UtilXConfigLine | utilext.pas:257 | UtilExt.cpp | 100 % |
| UtilExt | ExpLevelFromPoints | utilext.pas:320 | UtilExt.cpp |  |
| UtilExt | ExpLevelName | utilext.pas:328 | UtilExt.cpp |  |
| UtilExt | ExpTurnsUntil | utilext.pas:346 | UtilExt.cpp |  |
| UtilExt | ShipExpPoints | utilext.pas:352 | UtilExt.cpp | 78 % |
| UtilExt | PlanetExpPoints | utilext.pas:360 | UtilExt.cpp | 78 % |
| UtilExt | ShipExpLevelX | utilext.pas:368 | UtilExt.cpp | 92 % |
| UtilExt | PlanetExpLevelX | utilext.pas:385 | UtilExt.cpp | 92 % |
| UtilExt | GetShipExpLevel | utilext.pas:402 | UtilExt.cpp | 90 % |
| UtilExt | GetPlanetExpLevel | utilext.pas:411 | UtilExt.cpp | 90 % |
| UtilExt | PlanetExpGrowth | utilext.pas:420 | UtilExt.cpp |  |
| UtilExt | ExpNextText | utilext.pas:433 | UtilExt.cpp |  |
| UtilExt | ExpInfoLine | utilext.pas:442 | UtilExt.cpp |  |
| UtilExt | WormStabilityName | utilext.pas:458 | UtilExt.cpp |  |
| UtilExt | BangKindName | utilext.pas:467 | UtilExt.cpp |  |
| UtilExt | MineQuotaText | utilext.pas:478 | UtilExt.cpp | 62 % |
| UtilExt | UtilXScorePage | utilext.pas:492 | UtilExt.cpp | 46 % |
| PVCRALG | MapVCR.MapSide | pvcralg.pas:285 | PVCRALG.cpp | 87 % |
| PVCRALG | MapVCR | pvcralg.pas:281 | PVCRALG.cpp | 100 % |
| PVCRALG | RngSeed | pvcralg.pas:349 | PVCRALG.cpp | 100 % |
| PVCRALG | Random64k | pvcralg.pas:354 | PVCRALG.cpp | 100 % |
| PVCRALG | RandomRange | pvcralg.pas:361 | PVCRALG.cpp | 100 % |
| PVCRALG | RandomRange100 | pvcralg.pas:369 | PVCRALG.cpp | 100 % |
| PVCRALG | RandomRange100LT | pvcralg.pas:376 | PVCRALG.cpp | 100 % |
| PVCRALG | DivRound | pvcralg.pas:391 | PVCRALG.cpp | 100 % |
| PVCRALG | PlayerRace | pvcralg.pas:395 | PVCRALG.cpp |  |
| PVCRALG | EMV | pvcralg.pas:402 | PVCRALG.cpp | 71 % |
| PVCRALG | ComputeBeamHitOdds | pvcralg.pas:415 | PVCRALG.cpp | 88 % |
| PVCRALG | ComputeBeamRechargeRate | pvcralg.pas:424 | PVCRALG.cpp | 88 % |
| PVCRALG | ComputeTorpHitOdds | pvcralg.pas:433 | PVCRALG.cpp | 88 % |
| PVCRALG | ComputeTubeRechargeRate | pvcralg.pas:442 | PVCRALG.cpp | 88 % |
| PVCRALG | ComputeBayRechargeRate | pvcralg.pas:451 | PVCRALG.cpp | 88 % |
| PVCRALG | SetPhost3 | pvcralg.pas:461 | PVCRALG.cpp | 100 % |
| PVCRALG | SetCapabilities | pvcralg.pas:464 | PVCRALG.cpp | 100 % |
| PVCRALG | InitBattle.PrepSide | pvcralg.pas:471 | PVCRALG.cpp | 77 % |
| PVCRALG | InitBattle | pvcralg.pas:468 | PVCRALG.cpp | 100 % |
| PVCRALG | BeamRecharge | pvcralg.pas:633 | PVCRALG.cpp | 100 % |
| PVCRALG | TorpsRecharge | pvcralg.pas:645 | PVCRALG.cpp | 100 % |
| PVCRALG | FighterRecharge | pvcralg.pas:657 | PVCRALG.cpp | 100 % |
| PVCRALG | MinL | pvcralg.pas:673 | PVCRALG.cpp | 100 % |
| PVCRALG | ComputeShieldDamageS | pvcralg.pas:676 | PVCRALG.cpp | 83 % |
| PVCRALG | ComputeHullDamageS | pvcralg.pas:686 | PVCRALG.cpp | 83 % |
| PVCRALG | ComputeCrewKilledS | pvcralg.pas:695 | PVCRALG.cpp | 80 % |
| PVCRALG | Hit | pvcralg.pas:708 | PVCRALG.cpp | 85 % |
| PVCRALG | GetDistance | pvcralg.pas:749 | PVCRALG.cpp | 100 % |
| PVCRALG | BeamFindNearestFighter | pvcralg.pas:753 | PVCRALG.cpp | 94 % |
| PVCRALG | BeamFire | pvcralg.pas:788 | PVCRALG.cpp | 94 % |
| PVCRALG | TorpsFire | pvcralg.pas:846 | PVCRALG.cpp | 100 % |
| PVCRALG | FighterLaunch | pvcralg.pas:882 | PVCRALG.cpp | 100 % |
| PVCRALG | FighterMove | pvcralg.pas:906 | PVCRALG.cpp | 95 % |
| PVCRALG | FighterAttack | pvcralg.pas:930 | PVCRALG.cpp | 86 % |
| PVCRALG | FighterIntercept | pvcralg.pas:962 | PVCRALG.cpp | 28 % |
| PVCRALG | CanStillFight | pvcralg.pas:1046 | PVCRALG.cpp | 100 % |
| PVCRALG | MoveObjects | pvcralg.pas:1057 | PVCRALG.cpp | 100 % |
| PVCRALG | CompareDetectorStatus | pvcralg.pas:1072 | PVCRALG.cpp |  |
| PVCRALG | SetDetectorStatus | pvcralg.pas:1082 | PVCRALG.cpp | 100 % |
| PVCRALG | CheckCombatActivity | pvcralg.pas:1093 | PVCRALG.cpp | 71 % |
| PVCRALG | PlayCycle | pvcralg.pas:1126 | PVCRALG.cpp | 93 % |
| PVCRALG | PlayFastForward | pvcralg.pas:1168 | PVCRALG.cpp |  |
| PVCRALG | DoneBattle.FinishSide | pvcralg.pas:1179 | PVCRALG.cpp | 65 % |
| PVCRALG | DoneBattle | pvcralg.pas:1177 | PVCRALG.cpp | 100 % |
| PVCRALG | BattleResult | pvcralg.pas:1229 | PVCRALG.cpp | 100 % |
| PVCRALG | VcrTime | pvcralg.pas:1234 | PVCRALG.cpp |  |
| PVCRALG | VcrDistance | pvcralg.pas:1237 | PVCRALG.cpp | 100 % |
| PVCRALG | VcrObjectX | pvcralg.pas:1240 | PVCRALG.cpp | 100 % |
| PVCRALG | VcrFighterX | pvcralg.pas:1243 | PVCRALG.cpp | 100 % |
| PVCRALG | VcrFighterStatus | pvcralg.pas:1246 | PVCRALG.cpp | 100 % |
| PVCRALG | VcrActiveFighters | pvcralg.pas:1249 | PVCRALG.cpp |  |
| PVCRALG | VcrBeamStatus | pvcralg.pas:1252 | PVCRALG.cpp | 100 % |
| PVCRALG | VcrLauncherStatus | pvcralg.pas:1255 | PVCRALG.cpp | 100 % |
| PVCRALG | VcrCurShield | pvcralg.pas:1259 | PVCRALG.cpp | 83 % |
| PVCRALG | VcrCurDamage | pvcralg.pas:1265 | PVCRALG.cpp | 88 % |
| PVCRALG | VcrCurCrew | pvcralg.pas:1276 | PVCRALG.cpp | 83 % |
| PVCRALG | VcrCurShieldT | pvcralg.pas:1284 | PVCRALG.cpp | 83 % |
| PVCRALG | VcrCurDamageT | pvcralg.pas:1290 | PVCRALG.cpp | 88 % |
| PVCRALG | VcrCurCrewT | pvcralg.pas:1298 | PVCRALG.cpp | 83 % |
| PVCRALG | VcrObjInfo | pvcralg.pas:1304 | PVCRALG.cpp | 100 % |
| PVCRALG | GetShield | pvcralg.pas:1308 | PVCRALG.cpp |  |
| PVCRALG | GetDamage | pvcralg.pas:1311 | PVCRALG.cpp |  |
| PVCRALG | GetCrew | pvcralg.pas:1314 | PVCRALG.cpp |  |
| PVCRALG | GetNumTorps | pvcralg.pas:1317 | PVCRALG.cpp |  |
| PVCRALG | GetNumFighters | pvcralg.pas:1320 | PVCRALG.cpp |  |
| PVCRALG | GetObjectX | pvcralg.pas:1323 | PVCRALG.cpp |  |
| PVCRALG | InitCombatCfgDefaults.F | pvcralg.pas:1333 | PVCRALG.cpp | 100 % |
| PVCRALG | InitCombatCfgDefaults.FL | pvcralg.pas:1336 | PVCRALG.cpp | 100 % |
| PVCRALG | InitCombatCfgDefaults.FE | pvcralg.pas:1339 | PVCRALG.cpp | 100 % |
| PVCRALG | InitCombatCfgDefaults | pvcralg.pas:1332 | PVCRALG.cpp | 100 % |
| PVCRALG | PvcrConfigKey.YesNo | pvcralg.pas:1380 | PVCRALG.cpp |  |
| PVCRALG | PvcrConfigKey.GetArray | pvcralg.pas:1385 | PVCRALG.cpp |  |
| PVCRALG | PvcrConfigKey.GetArrayL | pvcralg.pas:1395 | PVCRALG.cpp |  |
| PVCRALG | PvcrConfigKey.GetEMod | pvcralg.pas:1405 | PVCRALG.cpp |  |
| PVCRALG | PvcrConfigKey | pvcralg.pas:1376 | PVCRALG.cpp |  |
| PVCRALG | ExpLevelName | pvcralg.pas:1473 | PVCRALG.cpp |  |
| TCombat | Delay | tcombat.pas:70 | TCombat.cpp | 100 % |
| TCombat | VRound | tcombat.pas:77 | TCombat.cpp | 100 % |
| TCombat | convertImage | tcombat.pas:428 | TCombat.cpp |  |
| TCombat | GetStep | tcombat.pas:468 | TCombat.cpp | 57 % |
| TCombat | RND | tcombat.pas:478 | TCombat.cpp | 100 % |
| TCombat | Lemmings | tcombat.pas:488 | TCombat.cpp | 78 % |
| TCombat | Gauge | tcombat.pas:601 | TCombat.cpp | 100 % |
| TCombat | DrawShield | tcombat.pas:617 | TCombat.cpp | 100 % |
| TCombat | Hit | tcombat.pas:629 | TCombat.cpp | 98 % |
| TCombat | Blast.DrawBlast | tcombat.pas:687 | TCombat.cpp | 100 % |
| TCombat | Blast | tcombat.pas:686 | TCombat.cpp | 100 % |
| TCombat | Beam.DrawBeam | tcombat.pas:705 | TCombat.cpp | 100 % |
| TCombat | Beam | tcombat.pas:703 | TCombat.cpp | 100 % |
| TCombat | Fighter | tcombat.pas:729 | TCombat.cpp | 100 % |
| TCombat | Laser | tcombat.pas:742 | TCombat.cpp | 100 % |
| TCombat | Launcher | tcombat.pas:756 | TCombat.cpp | 100 % |
| TCombat | Torpedo.DrawTorp | tcombat.pas:773 | TCombat.cpp | 100 % |
| TCombat | Torpedo | tcombat.pas:771 | TCombat.cpp | 100 % |
| TCombat | FireBeam | tcombat.pas:809 | TCombat.cpp | 92 % |
| TCombat | FireAFB | tcombat.pas:835 | TCombat.cpp | 100 % |
| TCombat | NuCombatDefaults | tcombat.pas:868 | TCombat.cpp | 100 % |
| TCombat | FireTorpedo | tcombat.pas:881 | TCombat.cpp | 100 % |
| TCombat | LaunchFighter | tcombat.pas:925 | TCombat.cpp | 100 % |
| TCombat | MoveFighters | tcombat.pas:945 | TCombat.cpp | 65 % |
| TCombat | RechargeLasers | tcombat.pas:1018 | TCombat.cpp | 92 % |
| TCombat | Battle | tcombat.pas:1031 | TCombat.cpp | 66 % |
| TCombat | LoadPic.FB0 | tcombat.pas:1332 | TCombat.cpp | 83 % |
| TCombat | LoadPic | tcombat.pas:1323 | TCombat.cpp | 100 % |
| TCombat | AnalysePic | tcombat.pas:1470 | TCombat.cpp | 95 % |
| TCombat | SetPal | tcombat.pas:1532 | TCombat.cpp | 100 % |
| TCombat | Combat | tcombat.pas:1546 | TCombat.cpp | 94 % |
| TCombat | pvSX | tcombat.pas:1676 | TCombat.cpp | 100 % |
| TCombat | pvLR | tcombat.pas:1679 | TCombat.cpp | 100 % |
| TCombat | pvFY | tcombat.pas:1682 | TCombat.cpp | 83 % |
| TCombat | pvFmt1 | tcombat.pas:1688 | TCombat.cpp | 86 % |
| TCombat | pvDrawFighter | tcombat.pas:1698 | TCombat.cpp | 88 % |
| TCombat | pvPutShip | tcombat.pas:1705 | TCombat.cpp | 67 % |
| TCombat | pvRefreshAmmo | tcombat.pas:1715 | TCombat.cpp | 100 % |
| TCombat | pvRefreshGauges | tcombat.pas:1730 | TCombat.cpp | 100 % |
| TCombat | pvShipPoint | tcombat.pas:1749 | TCombat.cpp | 78 % |
| TCombat | pvStartFighter | tcombat.pas:1762 | TCombat.cpp | 100 % |
| TCombat | pvLandFighter | tcombat.pas:1768 | TCombat.cpp | 100 % |
| TCombat | pvKillFighter | tcombat.pas:1775 | TCombat.cpp | 100 % |
| TCombat | pvFireBeam | tcombat.pas:1786 | TCombat.cpp | 97 % |
| TCombat | pvFireTorpedo | tcombat.pas:1802 | TCombat.cpp | 100 % |
| TCombat | pvKillObject | tcombat.pas:1821 | TCombat.cpp | 56 % |
| TCombat | pvUpdateBeam | tcombat.pas:1832 | TCombat.cpp | 86 % |
| TCombat | pvUpdateLauncher | tcombat.pas:1841 | TCombat.cpp | 95 % |
| TCombat | pvDrawWeapons | tcombat.pas:1856 | TCombat.cpp | 100 % |
| TCombat | pvUpdateShips | tcombat.pas:1869 | TCombat.cpp | 97 % |
| TCombat | pvUpdateFighters | tcombat.pas:1893 | TCombat.cpp | 86 % |
| TCombat | CombatPHost.RClass | tcombat.pas:1927 | TCombat.cpp | 83 % |
| TCombat | CombatPHost.SimOwner | tcombat.pas:1931 | TCombat.cpp | 64 % |
| TCombat | CombatPHost | tcombat.pas:1918 | TCombat.cpp | 100 % |
| TCombat | TCombatInit | tcombat.pas:2090 | TCombat.cpp | 100 % |
| TCombat | TCombatFinish | tcombat.pas:2104 | TCombat.cpp | 88 % |
| ConfigIO | CConfigIO.Init | configio.pas:32 | ConfigIO.cpp | 100 % |
| ConfigIO | CConfigIO.Match | configio.pas:38 | ConfigIO.cpp |  |
| ConfigIO | CConfigIO.Assign | configio.pas:43 | ConfigIO.cpp |  |
| ConfigIO | CConfigIO.Write | configio.pas:48 | ConfigIO.cpp |  |
| ConfigIO | CConfigIO.WriteConfig | configio.pas:52 | ConfigIO.cpp |  |
| ConfigIO | CConfigIO.ReadConfig | configio.pas:97 | ConfigIO.cpp | 42 % |
| NuGame | Reset0 | nugame.pas:151 | NuGame.cpp | 100 % |
| NuGame | NuHullOf | nugame.pas:178 | NuGame.cpp | 83 % |
| NuGame | IsOn | nugame.pas:183 | NuGame.cpp | 100 % |
| NuGame | CutNum | nugame.pas:191 | NuGame.cpp | 93 % |
| NuGame | AddStellar | nugame.pas:203 | NuGame.cpp | 97 % |
| NuGame | AddWorm | nugame.pas:221 | NuGame.cpp | 94 % |
| NuGame | NuWormEntry | nugame.pas:236 | NuGame.cpp | 78 % |
| NuGame | NuWormTwoWay | nugame.pas:244 | NuGame.cpp |  |
| NuGame | NuNeutronStar | nugame.pas:254 | NuGame.cpp | 100 % |
| NuGame | CeilL | nugame.pas:259 | NuGame.cpp | 100 % |
| NuGame | NuSegDist | nugame.pas:267 | NuGame.cpp | 94 % |
| NuGame | NuRadiationAt | nugame.pas:280 | NuGame.cpp | 100 % |
| NuGame | NuRadiationSeg | nugame.pas:295 | NuGame.cpp | 88 % |
| NuGame | NuRadiationPath | nugame.pas:313 | NuGame.cpp | 92 % |
| NuGame | NuNebulaIntensity | nugame.pas:335 | NuGame.cpp | 87 % |
| NuGame | NuNebulaVisibility | nugame.pas:350 | NuGame.cpp |  |
| NuGame | NuBlackHoleBand | nugame.pas:355 | NuGame.cpp | 71 % |
| NuGame | NuCoreOnCourse | nugame.pas:373 | NuGame.cpp | 80 % |
| NuGame | RelNum | nugame.pas:384 | NuGame.cpp | 100 % |
| NuGame | NuLoad | nugame.pas:395 | NuGame.cpp | 97 % |
| NuGame | NuSet | nugame.pas:613 | NuGame.cpp | 100 % |
| NuGame | NuSetOn | nugame.pas:623 | NuGame.cpp | 100 % |
| NuGame | NuSetInt | nugame.pas:626 | NuGame.cpp | 100 % |
| NuGame | NuFofInfo | nugame.pas:638 | NuGame.cpp | 74 % |
| NuGame | NuWinInfo | nugame.pas:672 | NuGame.cpp | 24 % |
| NuGame | NuRelUsed | nugame.pas:733 | NuGame.cpp | 100 % |
| NuGame | NuRelName | nugame.pas:742 | NuGame.cpp | 75 % |
| NuGame | NuRelLoad | nugame.pas:758 | NuGame.cpp | 48 % |
| NuGame | NuRelSave | nugame.pas:795 | NuGame.cpp | 42 % |
| NuGame | NuHullGravitonic | nugame.pas:823 | NuGame.cpp | 73 % |
| NuGame | NuHullInterdictor | nugame.pas:837 | NuGame.cpp | 86 % |
| NuGame | NuHullText | nugame.pas:844 | NuGame.cpp |  |
| NuGame | NuHullSpecial | nugame.pas:850 | NuGame.cpp | 100 % |
| NuGame | NuHullElusive | nugame.pas:856 | NuGame.cpp | 77 % |
| NuGame | NuIsRaceHull | nugame.pas:868 | NuGame.cpp |  |
| PortWin | PortBeforeInitGraph | portwin.pas:12 | PortWin.cpp | 100 % |
| PortWin | PortAfterInitGraph | portwin.pas:13 | PortWin.cpp | 100 % |
| PortWin | PortToggleFullScreen | portwin.pas:14 | PortWin.cpp |  |
| PortWin | PortBeforeCloseGraph | portwin.pas:15 | PortWin.cpp | 100 % |
| ccFileUtil | IsPathSep | ccfileut.pas:75 | ccFileUtil.cpp |  |
| ccFileUtil | AppendExt | ccfileut.pas:86 | ccFileUtil.cpp |  |
| ccFileUtil | ReadStrD | ccfileut.pas:107 | ccFileUtil.cpp | 87 % |
| ccFileUtil | ReadStr | ccfileut.pas:149 | ccFileUtil.cpp | 100 % |
| ccFileUtil | ReadBuf | ccfileut.pas:163 | ccFileUtil.cpp |  |
| ccFileUtil | InitBuf | ccfileut.pas:186 | ccFileUtil.cpp | 100 % |
| ccFileUtil | FrobFN | ccfileut.pas:197 | ccFileUtil.cpp |  |
| ccFileUtil | GetFAttr | ccfileut.pas:209 | ccFileUtil.cpp |  |
| ccFileUtil | EraseFile | ccfileut.pas:218 | ccFileUtil.cpp | 100 % |
| ccFileUtil | RenameFile | ccfileut.pas:228 | ccFileUtil.cpp |  |
| Hullfunc | MemoryFailure | hullfunc.pas:184 | Hullfunc.cpp |  |
| Hullfunc | GetShipExperience | hullfunc.pas:190 | Hullfunc.cpp | 100 % |
| Hullfunc | GetPossibleExperienceLevels | hullfunc.pas:195 | Hullfunc.cpp | 100 % |
| Hullfunc | IsFunctionExistOnThisHost | hullfunc.pas:203 | Hullfunc.cpp | 37 % |
| Hullfunc | Upstr | hullfunc.pas:215 | Hullfunc.cpp | 100 % |
| Hullfunc | Split | hullfunc.pas:224 | Hullfunc.cpp | 80 % |
| Hullfunc | Strip | hullfunc.pas:236 | Hullfunc.cpp |  |
| Hullfunc | GetBasicFunctionByName | hullfunc.pas:320 | Hullfunc.cpp | 65 % |
| Hullfunc | GetFunctionId | hullfunc.pas:372 | Hullfunc.cpp | 31 % |
| Hullfunc | GetFunctionDef | hullfunc.pas:418 | Hullfunc.cpp | 67 % |
| Hullfunc | GetFunctionFromHostId | hullfunc.pas:435 | Hullfunc.cpp |  |
| Hullfunc | AddFunctionToHull | hullfunc.pas:491 | Hullfunc.cpp | 96 % |
| Hullfunc | EnumHullfuncsForHull | hullfunc.pas:536 | Hullfunc.cpp | 100 % |
| Hullfunc | HullDoes | hullfunc.pas:584 | Hullfunc.cpp | 91 % |
| Hullfunc | FindRacialAbilities | hullfunc.pas:622 | Hullfunc.cpp | 32 % |
| Hullfunc | AddFunctionToShip | hullfunc.pas:685 | Hullfunc.cpp |  |
| Hullfunc | EnumHullfuncsForShip | hullfunc.pas:718 | Hullfunc.cpp | 55 % |
| Hullfunc | ShipDoes | hullfunc.pas:751 | Hullfunc.cpp | 52 % |
| Hullfunc | EnumHullfuncs | hullfunc.pas:781 | Hullfunc.cpp | 88 % |
| Hullfunc | LoadDefaultHullfuncs | hullfunc.pas:815 | Hullfunc.cpp | 100 % |
| Hullfunc | LoadBlankHullfuncs | hullfunc.pas:876 | Hullfunc.cpp | 100 % |
| Hullfunc | LoadHullfuncPart.IncludeHullNum | hullfunc.pas:903 | Hullfunc.cpp | 78 % |
| Hullfunc | LoadHullfuncPart.ParseAllowed | hullfunc.pas:916 | Hullfunc.cpp | 60 % |
| Hullfunc | LoadHullfuncPart | hullfunc.pas:889 | Hullfunc.cpp | 100 % |
| Hullfunc | GetBasicFunctionName | hullfunc.pas:1098 | Hullfunc.cpp |  |
| Hullfunc | GetBasicFunctionTitle | hullfunc.pas:1109 | Hullfunc.cpp | 83 % |
| Hullfunc | AddSpecialDef | hullfunc.pas:1122 | Hullfunc.cpp |  |
| Hullfunc | AddShipFunctions | hullfunc.pas:1135 | Hullfunc.cpp |  |
| Hullfunc | InitHullfunc | hullfunc.pas:1147 | Hullfunc.cpp | 82 % |
| Hullfunc | DoneHullfunc | hullfunc.pas:1161 | Hullfunc.cpp |  |
| Hullfunc | NuAdvancedCloak | hullfunc.pas:1184 | Hullfunc.cpp | 100 % |
| Hullfunc | LoadHullfuncFile | hullfunc.pas:1196 | Hullfunc.cpp | 100 % |
| Hullfunc | SortHullfuncArray | hullfunc.pas:1212 | Hullfunc.cpp |  |
| Hullfunc | CompareLevelMask | hullfunc.pas:1228 | Hullfunc.cpp |  |
| Hullfunc | SortForNewShip | hullfunc.pas:1244 | Hullfunc.cpp |  |
| Hullfunc | FormatLevelMask | hullfunc.pas:1262 | Hullfunc.cpp |  |
| Hullfunc | FormatRaceMask | hullfunc.pas:1302 | Hullfunc.cpp |  |
| Hullfunc | ShipOrHullDoes | hullfunc.pas:1340 | Hullfunc.cpp | 80 % |
| Hullfunc | ShipHasAnySpecificHullfunc | hullfunc.pas:1364 | Hullfunc.cpp |  |
| Hullfunc | HaveAnyRacialAbilities | hullfunc.pas:1369 | Hullfunc.cpp |  |
| MsgRead | DecodeObject | msgread.pas:145 | MsgRead.cpp |  |
| MsgRead | TransferWildMatch | msgread.pas:158 | MsgRead.cpp |  |
| MsgRead | IsSafeTransferName | msgread.pas:180 | MsgRead.cpp |  |
| MsgRead | ReadMessages.Warning | msgread.pas:263 | MsgRead.cpp | 100 % |
| MsgRead | ReadMessages.GetLinePos | msgread.pas:272 | MsgRead.cpp | 61 % |
| MsgRead | ReadMessages.GetNumber | msgread.pas:337 | MsgRead.cpp | 94 % |
| MsgRead | ReadMessages.GetName | msgread.pas:351 | MsgRead.cpp |  |
| MsgRead | ReadMessages.GetShipName | msgread.pas:363 | MsgRead.cpp |  |
| MsgRead | ReadMessages.GetRace | msgread.pas:375 | MsgRead.cpp | 80 % |
| MsgRead | ReadMessages.GetNRace | msgread.pas:391 | MsgRead.cpp |  |
| MsgRead | ReadMessages.HeaderPlanetMatches | msgread.pas:407 | MsgRead.cpp |  |
| MsgRead | ReadMessages.GetPlanet | msgread.pas:421 | MsgRead.cpp |  |
| MsgRead | ReadMessages.GetWeb | msgread.pas:441 | MsgRead.cpp | 100 % |
| MsgRead | ReadMessages.GetActivity | msgread.pas:448 | MsgRead.cpp | 91 % |
| MsgRead | ReadMessages.GetStable | msgread.pas:458 | MsgRead.cpp |  |
| MsgRead | ReadMessages.GetYN | msgread.pas:468 | MsgRead.cpp |  |
| MsgRead | ReadMessages.GetRates | msgread.pas:475 | MsgRead.cpp |  |
| MsgRead | ReadMessages.GetPBP | msgread.pas:490 | MsgRead.cpp | 78 % |
| MsgRead | ReadMessages.CheckSender | msgread.pas:511 | MsgRead.cpp |  |
| MsgRead | ReadMessages.GetObject | msgread.pas:523 | MsgRead.cpp |  |
| MsgRead | ReadMessages.GetData | msgread.pas:545 | MsgRead.cpp |  |
| MsgRead | ReadMessages.FindVCR | msgread.pas:627 | MsgRead.cpp |  |
| MsgRead | ReadMessages.KeepMark | msgread.pas:669 | MsgRead.cpp | 61 % |
| MsgRead | ReadMessages.CheckCRC | msgread.pas:719 | MsgRead.cpp | 90 % |
| MsgRead | ReadMessages.CheckMessageCRC | msgread.pas:741 | MsgRead.cpp | 100 % |
| MsgRead | ReadMessages.CheckVcrCRC | msgread.pas:757 | MsgRead.cpp | 100 % |
| MsgRead | ReadMessages.MergeMessage | msgread.pas:765 | MsgRead.cpp |  |
| MsgRead | ReadMessages.MergeVCRs | msgread.pas:806 | MsgRead.cpp |  |
| MsgRead | ReadMessages.WriteHConfigTxt | msgread.pas:855 | MsgRead.cpp |  |
| MsgRead | ReadMessages.PurgeUtilData | msgread.pas:872 | MsgRead.cpp | 88 % |
| MsgRead | ReadMessages.PrepareUtilData | msgread.pas:915 | MsgRead.cpp | 96 % |
| MsgRead | ReadMessages.FinishUtilData | msgread.pas:949 | MsgRead.cpp | 100 % |
| MsgRead | StoreUtilData.StoreRecord | msgread.pas:973 | MsgRead.cpp |  |
| MsgRead | ReadMessages.StoreUtilData | msgread.pas:966 | MsgRead.cpp | 100 % |
| MsgRead | ReadMessages.InitRec | msgread.pas:994 | MsgRead.cpp | 74 % |
| MsgRead | ReadMessages.InitRecU | msgread.pas:1023 | MsgRead.cpp | 100 % |
| MsgRead | ReadMessages.StoreRecGen | msgread.pas:1031 | MsgRead.cpp | 35 % |
| MsgRead | ReadMessages.StoreRecU | msgread.pas:1189 | MsgRead.cpp | 100 % |
| MsgRead | ReadMessages.StoreRec | msgread.pas:1195 | MsgRead.cpp | 100 % |
| MsgRead | ReadMessages.CheckMsgObj | msgread.pas:1211 | MsgRead.cpp | 100 % |
| MsgRead | ReadMessages.WriteFile | msgread.pas:1240 | MsgRead.cpp |  |
| MsgRead | ReadUtilA3.UStr | msgread.pas:1303 | MsgRead.cpp |  |
| MsgRead | ReadUtilA3.Rd | msgread.pas:1313 | MsgRead.cpp |  |
| MsgRead | ReadUtilA3.SetDamage | msgread.pas:1320 | MsgRead.cpp |  |
| MsgRead | ReadUtilA3.IsExec | msgread.pas:1327 | MsgRead.cpp |  |
| MsgRead | ReadUtilA3.LFWrite | msgread.pas:1337 | MsgRead.cpp |  |
| MsgRead | ReadMessages.ReadUtilA3 | msgread.pas:1293 | MsgRead.cpp | 100 % |
| MsgRead | ReadUtilData.BlockRead | msgread.pas:1643 | MsgRead.cpp | 67 % |
| MsgRead | ReadMessages.ReadUtilData | msgread.pas:1575 | MsgRead.cpp | 100 % |
| MsgRead | ReadMessages.CheckIMSN | msgread.pas:2061 | MsgRead.cpp | 100 % |
| MsgRead | ReadMessages.MakeMCRC | msgread.pas:2089 | MsgRead.cpp | 100 % |
| MsgRead | ReadMessages.MakeVCRC | msgread.pas:2100 | MsgRead.cpp | 100 % |
| MsgRead | ReadMessages | msgread.pas:211 | MsgRead.cpp | 100 % |
| MsgWin | ReadkeyUC | msgwin.pas:78 | MsgWin.cpp |  |
| MsgWin | AddStr | msgwin.pas:86 | MsgWin.cpp |  |
| MsgWin | CountLines | msgwin.pas:101 | MsgWin.cpp |  |
| MsgWin | OutFormatted | msgwin.pas:145 | MsgWin.cpp |  |
| MsgWin | OutFormattedStr | msgwin.pas:195 | MsgWin.cpp |  |
| MsgWin | Hack | msgwin.pas:258 | MsgWin.cpp |  |
| MsgWin | NMessageBox | msgwin.pas:271 | MsgWin.cpp |  |
| MsgWin | NMessageDlg | msgwin.pas:325 | MsgWin.cpp |  |
| MsgWin | NYesNo | msgwin.pas:466 | MsgWin.cpp |  |
| MsgWin | NYesNoCancel | msgwin.pas:472 | MsgWin.cpp |  |
| MsgWin | NMemError | msgwin.pas:478 | MsgWin.cpp |  |
| MsgWin | Warning | msgwin.pas:485 | MsgWin.cpp |  |
| PHDiplo | IIFStr | phdiplo.pas:47 | PHDiplo.cpp |  |
| PHDiplo | LoadRaceNames | phdiplo.pas:59 | PHDiplo.cpp | 100 % |
| PHDiplo | RShort | phdiplo.pas:73 | PHDiplo.cpp | 69 % |
| PHDiplo | RAdj | phdiplo.pas:83 | PHDiplo.cpp |  |
| PHDiplo | Title | phdiplo.pas:93 | PHDiplo.cpp | 100 % |
| PHDiplo | Leave | phdiplo.pas:108 | PHDiplo.cpp | 83 % |
| PHDiplo | CanEdit | phdiplo.pas:120 | PHDiplo.cpp | 100 % |
| PHDiplo | DropCmd | phdiplo.pas:128 | PHDiplo.cpp |  |
| PHDiplo | ReadAllianceCommands | phdiplo.pas:143 | PHDiplo.cpp | 18 % |
| PHDiplo | GenAllianceString | phdiplo.pas:187 | PHDiplo.cpp |  |
| PHDiplo | SendAllianceCommands | phdiplo.pas:207 | PHDiplo.cpp |  |
| PHDiplo | HostAlliances | phdiplo.pas:242 | PHDiplo.cpp | 88 % |
| PHDiplo | ReadTAlliance | phdiplo.pas:255 | PHDiplo.cpp | 47 % |
| PHDiplo | SendTAlliance | phdiplo.pas:274 | PHDiplo.cpp |  |
| PHDiplo | THostAllyFCodes | phdiplo.pas:289 | PHDiplo.cpp |  |
| PHDiplo | RenameRace | phdiplo.pas:304 | PHDiplo.cpp |  |
| PHDiplo | PHostDiplomacy.MineCh | phdiplo.pas:353 | PHDiplo.cpp | 62 % |
| PHDiplo | PHostDiplomacy.DrawRow | phdiplo.pas:360 | PHDiplo.cpp | 76 % |
| PHDiplo | PHostDiplomacy.DrawFoot | phdiplo.pas:419 | PHDiplo.cpp | 100 % |
| PHDiplo | PHostDiplomacy.DrawAll | phdiplo.pas:442 | PHDiplo.cpp | 94 % |
| PHDiplo | PHostDiplomacy.SetLvl | phdiplo.pas:460 | PHDiplo.cpp |  |
| PHDiplo | PHostDiplomacy.RemoteDefault | phdiplo.pas:500 | PHDiplo.cpp | 70 % |
| PHDiplo | PHostDiplomacy | phdiplo.pas:341 | PHDiplo.cpp | 100 % |
| PHDiplo | THostDiplomacy.DrawRow | phdiplo.pas:584 | PHDiplo.cpp | 59 % |
| PHDiplo | THostDiplomacy.DrawAll | phdiplo.pas:608 | PHDiplo.cpp | 82 % |
| PHDiplo | THostDiplomacy | phdiplo.pas:572 | PHDiplo.cpp | 100 % |
| PHDiplo | ClassicDiplomacy | phdiplo.pas:682 | PHDiplo.cpp | 83 % |
| PHDiplo | FillTempl | phdiplo.pas:724 | PHDiplo.cpp |  |
| PHDiplo | PickTemplate.Draw | phdiplo.pas:751 | PHDiplo.cpp |  |
| PHDiplo | PickTemplate | phdiplo.pas:748 | PHDiplo.cpp |  |
| PHDiplo | PHostCommandList.Collect | phdiplo.pas:791 | PHDiplo.cpp |  |
| PHDiplo | PHostCommandList.Draw | phdiplo.pas:808 | PHDiplo.cpp |  |
| PHDiplo | PHostCommandList.AddLine | phdiplo.pas:835 | PHDiplo.cpp |  |
| PHDiplo | PHostCommandList.Input | phdiplo.pas:851 | PHDiplo.cpp |  |
| PHDiplo | PHostCommandList | phdiplo.pas:782 | PHDiplo.cpp |  |
| PHDiplo | FCAdd | phdiplo.pas:920 | PHDiplo.cpp | 67 % |
| PHDiplo | FCLoad.TryOpen | phdiplo.pas:952 | PHDiplo.cpp | 82 % |
| PHDiplo | FCLoad | phdiplo.pas:946 | PHDiplo.cpp | 100 % |
| PHDiplo | SameCI | phdiplo.pas:1002 | PHDiplo.cpp | 100 % |
| PHDiplo | FCNuSet | phdiplo.pas:1008 | PHDiplo.cpp |  |
| PHDiplo | FCIsSpecial | phdiplo.pas:1024 | PHDiplo.cpp | 75 % |
| PHDiplo | FCAllowedRandom | phdiplo.pas:1040 | PHDiplo.cpp | 100 % |
| PHDiplo | FCRaceOK | phdiplo.pas:1052 | PHDiplo.cpp |  |
| PHDiplo | FCHas | phdiplo.pas:1073 | PHDiplo.cpp |  |
| PHDiplo | FCHostOK | phdiplo.pas:1084 | PHDiplo.cpp |  |
| PHDiplo | RegRestricted | phdiplo.pas:1093 | PHDiplo.cpp | 100 % |
| PHDiplo | FCFind | phdiplo.pas:1100 | PHDiplo.cpp | 71 % |
| PHDiplo | FCRegOnly | phdiplo.pas:1111 | PHDiplo.cpp | 82 % |
| PHDiplo | FCRegWarning | phdiplo.pas:1121 | PHDiplo.cpp | 75 % |
| PHDiplo | FCDesc | phdiplo.pas:1129 | PHDiplo.cpp |  |
| PHDiplo | FCPick.Draw | phdiplo.pas:1158 | PHDiplo.cpp |  |
| PHDiplo | FCPick | phdiplo.pas:1147 | PHDiplo.cpp |  |
| PHDiplo | WinTrailerKeys.Advance | phdiplo.pas:1265 | PHDiplo.cpp |  |
| PHDiplo | WinTrailerKeys.Rnd16 | phdiplo.pas:1269 | PHDiplo.cpp |  |
| PHDiplo | WinTrailerKeys.RndMax | phdiplo.pas:1274 | PHDiplo.cpp |  |
| PHDiplo | WinTrailerKeys | phdiplo.pas:1259 | PHDiplo.cpp |  |
| Scores | NuWinLoad | scores.pas:40 | Scores.cpp | 53 % |
| Scores | CalcScore | scores.pas:63 | Scores.cpp | 100 % |
| Scores | ArrangeScores | scores.pas:72 | Scores.cpp | 100 % |
| Scores | ReArrangeScores | scores.pas:95 | Scores.cpp |  |
| Scores | DrawHistory | scores.pas:110 | Scores.cpp | 25 % |
| Scores | WriteScores.Clr | scores.pas:207 | Scores.cpp | 89 % |
| Scores | WriteScores.DrawFirst | scores.pas:216 | Scores.cpp | 78 % |
| Scores | WriteScores | scores.pas:191 | Scores.cpp | 100 % |
| Scores | ScoreScreens | scores.pas:432 | Scores.cpp | 100 % |
| Scores | NuAdvList.LoadAll | scores.pas:461 | Scores.cpp |  |
| Scores | NuAdvList.LoadRace | scores.pas:513 | Scores.cpp |  |
| Scores | NuAdvList.Draw | scores.pas:561 | Scores.cpp |  |
| Scores | NuAdvList.SetRace | scores.pas:623 | Scores.cpp |  |
| Scores | NuAdvList | scores.pas:448 | Scores.cpp |  |
| Scores | PTrim | scores.pas:682 | Scores.cpp |  |
| Scores | PVal | scores.pas:689 | Scores.cpp |  |
| Scores | PDay | scores.pas:699 | Scores.cpp |  |
| Scores | PProfLoad | scores.pas:712 | Scores.cpp | 18 % |
| Scores | PStarColor | scores.pas:795 | Scores.cpp |  |
| Scores | PStars | scores.pas:806 | Scores.cpp |  |
| Scores | Place | scores.pas:829 | Scores.cpp |  |
| Scores | PadR | scores.pas:842 | Scores.cpp |  |
| Scores | PProfPage.Days | scores.pas:851 | Scores.cpp |  |
| Scores | PProfPage.Draw | scores.pas:864 | Scores.cpp |  |
| Scores | PProfPage | scores.pas:847 | Scores.cpp |  |
| Scores | NuDiplomacy.Limit | scores.pas:1049 | Scores.cpp | 81 % |
| Scores | ChLine.Fld | scores.pas:1065 | Scores.cpp | 73 % |
| Scores | NuDiplomacy.ChLine | scores.pas:1062 | Scores.cpp | 100 % |
| Scores | NuDiplomacy.ChSeenSave | scores.pas:1081 | Scores.cpp | 92 % |
| Scores | NuDiplomacy.ChScan | scores.pas:1106 | Scores.cpp | 75 % |
| Scores | NuDiplomacy.Envelope | scores.pas:1163 | Scores.cpp | 100 % |
| Scores | NuDiplomacy.PlName | scores.pas:1171 | Scores.cpp | 100 % |
| Scores | NuDiplomacy.DrawRow | scores.pas:1176 | Scores.cpp | 78 % |
| Scores | NuDiplomacy.DrawFoot | scores.pas:1237 | Scores.cpp | 87 % |
| Scores | NuDiplomacy.DrawAll | scores.pas:1274 | Scores.cpp | 93 % |
| Scores | NuDiplomacy.ChatOut | scores.pas:1307 | Scores.cpp |  |
| Scores | Chat.Field | scores.pas:1346 | Scores.cpp |  |
| Scores | Chat.MKey | scores.pas:1356 | Scores.cpp |  |
| Scores | Chat.Side | scores.pas:1370 | Scores.cpp |  |
| Scores | Chat.Mine | scores.pas:1375 | Scores.cpp |  |
| Scores | Chat.Before | scores.pas:1380 | Scores.cpp |  |
| Scores | Chat.Tidy | scores.pas:1390 | Scores.cpp |  |
| Scores | Chat.Load | scores.pas:1432 | Scores.cpp |  |
| Scores | Chat.LoadNote | scores.pas:1500 | Scores.cpp |  |
| Scores | Chat.SaveNote | scores.pas:1524 | Scores.cpp |  |
| Scores | Chat.Wrap | scores.pas:1562 | Scores.cpp |  |
| Scores | Chat.Lines | scores.pas:1584 | Scores.cpp |  |
| Scores | Chat.RN | scores.pas:1590 | Scores.cpp |  |
| Scores | Chat.Draw | scores.pas:1596 | Scores.cpp |  |
| Scores | Write1.Wrap | scores.pas:1684 | Scores.cpp |  |
| Scores | Write1.Where | scores.pas:1711 | Scores.cpp |  |
| Scores | Chat.Write1 | scores.pas:1674 | Scores.cpp |  |
| Scores | NuDiplomacy.Chat | scores.pas:1328 | Scores.cpp |  |
| Scores | NuDiplomacy.SetLevel | scores.pas:1828 | Scores.cpp |  |
| Scores | NuDiplomacy | scores.pas:1033 | Scores.cpp | 100 % |
| Scores | NuTable.MakeRows | scores.pas:1927 | Scores.cpp |  |
| Scores | NuTable.LoadTurn | scores.pas:1943 | Scores.cpp |  |
| Scores | NuTable.HullWorth | scores.pas:1965 | Scores.cpp |  |
| Scores | NuTable.Guess | scores.pas:1980 | Scores.cpp | 35 % |
| Scores | NuTable.DrawRow | scores.pas:2021 | Scores.cpp | 95 % |
| Scores | NuTable | scores.pas:1914 | Scores.cpp | 100 % |
| Report | WriteReport.CountHull | report.pas:82 | Report.cpp |  |
| Report | WriteReport.InitData | report.pas:96 | Report.cpp |  |
| Report | WriteReport.NextObject | report.pas:120 | Report.cpp |  |
| Report | WriteReport.FormatNNN | report.pas:184 | Report.cpp |  |
| Report | WriteReport.GetValue | report.pas:200 | Report.cpp |  |
| Report | WriteReport.FormatPrint | report.pas:346 | Report.cpp |  |
| Report | WriteReport.MakeReport | report.pas:430 | Report.cpp |  |
| Report | WriteReport.CreateReport | report.pas:477 | Report.cpp | 24 % |
| Report | WriteReport | report.pas:66 | Report.cpp | 100 % |
| RST_TRN | DeScrambleShipNames.ProcessName | rst_trn.pas:49 | RST_TRN.cpp |  |
| RST_TRN | DeScrambleShipNames | rst_trn.pas:38 | RST_TRN.cpp |  |
| RST_TRN | CheckPlanetsRegistration.DOSPReadNumber | rst_trn.pas:145 | RST_TRN.cpp |  |
| RST_TRN | CheckPlanetsRegistration | rst_trn.pas:132 | RST_TRN.cpp | 100 % |
| RST_TRN | MakeTRN.PutI2 | rst_trn.pas:263 | RST_TRN.cpp | 100 % |
| RST_TRN | MakeTRN.PutI4 | rst_trn.pas:267 | RST_TRN.cpp | 100 % |
| RST_TRN | MakeTRN.PutCmd | rst_trn.pas:271 | RST_TRN.cpp | 100 % |
| RST_TRN | MakeTRN.DiffI0 | rst_trn.pas:278 | RST_TRN.cpp | 100 % |
| RST_TRN | MakeTRN.DiffI2 | rst_trn.pas:282 | RST_TRN.cpp | 100 % |
| RST_TRN | MakeTRN.DiffI4 | rst_trn.pas:286 | RST_TRN.cpp | 100 % |
| RST_TRN | MakeTRN.DiffArr | rst_trn.pas:290 | RST_TRN.cpp | 100 % |
| RST_TRN | MakeTRN.DiffTransfer | rst_trn.pas:297 | RST_TRN.cpp | 100 % |
| RST_TRN | MakeTRN.CopyFileToFile | rst_trn.pas:310 | RST_TRN.cpp | 91 % |
| RST_TRN | MakeTRN.SendFile | rst_trn.pas:329 | RST_TRN.cpp |  |
| RST_TRN | MakeTRN.SendString | rst_trn.pas:364 | RST_TRN.cpp | 100 % |
| RST_TRN | MakeTRN.SendTAllies | rst_trn.pas:377 | RST_TRN.cpp |  |
| RST_TRN | MakeTRN.SendPHostCommands | rst_trn.pas:398 | RST_TRN.cpp | 85 % |
| RST_TRN | MakeTRN | rst_trn.pas:240 | RST_TRN.cpp | 100 % |
| RST_TRN | UnpackRST.CheckOffs | rst_trn.pas:740 | RST_TRN.cpp | 60 % |
| RST_TRN | UnpackRST | rst_trn.pas:714 | RST_TRN.cpp | 100 % |
| SVGA | SVGAProc | svga.pas:15 | SVGA.cpp |  |
| VPAInit | InvalidParm | vpainit.pas:63 | VPAInit.cpp |  |
| VPAInit | Parameters.WriteFeature | vpainit.pas:76 | VPAInit.cpp |  |
| VPAInit | Parameters | vpainit.pas:69 | VPAInit.cpp | 100 % |
| VPAInit | EraseBoundMarkers | vpainit.pas:181 | VPAInit.cpp |  |
| VPAInit | MayBeThatShip | vpainit.pas:189 | VPAInit.cpp | 88 % |
| VPAInit | BackTrack | vpainit.pas:206 | VPAInit.cpp | 25 % |
| VPAInit | ProcessName | vpainit.pas:264 | VPAInit.cpp | 80 % |
| VPAInit | LoadPlanetsData | vpainit.pas:276 | VPAInit.cpp | 100 % |
| VPAInit | ClearAlienShip | vpainit.pas:379 | VPAInit.cpp |  |
| VPAInit | GetShipTarget | vpainit.pas:386 | VPAInit.cpp | 90 % |
| VPAInit | CheckPHOST | vpainit.pas:420 | VPAInit.cpp | 95 % |
| VPAInit | MapInit | vpainit.pas:467 | VPAInit.cpp | 100 % |
| VPAInit | LoadMap.LoadXYPlan | vpainit.pas:484 | VPAInit.cpp | 100 % |
| VPAInit | LoadMap.MergeMaps | vpainit.pas:497 | VPAInit.cpp |  |
| VPAInit | LoadMap | vpainit.pas:476 | VPAInit.cpp | 100 % |
| VPAInit | MergeScores | vpainit.pas:573 | VPAInit.cpp | 100 % |
| VPAInit | ReadData | vpainit.pas:582 | VPAInit.cpp | 77 % |
| VPAInit | NuApplyConfig.SetInt | vpainit.pas:1274 | VPAInit.cpp | 38 % |
| VPAInit | NuApplyConfig.SetBool | vpainit.pas:1284 | VPAInit.cpp | 60 % |
| VPAInit | NuApplyConfig | vpainit.pas:1273 | VPAInit.cpp | 100 % |
| VPAInit | StartC | vpainit.pas:1306 | VPAInit.cpp | 100 % |
| VPAInit | StartL | vpainit.pas:1311 | VPAInit.cpp | 100 % |
| VPAInit | OpenGraph.GrErr | vpainit.pas:1322 | VPAInit.cpp | 67 % |
| VPAInit | OpenGraph | vpainit.pas:1318 | VPAInit.cpp | 100 % |
| VPAInit | CheckOutMap | vpainit.pas:1411 | VPAInit.cpp | 67 % |
| VPAInit | InitMouse | vpainit.pas:1461 | VPAInit.cpp | 85 % |
| VPAInit | DecryptPassword | vpainit.pas:1490 | VPAInit.cpp | 100 % |
| VPAInit | HavePassword | vpainit.pas:1506 | VPAInit.cpp |  |
| VPAInit | CheckDataFiles | vpainit.pas:1514 | VPAInit.cpp | 62 % |
| VPAInit | CheckNewRST | vpainit.pas:1607 | VPAInit.cpp | 49 % |
| VPAInit | CheckPassword | vpainit.pas:1698 | VPAInit.cpp | 30 % |
| VPAInit | InitHelp | vpainit.pas:1759 | VPAInit.cpp | 100 % |
| VPAInit | LoadDistanceTable | vpainit.pas:1764 | VPAInit.cpp | 82 % |
| VPAInit | InitMarkers | vpainit.pas:1778 | VPAInit.cpp | 100 % |
| VPAInit | StartVPA | vpainit.pas:1791 | VPAInit.cpp | 96 % |
| Ini | ini_init_vpa | ini.pas:97 | Ini.cpp | 100 % |
| Ini | ini_add | ini.pas:130 | Ini.cpp | 56 % |
| Ini | ini_showmenu | ini.pas:156 | Ini.cpp |  |
| Ini | ini_initialized | ini.pas:287 | Ini.cpp |  |
| Ini | ini_issection | ini.pas:301 | Ini.cpp | 100 % |
| Ini | ini_findmissing | ini.pas:317 | Ini.cpp | 82 % |
| Ini | ini_valuestr | ini.pas:332 | Ini.cpp |  |
| Ini | ini_getvalue | ini.pas:344 | Ini.cpp | 48 % |
| Ini | ini_copy | ini.pas:371 | Ini.cpp | 54 % |
| Ini | ini_equal | ini.pas:398 | Ini.cpp | 38 % |
| Ini | ini_free | ini.pas:417 | Ini.cpp | 54 % |
| Ini | ini_checkchanged | ini.pas:427 | Ini.cpp | 82 % |
| Ini | ini_readentry | ini.pas:468 | Ini.cpp | 89 % |
| Ini | ini_save | ini.pas:508 | Ini.cpp | 59 % |
| Ini | GetIniFile | ini.pas:623 | Ini.cpp | 81 % |
| Ini | ini_read | ini.pas:633 | Ini.cpp | 100 % |
| Ini | Check_VPAHelp | ini.pas:657 | Ini.cpp | 82 % |
| Ini | ini_resetstate | ini.pas:681 | Ini.cpp | 100 % |
| Ini | ini_initialize | ini.pas:693 | Ini.cpp | 100 % |
| VPA4 | WriteMiningRate | vpa4.pas:66 | VPA4.cpp | 97 % |
| VPA4 | WriteMineral | vpa4.pas:107 | VPA4.cpp | 96 % |
| VPA4 | WriteActivity | vpa4.pas:129 | VPA4.cpp | 82 % |
| VPA4 | WriteIncome | vpa4.pas:141 | VPA4.cpp | 90 % |
| VPA4 | WriteTaxes | vpa4.pas:154 | VPA4.cpp | 100 % |
| VPA4 | SetTaxes | vpa4.pas:161 | VPA4.cpp | 67 % |
| VPA4 | MouseGetTarget.DrawLine | vpa4.pas:245 | VPA4.cpp |  |
| VPA4 | MouseGetTarget.NewPoint | vpa4.pas:255 | VPA4.cpp |  |
| VPA4 | MouseGetTarget.LockObj | vpa4.pas:262 | VPA4.cpp |  |
| VPA4 | MouseGetTarget | vpa4.pas:239 | VPA4.cpp |  |
| VPA4 | NearestObject.Check | vpa4.pas:327 | VPA4.cpp | 100 % |
| VPA4 | NearestObject | vpa4.pas:321 | VPA4.cpp | 100 % |
| VPA4 | Ini_Init_CMistakes | vpa4.pas:428 | VPA4.cpp | 100 % |
| VPA4 | Ini_Init_Addon | vpa4.pas:465 | VPA4.cpp | 100 % |
| VPA4 | MyMax | vpa4.pas:489 | VPA4.cpp | 41 % |
| VPA4 | PlanetInfo | vpa4.pas:1174 | VPA4.cpp | 79 % |
| VPA4 | BaseStorage.Say | vpa4.pas:1501 | VPA4.cpp | 75 % |
| VPA4 | BaseStorage.SLine | vpa4.pas:1511 | VPA4.cpp | 100 % |
| VPA4 | BaseStorage | vpa4.pas:1494 | VPA4.cpp | 100 % |
| VPA4 | LastBuilt | vpa4.pas:1580 | VPA4.cpp | 32 % |
| VPA4 | BaseInfo | vpa4.pas:1602 | VPA4.cpp | 59 % |
| VPA4 | DoChooseNumber.PutNum | vpa4.pas:1743 | VPA4.cpp |  |
| VPA4 | DoChooseNumber.BuildStruct | vpa4.pas:1753 | VPA4.cpp |  |
| VPA4 | DoChooseNumber | vpa4.pas:1735 | VPA4.cpp |  |
| VPA4 | MyCalc.DrawCursor | vpa4.pas:1811 | VPA4.cpp | 100 % |
| VPA4 | MyCalc.MyGetNum | vpa4.pas:1821 | VPA4.cpp | 76 % |
| VPA4 | MyCalc | vpa4.pas:1805 | VPA4.cpp | 100 % |
| VPA4 | SimOwnGroundAttack | vpa4.pas:2182 | VPA4.cpp | 86 % |
| VPA4 | AdvChooseNumber.PutNum | vpa4.pas:2223 | VPA4.cpp |  |
| VPA4 | AdvChooseNumber.BuildStruct | vpa4.pas:2233 | VPA4.cpp |  |
| VPA4 | SimGroundAttack.AdvChooseNumber | vpa4.pas:2218 | VPA4.cpp |  |
| VPA4 | SimGroundAttack | vpa4.pas:2191 | VPA4.cpp |  |
| VPA4 | GetTeleportDataTX | vpa4.pas:2317 | VPA4.cpp | 43 % |
| VPA4 | GetTeleportDataRX | vpa4.pas:2357 | VPA4.cpp | 53 % |
| VPA4 | GetTeleport | vpa4.pas:2405 | VPA4.cpp | 48 % |
| VPA4 | ShowTeleport | vpa4.pas:2504 | VPA4.cpp | 76 % |
| VPA4 | Ini_Init_Help | vpa4.pas:2564 | VPA4.cpp | 100 % |
| VPA4 | ShowRules | vpa4.pas:2581 | VPA4.cpp | 100 % |
| VPA4 | Orbiter | vpa4.pas:2594 | VPA4.cpp |  |
| VPA3 | CalcTaxes | vpa3.pas:94 | VPA3.cpp |  |
| VPA3 | SelectShip | vpa3.pas:150 | VPA3.cpp | 82 % |
| VPA3 | FindPlanet | vpa3.pas:188 | VPA3.cpp | 64 % |
| VPA3 | FindShip | vpa3.pas:218 | VPA3.cpp | 80 % |
| VPA3 | GoTurn | vpa3.pas:259 | VPA3.cpp | 85 % |
| VPA3 | DrawUserCircle | vpa3.pas:288 | VPA3.cpp | 96 % |
| VPA3 | DrawRange | vpa3.pas:319 | VPA3.cpp | 94 % |
| VPA3 | DrawHYPCircles | vpa3.pas:342 | VPA3.cpp | 86 % |
| VPA3 | MoreInfoOnMinefield | vpa3.pas:361 | VPA3.cpp |  |
| VPA3 | AdjustMinefieldUnits | vpa3.pas:446 | VPA3.cpp | 100 % |
| VPA3 | AdjustMinefieldRadius | vpa3.pas:451 | VPA3.cpp | 73 % |
| VPA3 | DrawMineCircleRadius | vpa3.pas:588 | VPA3.cpp | 64 % |
| VPA3 | DrawMineCircle | vpa3.pas:641 | VPA3.cpp | 46 % |
| VPA3 | TimeShift | vpa3.pas:729 | VPA3.cpp | 54 % |
| VPA3 | InputHull | vpa3.pas:760 | VPA3.cpp |  |
| VPA3 | ForgetShip | vpa3.pas:775 | VPA3.cpp | 92 % |
| VPA3 | SetWarp | vpa3.pas:793 | VPA3.cpp | 100 % |
| VPA3 | NuBaseHere | vpa3.pas:822 | VPA3.cpp |  |
| VPA3 | SetFCode | vpa3.pas:832 | VPA3.cpp | 88 % |
| VPA3 | RandAllPCodes | vpa3.pas:899 | VPA3.cpp |  |
| VPA3 | PBPInfo | vpa3.pas:919 | VPA3.cpp | 63 % |
| VPA3 | SetName | vpa3.pas:995 | VPA3.cpp | 72 % |
| VPA3 | NuMissionOK | vpa3.pas:1019 | VPA3.cpp | 81 % |
| VPA3 | ChooseMission.MitOK | vpa3.pas:1076 | VPA3.cpp | 100 % |
| VPA3 | ChooseMission | vpa3.pas:1062 | VPA3.cpp | 100 % |
| VPA3 | GetExpShip | vpa3.pas:1263 | VPA3.cpp |  |
| VPA3 | SetMission | vpa3.pas:1275 | VPA3.cpp | 50 % |
| VPA3 | ChooseEnemy | vpa3.pas:1383 | VPA3.cpp | 100 % |
| VPA3 | SetEnemy | vpa3.pas:1396 | VPA3.cpp | 94 % |
| VPA3 | UnloadShip | vpa3.pas:1418 | VPA3.cpp |  |
| VPA3 | UnloadAllShips | vpa3.pas:1448 | VPA3.cpp |  |
| VPA3 | LoadForBuild.HowMany | vpa3.pas:1468 | VPA3.cpp |  |
| VPA3 | LoadForBuild | vpa3.pas:1464 | VPA3.cpp | 100 % |
| VPA3 | ChgSupplies | vpa3.pas:1560 | VPA3.cpp | 100 % |
| VPA3 | ChgFunds | vpa3.pas:1572 | VPA3.cpp | 100 % |
| VPA3 | SellSupplies | vpa3.pas:1584 | VPA3.cpp | 100 % |
| VPA3 | SoldSupp | vpa3.pas:1590 | VPA3.cpp | 100 % |
| VPA3 | BuildStructures.PutNum | vpa3.pas:1614 | VPA3.cpp | 100 % |
| VPA3 | BuildStructures.BuildStruct | vpa3.pas:1621 | VPA3.cpp | 84 % |
| VPA3 | BuildStructures | vpa3.pas:1604 | VPA3.cpp | 100 % |
| VPA3 | SellSupp | vpa3.pas:1735 | VPA3.cpp |  |
| VPA3 | BuildBase | vpa3.pas:1793 | VPA3.cpp | 18 % |
| VPA3 | CancelBase | vpa3.pas:1818 | VPA3.cpp | 90 % |
| VPA3 | IncreaseBaseDefense.WriteRes | vpa3.pas:1849 | VPA3.cpp | 100 % |
| VPA3 | IncreaseBaseDefense.BuildBDef | vpa3.pas:1857 | VPA3.cpp | 57 % |
| VPA3 | IncreaseBaseDefense | vpa3.pas:1840 | VPA3.cpp | 100 % |
| VPA3 | NuTradeStationNear | vpa3.pas:1946 | VPA3.cpp |  |
| VPA3 | NuOrderOK | vpa3.pas:1972 | VPA3.cpp |  |
| VPA3 | BaseOrdText | vpa3.pas:1993 | VPA3.cpp |  |
| VPA3 | BaseOrdHelp | vpa3.pas:2029 | VPA3.cpp |  |
| VPA3 | SetBaseOrder | vpa3.pas:2075 | VPA3.cpp | 68 % |
| VPA3 | TFBuilt | vpa3.pas:2146 | VPA3.cpp | 100 % |
| VPA3 | BuyTF.WriteBTFs | vpa3.pas:2173 | VPA3.cpp | 92 % |
| VPA3 | BuyTF.BuyIt | vpa3.pas:2185 | VPA3.cpp |  |
| VPA3 | BuyTF | vpa3.pas:2162 | VPA3.cpp | 100 % |
| VPA3 | BuyShipTF | vpa3.pas:2299 | VPA3.cpp | 21 % |
| VPA3 | BuyBaseTF | vpa3.pas:2336 | VPA3.cpp | 92 % |
| VPA3 | Min20 | vpa3.pas:2363 | VPA3.cpp |  |
| VPA3 | Shipment.PutNum | vpa3.pas:2387 | VPA3.cpp | 100 % |
| VPA3 | Shipment.MoveCargo | vpa3.pas:2395 | VPA3.cpp | 68 % |
| VPA3 | Shipment | vpa3.pas:2379 | VPA3.cpp | 100 % |
| VPA3 | TransferCargo.PrepareShipTransfer | vpa3.pas:2579 | VPA3.cpp | 89 % |
| VPA3 | TransferCargo.TransferShipCargo | vpa3.pas:2595 | VPA3.cpp | 94 % |
| VPA3 | TransferCargo.Min20 | vpa3.pas:2615 | VPA3.cpp | 100 % |
| VPA3 | TransferCargo.EnableTF | vpa3.pas:2620 | VPA3.cpp | 100 % |
| VPA3 | TransferCargo | vpa3.pas:2558 | VPA3.cpp | 100 % |
| VPA3 | UpgradeBaseTech.WriteIt | vpa3.pas:2818 | VPA3.cpp | 100 % |
| VPA3 | UpgradeBaseTech.UpgradeTech | vpa3.pas:2826 | VPA3.cpp | 28 % |
| VPA3 | UpgradeBaseTech | vpa3.pas:2806 | VPA3.cpp | 100 % |
| VPA3 | FixOrRecycleShip | vpa3.pas:2927 | VPA3.cpp | 87 % |
| VPA3 | FixOrRecycle | vpa3.pas:2941 | VPA3.cpp | 92 % |
| VPA3 | BuildClone | vpa3.pas:2956 | VPA3.cpp |  |
| VPA3 | SameOwner | vpa3.pas:2968 | VPA3.cpp | 80 % |
| VPA3 | NextPlanet | vpa3.pas:2976 | VPA3.cpp | 95 % |
| VPA3 | NextBase | vpa3.pas:2995 | VPA3.cpp |  |
| VPA3 | NextShip | vpa3.pas:3014 | VPA3.cpp | 88 % |
| VPA3 | NextActivePlanet | vpa3.pas:3031 | VPA3.cpp |  |
| VPA3 | NextActiveBase | vpa3.pas:3051 | VPA3.cpp |  |
| VPA3 | NextActiveShip | vpa3.pas:3072 | VPA3.cpp |  |
| VPA3 | SwitchActive | vpa3.pas:3090 | VPA3.cpp |  |
| VPA3 | NextMines | vpa3.pas:3100 | VPA3.cpp | 86 % |
| VPA3 | NextIon | vpa3.pas:3120 | VPA3.cpp | 82 % |
| VPA3 | NextWorm | vpa3.pas:3137 | VPA3.cpp |  |
| VPA3 | NextUFO | vpa3.pas:3154 | VPA3.cpp |  |
| VPA3 | ChangePassword | vpa3.pas:3171 | VPA3.cpp | 61 % |
| VPA3 | ResetShipsInWarp | vpa3.pas:3225 | VPA3.cpp |  |
| VPA3 | OKShip | vpa3.pas:3264 | VPA3.cpp | 100 % |
| VPA3 | DrawWarpCircles.DrawWarpCircle | vpa3.pas:3353 | VPA3.cpp |  |
| VPA3 | DrawWarpCircles.DrawWarpShip | vpa3.pas:3378 | VPA3.cpp |  |
| VPA3 | DrawWarpCircles.DrawWarpPlanet | vpa3.pas:3390 | VPA3.cpp |  |
| VPA3 | DrawWarpCircles | vpa3.pas:3351 | VPA3.cpp | 100 % |
| VPA3 | DrawWarpCirclesSelect | vpa3.pas:3428 | VPA3.cpp | 91 % |
| VPA3 | PlanetYnfoSelect | vpa3.pas:3487 | VPA3.cpp | 86 % |
| VPA3 | DrawPlanetYnfos.DrawYnfoCircle | vpa3.pas:3540 | VPA3.cpp |  |
| VPA3 | DrawPlanetYnfos.DrawYnfoPlanet | vpa3.pas:3551 | VPA3.cpp |  |
| VPA3 | DrawPlanetYnfos | vpa3.pas:3538 | VPA3.cpp | 100 % |
| ExtFeat | TestSound | extfeat.pas:254 | ExtFeat.cpp |  |
| ExtFeat | TestChar | extfeat.pas:265 | ExtFeat.cpp |  |
| ExtFeat | CheckClone | extfeat.pas:273 | ExtFeat.cpp | 82 % |
| ExtFeat | DrawCredits | extfeat.pas:297 | ExtFeat.cpp | 100 % |
| ExtFeat | InitWarning | extfeat.pas:305 | ExtFeat.cpp |  |
| ExtFeat | CGExtCHappyChange | extfeat.pas:316 | ExtFeat.cpp | 100 % |
| ExtFeat | TRound | extfeat.pas:337 | ExtFeat.cpp | 50 % |
| ExtFeat | DecayMineUnits | extfeat.pas:352 | ExtFeat.cpp | 100 % |
| ExtFeat | AgedMineUnits | extfeat.pas:366 | ExtFeat.cpp | 91 % |
| ExtFeat | MineRadius | extfeat.pas:379 | ExtFeat.cpp | 100 % |
| ExtFeat | CGExtNHappyChange | extfeat.pas:394 | ExtFeat.cpp | 100 % |
| ExtFeat | ExtFeatPlanetIncome | extfeat.pas:415 | ExtFeat.cpp | 76 % |
| ExtFeat | DrawCheckMark | extfeat.pas:464 | ExtFeat.cpp | 100 % |
| ExtFeat | DrawCommonItem | extfeat.pas:474 | ExtFeat.cpp | 100 % |
| ExtFeat | DrawPlanetItem | extfeat.pas:482 | ExtFeat.cpp | 91 % |
| ExtFeat | DrawTeleportItem | extfeat.pas:546 | ExtFeat.cpp | 73 % |
| ExtFeat | DrawBaseItem | extfeat.pas:612 | ExtFeat.cpp | 84 % |
| ExtFeat | DrawShipItem | extfeat.pas:660 | ExtFeat.cpp | 87 % |
| ExtFeat | DrawItem | extfeat.pas:698 | ExtFeat.cpp | 100 % |
| ExtFeat | DrawCursor | extfeat.pas:707 | ExtFeat.cpp | 100 % |
| ExtFeat | ClearArea | extfeat.pas:717 | ExtFeat.cpp | 100 % |
| ExtFeat | ItemCount | extfeat.pas:722 | ExtFeat.cpp | 100 % |
| ExtFeat | DrawChoice | extfeat.pas:751 | ExtFeat.cpp | 100 % |
| ExtFeat | DrawItems | extfeat.pas:764 | ExtFeat.cpp | 94 % |
| ExtFeat | ItemAt | extfeat.pas:823 | ExtFeat.cpp | 62 % |
| ExtFeat | SetActList | extfeat.pas:875 | ExtFeat.cpp | 80 % |
| ExtFeat | GetActList | extfeat.pas:889 | ExtFeat.cpp |  |
| ExtFeat | ShowQAOverview | extfeat.pas:901 | ExtFeat.cpp | 40 % |
| ExtFeat | ShowConnections | extfeat.pas:1046 | ExtFeat.cpp | 97 % |
| ExtFeat | DrawConnections | extfeat.pas:1076 | ExtFeat.cpp | 53 % |
| ExtFeat | ResRecClear | extfeat.pas:1150 | ExtFeat.cpp | 100 % |
| ExtFeat | DisposeStats | extfeat.pas:1191 | ExtFeat.cpp | 80 % |
| ExtFeat | GetStat | extfeat.pas:1204 | ExtFeat.cpp | 88 % |
| ExtFeat | GetPrevStat | extfeat.pas:1214 | ExtFeat.cpp | 78 % |
| ExtFeat | GetClosestStat | extfeat.pas:1225 | ExtFeat.cpp |  |
| ExtFeat | AddStat | extfeat.pas:1240 | ExtFeat.cpp | 44 % |
| ExtFeat | SupplyProduction | extfeat.pas:1274 | ExtFeat.cpp | 89 % |
| ExtFeat | NPopulationLimit | extfeat.pas:1292 | ExtFeat.cpp | 100 % |
| ExtFeat | NativeGrowth | extfeat.pas:1315 | ExtFeat.cpp | 100 % |
| ExtFeat | CPopulationLimit | extfeat.pas:1368 | ExtFeat.cpp | 79 % |
| ExtFeat | ColonistGrowth | extfeat.pas:1404 | ExtFeat.cpp | 68 % |
| ExtFeat | CountResources.CalcMining | extfeat.pas:1535 | ExtFeat.cpp | 88 % |
| ExtFeat | CountResources | extfeat.pas:1526 | ExtFeat.cpp | 100 % |
| ExtFeat | InitOwnStatData | extfeat.pas:1615 | ExtFeat.cpp | 85 % |
| ExtFeat | SelectStatData | extfeat.pas:1641 | ExtFeat.cpp |  |
| ExtFeat | SaveStatData | extfeat.pas:1663 | ExtFeat.cpp |  |
| ExtFeat | ClearStatList | extfeat.pas:1680 | ExtFeat.cpp |  |
| ExtFeat | ToggleStatValue | extfeat.pas:1688 | ExtFeat.cpp | 100 % |
| ExtFeat | DrawHistory.GetValue | extfeat.pas:1719 | ExtFeat.cpp |  |
| ExtFeat | DrawHistory.GetValueName | extfeat.pas:1757 | ExtFeat.cpp |  |
| ExtFeat | DrawHistory | extfeat.pas:1704 | ExtFeat.cpp | 100 % |
| ExtFeat | WriteResourceStats.Clr | extfeat.pas:1891 | ExtFeat.cpp |  |
| ExtFeat | WriteResourceStats.DrawFirst | extfeat.pas:1900 | ExtFeat.cpp | 100 % |
| ExtFeat | WriteResourceStats.DrawStatLine | extfeat.pas:1917 | ExtFeat.cpp | 100 % |
| ExtFeat | WriteResourceStats | extfeat.pas:1876 | ExtFeat.cpp | 100 % |
| ExtFeat | CheckSender | extfeat.pas:2143 | ExtFeat.cpp |  |
| ExtFeat | ExtFeatParseData.GetNumber | extfeat.pas:2165 | ExtFeat.cpp |  |
| ExtFeat | ExtFeatParseData | extfeat.pas:2157 | ExtFeat.cpp |  |
| ExtFeat | ChooseReceivers | extfeat.pas:2212 | ExtFeat.cpp |  |
| ExtFeat | ExtFeatTransmitDataEncoded | extfeat.pas:2220 | ExtFeat.cpp |  |
| ExtFeat | ExtFeatTransmitData | extfeat.pas:2258 | ExtFeat.cpp |  |
| ExtFeat | ExtFeatTransmitDataChoose | extfeat.pas:2266 | ExtFeat.cpp |  |
| ExtFeat | TransmitObjectTo | extfeat.pas:2273 | ExtFeat.cpp |  |
| ExtFeat | OpenText | extfeat.pas:2345 | ExtFeat.cpp | 71 % |
| ExtFeat | CloseText | extfeat.pas:2362 | ExtFeat.cpp |  |
| ExtFeat | HandleFile.GetId | extfeat.pas:2378 | ExtFeat.cpp |  |
| ExtFeat | HandleDXCSubscriptions.HandleFile | extfeat.pas:2371 | ExtFeat.cpp | 100 % |
| ExtFeat | HandleDXCSubscriptions | extfeat.pas:2367 | ExtFeat.cpp | 100 % |
| ExtFeat | DisposeBC | extfeat.pas:2443 | ExtFeat.cpp |  |
| ExtFeat | GetLastBCLine | extfeat.pas:2459 | ExtFeat.cpp |  |
| ExtFeat | InitBC | extfeat.pas:2469 | ExtFeat.cpp | 92 % |
| ExtFeat | ReCalcDecay | extfeat.pas:2484 | ExtFeat.cpp | 100 % |
| ExtFeat | ReCalcPlanet | extfeat.pas:2493 | ExtFeat.cpp | 86 % |
| ExtFeat | RecalcBC | extfeat.pas:2531 | ExtFeat.cpp |  |
| ExtFeat | AppendBCLine | extfeat.pas:2575 | ExtFeat.cpp |  |
| ExtFeat | BCChangeOwner | extfeat.pas:2594 | ExtFeat.cpp |  |
| ExtFeat | BCAcceptPln | extfeat.pas:2606 | ExtFeat.cpp | 83 % |
| ExtFeat | BCDump | extfeat.pas:2620 | ExtFeat.cpp |  |
| ExtFeat | BCFile.ClearKeyArea | extfeat.pas:2691 | ExtFeat.cpp |  |
| ExtFeat | BCFile.WriteFName | extfeat.pas:2695 | ExtFeat.cpp |  |
| ExtFeat | BCFile.AskYN | extfeat.pas:2701 | ExtFeat.cpp |  |
| ExtFeat | BCFile | extfeat.pas:2684 | ExtFeat.cpp |  |
| ExtFeat | BCStratToolStructures | extfeat.pas:2756 | ExtFeat.cpp |  |
| ExtFeat | BCStratToolTax | extfeat.pas:2808 | ExtFeat.cpp |  |
| ExtFeat | BCStratBorgGrowthOptimized | extfeat.pas:2844 | ExtFeat.cpp |  |
| ExtFeat | BCStratBorgConstantTax | extfeat.pas:2910 | ExtFeat.cpp |  |
| ExtFeat | BCStratGrowthOptimized | extfeat.pas:2970 | ExtFeat.cpp |  |
| ExtFeat | BCStratConstantTax | extfeat.pas:3041 | ExtFeat.cpp |  |
| ExtFeat | Borgculator.SetOwner | extfeat.pas:3121 | ExtFeat.cpp |  |
| ExtFeat | Borgculator.SetStrategy | extfeat.pas:3154 | ExtFeat.cpp |  |
| ExtFeat | Borgculator.SetPercent | extfeat.pas:3188 | ExtFeat.cpp | 47 % |
| ExtFeat | Borgculator.SetValue | extfeat.pas:3227 | ExtFeat.cpp |  |
| ExtFeat | Borgculator.SetIntValue | extfeat.pas:3273 | ExtFeat.cpp |  |
| ExtFeat | Borgculator.Clr | extfeat.pas:3283 | ExtFeat.cpp | 100 % |
| ExtFeat | Borgculator.DrawFirst | extfeat.pas:3290 | ExtFeat.cpp | 100 % |
| ExtFeat | Borgculator.DrawBCLines | extfeat.pas:3334 | ExtFeat.cpp | 94 % |
| ExtFeat | Borgculator | extfeat.pas:3102 | ExtFeat.cpp | 75 % |
| ExtFeat | ClearNote | extfeat.pas:3515 | ExtFeat.cpp | 86 % |
| ExtFeat | CopyNote | extfeat.pas:3523 | ExtFeat.cpp |  |
| ExtFeat | CreateNote | extfeat.pas:3532 | ExtFeat.cpp | 100 % |
| ExtFeat | GetItemNotesRoot | extfeat.pas:3543 | ExtFeat.cpp | 100 % |
| ExtFeat | DisposeNotes | extfeat.pas:3556 | ExtFeat.cpp |  |
| ExtFeat | GetItemNotes | extfeat.pas:3575 | ExtFeat.cpp | 43 % |
| ExtFeat | GetNote | extfeat.pas:3600 | ExtFeat.cpp | 92 % |
| ExtFeat | SetNote | extfeat.pas:3616 | ExtFeat.cpp |  |
| ExtFeat | SaveNotes | extfeat.pas:3640 | ExtFeat.cpp | 64 % |
| ExtFeat | LoadNotes | extfeat.pas:3679 | ExtFeat.cpp | 32 % |
| ExtFeat | HasNote | extfeat.pas:3721 | ExtFeat.cpp | 64 % |
| ExtFeat | DrawNoteIcon | extfeat.pas:3740 | ExtFeat.cpp |  |
| ExtFeat | DrawNoteScreen | extfeat.pas:3753 | ExtFeat.cpp | 100 % |
| ExtFeat | ClearKeyArea | extfeat.pas:3762 | ExtFeat.cpp | 100 % |
| ExtFeat | ClearNoteArea | extfeat.pas:3767 | ExtFeat.cpp |  |
| ExtFeat | WriteLine | extfeat.pas:3773 | ExtFeat.cpp | 100 % |
| ExtFeat | AskYN | extfeat.pas:3785 | ExtFeat.cpp |  |
| ExtFeat | EditNote.DrawCursor | extfeat.pas:3800 | ExtFeat.cpp |  |
| ExtFeat | EditNote.WrLine | extfeat.pas:3810 | ExtFeat.cpp |  |
| ExtFeat | EditNote.CutLine | extfeat.pas:3814 | ExtFeat.cpp |  |
| ExtFeat | EditNote.DeleteLine | extfeat.pas:3831 | ExtFeat.cpp |  |
| ExtFeat | EditNote | extfeat.pas:3792 | ExtFeat.cpp |  |
| ExtFeat | NoteHeaderPlanet | extfeat.pas:3955 | ExtFeat.cpp | 72 % |
| ExtFeat | NoteHeaderShip | extfeat.pas:4004 | ExtFeat.cpp |  |
| ExtFeat | DrawNote | extfeat.pas:4036 | ExtFeat.cpp | 86 % |
| ExtFeat | ShowNote | extfeat.pas:4067 | ExtFeat.cpp | 49 % |
| ExtFeat | InStorm | extfeat.pas:4151 | ExtFeat.cpp |  |
| ExtFeat | IonFcMove | extfeat.pas:4183 | ExtFeat.cpp | 100 % |
| ExtFeat | IonFcGetCenters | extfeat.pas:4191 | ExtFeat.cpp | 100 % |
| ExtFeat | IonFcDraw | extfeat.pas:4215 | ExtFeat.cpp | 98 % |
| ExtFeat | IonForecastHost | extfeat.pas:4255 | ExtFeat.cpp | 100 % |
| ExtFeat | SetIonStormColors | extfeat.pas:4279 | ExtFeat.cpp | 32 % |
| ExtFeat | EscapeShip.Say | extfeat.pas:4380 | ExtFeat.cpp |  |
| ExtFeat | EscapeShip | extfeat.pas:4372 | ExtFeat.cpp | 100 % |
| ExtFeat | IonFixShip | extfeat.pas:4479 | ExtFeat.cpp | 60 % |
| ExtFeat | IonStormWayPoint.CompensateDrag | extfeat.pas:4528 | ExtFeat.cpp |  |
| ExtFeat | IonStormWayPoint.Drag | extfeat.pas:4534 | ExtFeat.cpp |  |
| ExtFeat | IonStormWayPoint.HandleStorm | extfeat.pas:4540 | ExtFeat.cpp |  |
| ExtFeat | IonStormWayPoint | extfeat.pas:4513 | ExtFeat.cpp | 100 % |
| ExtFeat | CalcShipCosts | extfeat.pas:4679 | ExtFeat.cpp | 100 % |
| ExtFeat | GetScoringMethod | extfeat.pas:4706 | ExtFeat.cpp | 100 % |
| ExtFeat | GetShipScoreEmpty | extfeat.pas:4714 | ExtFeat.cpp | 70 % |
| ExtFeat | GetShipScoreCargo | extfeat.pas:4739 | ExtFeat.cpp | 65 % |
| ExtFeat | GetShipScoreTotal | extfeat.pas:4771 | ExtFeat.cpp | 75 % |
| ExtFeat | GetShipScoreCurrent | extfeat.pas:4791 | ExtFeat.cpp | 65 % |
| ExtFeat | InitFleetReport | extfeat.pas:4828 | ExtFeat.cpp | 100 % |
| ExtFeat | SortFleet | extfeat.pas:4845 | ExtFeat.cpp | 100 % |
| ExtFeat | DrawPic | extfeat.pas:4908 | ExtFeat.cpp | 67 % |
| ExtFeat | ShowFleetReport.DrawFirst | extfeat.pas:4933 | ExtFeat.cpp | 100 % |
| ExtFeat | ShowFleetReport.DrawShipXY | extfeat.pas:4942 | ExtFeat.cpp | 90 % |
| ExtFeat | ShowFleetReport.DrawFleet | extfeat.pas:4981 | ExtFeat.cpp | 80 % |
| ExtFeat | ShowFleetReport | extfeat.pas:4917 | ExtFeat.cpp | 100 % |
| ExtFeat | ResetDummyShip | extfeat.pas:5169 | ExtFeat.cpp | 98 % |
| ExtFeat | InitConnectionData | extfeat.pas:5205 | ExtFeat.cpp | 100 % |
| ExtFeat | DisposeConnectionData | extfeat.pas:5227 | ExtFeat.cpp | 88 % |
| ExtFeat | BuildConnectionData.AddNeighbor | extfeat.pas:5242 | ExtFeat.cpp | 92 % |
| ExtFeat | BuildConnectionData.TimeToTravel | extfeat.pas:5252 | ExtFeat.cpp | 70 % |
| ExtFeat | BuildConnectionData.IsConnected | extfeat.pas:5273 | ExtFeat.cpp | 100 % |
| ExtFeat | BuildConnectionData | extfeat.pas:5238 | ExtFeat.cpp | 100 % |
| ExtFeat | IsNeighbor | extfeat.pas:5335 | ExtFeat.cpp |  |
| ExtFeat | DrawTerritory.DistAbs2Scr | extfeat.pas:5355 | ExtFeat.cpp |  |
| ExtFeat | DrawTerritory.DistScr2Abs | extfeat.pas:5359 | ExtFeat.cpp |  |
| ExtFeat | DrawTerritory.PlanetDist2 | extfeat.pas:5363 | ExtFeat.cpp | 100 % |
| ExtFeat | DrawTerritory.DrawPlanet | extfeat.pas:5368 | ExtFeat.cpp | 97 % |
| ExtFeat | DrawTerritory | extfeat.pas:5347 | ExtFeat.cpp | 100 % |
| ExtFeat | ExtFeatKeyHook | extfeat.pas:5433 | ExtFeat.cpp | 85 % |
| ExtFeat | ExtFeatInfoDisplayHook | extfeat.pas:5501 | ExtFeat.cpp | 54 % |
| ExtFeat | ExtFeatChangeDataHook | extfeat.pas:5554 | ExtFeat.cpp | 23 % |
| ExtFeat | ExtFeatStartVPAHook | extfeat.pas:5564 | ExtFeat.cpp | 100 % |
| ExtFeat | ExtFeatQuitVPAHook | extfeat.pas:5573 | ExtFeat.cpp | 100 % |
| ExtFeat | ExtFeatDrawMapBeginHook | extfeat.pas:5579 | ExtFeat.cpp | 67 % |
| ExtFeat | ExtFeatDrawMapEndHook | extfeat.pas:5601 | ExtFeat.cpp | 100 % |
| ExtFeat | CGExtOpenGraphHook | extfeat.pas:5605 | ExtFeat.cpp |  |
| ExtFeat | ExtFeatSaveAllHook | extfeat.pas:5621 | ExtFeat.cpp | 100 % |
| ExtFeat | ExtFeatReadConfigFileHook.YesNo | extfeat.pas:5638 | ExtFeat.cpp | 100 % |
| ExtFeat | ExtFeatReadConfigFileHook | extfeat.pas:5628 | ExtFeat.cpp | 100 % |
| ExtFeat | VictoryFromMessage | extfeat.pas:5695 | ExtFeat.cpp | 42 % |
| ExtFeat | ExtFeatReadMessagesHook | extfeat.pas:5723 | ExtFeat.cpp | 80 % |
| ExtFeat | ExtFeatReadDataHook | extfeat.pas:5745 | ExtFeat.cpp | 100 % |
| ExtFeat | ExtFeatBuildingWriteCalcHook | extfeat.pas:5750 | ExtFeat.cpp | 100 % |
| ExtFeat | ExtFeatUnpackRSTEndHook | extfeat.pas:5767 | ExtFeat.cpp | 100 % |
| HullHelp | Key | hullhelp.pas:21 | HullHelp.cpp |  |
| HullHelp | HullFnText | hullhelp.pas:118 | HullHelp.cpp |  |
| Building | ViewFull | building.pas:76 | Building.cpp | 100 % |
| Building | ViewSort | building.pas:81 | Building.cpp | 92 % |
| Building | ViewLoad | building.pas:97 | Building.cpp | 100 % |
| Building | ViewRestore | building.pas:110 | Building.cpp | 100 % |
| Building | ViewFind | building.pas:116 | Building.cpp | 71 % |
| Building | UpDownBlink | building.pas:133 | Building.cpp | 100 % |
| Building | RaceShortById | building.pas:150 | Building.cpp | 71 % |
| Building | BaseBuild.UpgradeCost | building.pas:213 | Building.cpp | 100 % |
| Building | BaseBuild.WriteTechs | building.pas:222 | Building.cpp | 100 % |
| Building | BaseBuild.WriteResources | building.pas:235 | Building.cpp | 100 % |
| Building | BaseBuild.FnMarks | building.pas:268 | Building.cpp | 97 % |
| Building | FnHelpKey.Wrapped | building.pas:314 | Building.cpp |  |
| Building | BaseBuild.FnHelpKey | building.pas:310 | Building.cpp | 100 % |
| Building | BaseBuild.DrawShip | building.pas:368 | Building.cpp | 77 % |
| Building | BaseBuild.Draw1Eng | building.pas:491 | Building.cpp | 100 % |
| Building | BaseBuild.DrawClear | building.pas:514 | Building.cpp | 91 % |
| Building | BaseBuild.DrawEng | building.pas:525 | Building.cpp | 100 % |
| Building | BaseBuild.Draw1Beam | building.pas:538 | Building.cpp | 100 % |
| Building | BaseBuild.DrawBeams | building.pas:559 | Building.cpp | 100 % |
| Building | BaseBuild.Draw1Torp | building.pas:574 | Building.cpp | 100 % |
| Building | BaseBuild.DrawTorps | building.pas:595 | Building.cpp | 100 % |
| Building | BaseBuild.WriteHull | building.pas:611 | Building.cpp | 92 % |
| Building | BaseBuild.WriteEng | building.pas:625 | Building.cpp | 100 % |
| Building | BaseBuild.WriteBeam | building.pas:642 | Building.cpp | 100 % |
| Building | BaseBuild.WriteTorp | building.pas:659 | Building.cpp | 100 % |
| Building | BaseBuild.WriteCur | building.pas:676 | Building.cpp | 100 % |
| Building | BaseBuild.WriteAll | building.pas:686 | Building.cpp | 100 % |
| Building | BaseBuild.WriteClone | building.pas:723 | Building.cpp |  |
| Building | BaseBuild.WriteCost | building.pas:736 | Building.cpp | 100 % |
| Building | BaseBuild.ClearBeams | building.pas:760 | Building.cpp | 100 % |
| Building | BaseBuild.ClearTorps | building.pas:765 | Building.cpp | 80 % |
| Building | BaseBuild.GetShip | building.pas:770 | Building.cpp | 83 % |
| Building | BaseBuild.GetBldVal | building.pas:813 | Building.cpp |  |
| Building | BaseBuild.PlsLimitNote | building.pas:839 | Building.cpp | 30 % |
| Building | WriteCalculation.NumStr | building.pas:868 | Building.cpp | 100 % |
| Building | WriteCalculation.WriteCalcStr | building.pas:875 | Building.cpp | 92 % |
| Building | BaseBuild.WriteCalculation | building.pas:858 | Building.cpp | 100 % |
| Building | BaseBuild.WriteBuild | building.pas:1055 | Building.cpp | 95 % |
| Building | BaseBuild.SpendResources | building.pas:1083 | Building.cpp | 95 % |
| Building | BaseBuild.BuildPart | building.pas:1105 | Building.cpp | 63 % |
| Building | BaseBuild.ConfirmBuild | building.pas:1159 | Building.cpp |  |
| Building | BaseBuild.BuildShip | building.pas:1172 | Building.cpp |  |
| Building | BaseBuild.CancelBuild | building.pas:1257 | Building.cpp |  |
| Building | BaseBuild.DrawHdr | building.pas:1298 | Building.cpp | 67 % |
| Building | BaseBuild.DrawFirst | building.pas:1323 | Building.cpp | 78 % |
| Building | BaseBuild.HSee | building.pas:1378 | Building.cpp |  |
| Building | BaseBuild.ShowAllHullfuncs | building.pas:1394 | Building.cpp |  |
| Building | BaseBuild.ViewMove | building.pas:1410 | Building.cpp |  |
| Building | BaseBuild.HdrKey | building.pas:1429 | Building.cpp | 31 % |
| Building | BaseBuild | building.pas:158 | Building.cpp | 100 % |
| Building | PretendBase | building.pas:1644 | Building.cpp |  |
| Building | PretendBuild.RaceLine | building.pas:1671 | Building.cpp |  |
| Building | PretendBuild.ChooseOneRace | building.pas:1689 | Building.cpp |  |
| Building | PretendBuild | building.pas:1649 | Building.cpp | 100 % |
| Building | RunHost._UnderTow | building.pas:2046 | Building.cpp |  |
| Building | RunHost._StdTowPtr | building.pas:2060 | Building.cpp | 100 % |
| Building | RunHost | building.pas:1884 | Building.cpp | 100 % |
| Building | PretendHost | building.pas:3196 | Building.cpp | 95 % |
| Building | showPlanetorNot | building.pas:3301 | Building.cpp | 80 % |
| Building | ShowForecast | building.pas:3328 | Building.cpp | 100 % |
| Building | ShowPlanetNextTurn | building.pas:3333 | Building.cpp | 100 % |
| Building | GetPillage | building.pas:3338 | Building.cpp | 100 % |
| Building | FcastStr | building.pas:3345 | Building.cpp |  |
| Building | PretendHostAnywhere | building.pas:3350 | Building.cpp | 69 % |
| Building | ShowShips.DrawMark | building.pas:3714 | Building.cpp |  |
| Building | ShowShips.MarkOffsetY | building.pas:3745 | Building.cpp |  |
| Building | ShowShips.ShipIsHere2 | building.pas:3753 | Building.cpp | 100 % |
| Building | ShowShips.UnderTow | building.pas:3759 | Building.cpp |  |
| Building | ShowShips.GoToShipXYSorted | building.pas:3773 | Building.cpp | 100 % |
| Building | ShowShips | building.pas:3700 | Building.cpp | 100 % |
| Building | ShowShipsNextTurn | building.pas:4000 | Building.cpp | 68 % |
| Building | MineSim.MineSimDecay | building.pas:4140 | Building.cpp | 100 % |
| Building | MineSim | building.pas:4120 | Building.cpp | 100 % |
| Building | ShowMinesim | building.pas:4501 | Building.cpp | 92 % |
| VCS | InitVCR | vcs.pas:51 | VCS.cpp | 58 % |
| VCS | CombatSimulation.InitVCS | vcs.pas:106 | VCS.cpp | 100 % |
| VCS | CombatSimulation.PhOn | vcs.pas:174 | VCS.cpp | 100 % |
| VCS | CombatSimulation.PhRound | vcs.pas:179 | VCS.cpp | 83 % |
| VCS | PhPl.RC0 | vcs.pas:186 | VCS.cpp | 83 % |
| VCS | CombatSimulation.PhPl | vcs.pas:184 | VCS.cpp | 100 % |
| VCS | CombatSimulation.PhLvlOn | vcs.pas:196 | VCS.cpp | 100 % |
| VCS | CombatSimulation.PhLvl | vcs.pas:201 | VCS.cpp | 83 % |
| VCS | CombatSimulation.PhEMod | vcs.pas:206 | VCS.cpp | 83 % |
| VCS | CombatSimulation.PhESB | vcs.pas:211 | VCS.cpp | 88 % |
| VCS | CombatSimulation.PhDamTech | vcs.pas:219 | VCS.cpp | 80 % |
| VCS | CombatSimulation.PhPlnTorpType | vcs.pas:228 | VCS.cpp |  |
| VCS | CombatSimulation.PhUnits | vcs.pas:241 | VCS.cpp | 74 % |
| VCS | CombatSimulation.PhAfterFight | vcs.pas:324 | VCS.cpp | 89 % |
| VCS | CombatSimulation.PhPlanetResult | vcs.pas:336 | VCS.cpp |  |
| VCS | CombatSimulation.PhWritePlanet | vcs.pas:351 | VCS.cpp | 92 % |
| VCS | CombatSimulation.PhDrawExtra | vcs.pas:363 | VCS.cpp | 77 % |
| VCS | CombatSimulation.PhDrawPln | vcs.pas:382 | VCS.cpp | 64 % |
| VCS | CombatSimulation.PhShipId | vcs.pas:398 | VCS.cpp |  |
| VCS | CombatSimulation.PhBaseId | vcs.pas:405 | VCS.cpp | 82 % |
| VCS | CombatSimulation.PhFromBase | vcs.pas:414 | VCS.cpp | 91 % |
| VCS | CombatSimulation.WriteAtt | vcs.pas:426 | VCS.cpp | 81 % |
| VCS | CombatSimulation.ClearResult | vcs.pas:490 | VCS.cpp | 100 % |
| VCS | CombatSimulation.ClearStats | vcs.pas:500 | VCS.cpp | 100 % |
| VCS | CombatSimulation.WriteResult | vcs.pas:505 | VCS.cpp | 98 % |
| VCS | CombatSimulation.LoadPicture | vcs.pas:564 | VCS.cpp | 100 % |
| VCS | CombatSimulation.DrawPicture | vcs.pas:574 | VCS.cpp | 67 % |
| VCS | CombatSimulation.FillShip | vcs.pas:585 | VCS.cpp | 94 % |
| VCS | CombatSimulation.NuShieldMax | vcs.pas:621 | VCS.cpp | 88 % |
| VCS | CombatSimulation.DrawPln | vcs.pas:629 | VCS.cpp | 93 % |
| VCS | CombatSimulation.DrawShip | vcs.pas:662 | VCS.cpp | 94 % |
| VCS | CombatSimulation.GetResult | vcs.pas:724 | VCS.cpp | 44 % |
| VCS | ModShip.EnterRace | vcs.pas:764 | VCS.cpp |  |
| VCS | CombatSimulation.ModShip | vcs.pas:762 | VCS.cpp | 100 % |
| VCS | CombatSimulation.PhModPln | vcs.pas:962 | VCS.cpp |  |
| VCS | CombatSimulation.ModPln | vcs.pas:986 | VCS.cpp |  |
| VCS | CombatSimulation.AcceptShip | vcs.pas:1114 | VCS.cpp | 90 % |
| VCS | CombatSimulation.AcceptPln | vcs.pas:1143 | VCS.cpp | 68 % |
| VCS | NuRules.Frigate | vcs.pas:1193 | VCS.cpp |  |
| VCS | NuRules.Note | vcs.pas:1202 | VCS.cpp |  |
| VCS | CombatSimulation.NuRules | vcs.pas:1190 | VCS.cpp | 100 % |
| VCS | CombatSimulation.WriteNuNote | vcs.pas:1288 | VCS.cpp | 67 % |
| VCS | CombatSimulation.PvcrOn | vcs.pas:1300 | VCS.cpp | 100 % |
| VCS | CombatSimulation.PvcrCaps | vcs.pas:1304 | VCS.cpp | 75 % |
| VCS | CombatSimulation.PvcrFight | vcs.pas:1310 | VCS.cpp | 100 % |
| VCS | CombatSimulation.StartCombat | vcs.pas:1317 | VCS.cpp | 90 % |
| VCS | DoSimFights.FromShip | vcs.pas:1445 | VCS.cpp |  |
| VCS | DoSimFights.FromPlanet | vcs.pas:1481 | VCS.cpp |  |
| VCS | CombatSimulation.DoSimFights | vcs.pas:1438 | VCS.cpp |  |
| VCS | FindWorstCase.CountStats | vcs.pas:1623 | VCS.cpp | 86 % |
| VCS | FindWorstCase.WriteStats | vcs.pas:1631 | VCS.cpp | 70 % |
| VCS | FindWorstCase.UpdateExtrema | vcs.pas:1651 | VCS.cpp | 100 % |
| VCS | CombatSimulation.FindWorstCase | vcs.pas:1611 | VCS.cpp | 100 % |
| VCS | ManyFights.F1 | vcs.pas:1713 | VCS.cpp | 100 % |
| VCS | CombatSimulation.ManyFights | vcs.pas:1706 | VCS.cpp | 100 % |
| VCS | CombatSimulation.CombatSimulator | vcs.pas:1778 | VCS.cpp | 55 % |
| VCS | CombatSimulation | vcs.pas:93 | VCS.cpp | 100 % |
| VCS | SimLossPct | vcs.pas:1949 | VCS.cpp |  |
| Simul | Log | simul.pas:85 | Simul.cpp | 100 % |
| Simul | IIFS | simul.pas:90 | Simul.cpp |  |
| Simul | SameFC | simul.pas:95 | Simul.cpp |  |
| Simul | ShipName | simul.pas:100 | Simul.cpp |  |
| Simul | PlName | simul.pas:111 | Simul.cpp | 100 % |
| Simul | SimFileName | simul.pas:122 | Simul.cpp | 100 % |
| Simul | FileThere | simul.pas:130 | Simul.cpp | 100 % |
| Simul | PlanetAt | simul.pas:144 | Simul.cpp | 100 % |
| Simul | WellPlanet | simul.pas:154 | Simul.cpp | 80 % |
| Simul | MyRaceRow | simul.pas:165 | Simul.cpp | 83 % |
| Simul | CopyTD | simul.pas:173 | Simul.cpp | 86 % |
| Simul | FreeTD | simul.pas:223 | Simul.cpp |  |
| Simul | FreeRisk | simul.pas:250 | Simul.cpp |  |
| Simul | HashTD.Add | simul.pas:260 | Simul.cpp | 100 % |
| Simul | HashTD | simul.pas:257 | Simul.cpp | 100 % |
| Simul | WrPtrs | simul.pas:281 | Simul.cpp | 100 % |
| Simul | RdPtrs | simul.pas:297 | Simul.cpp |  |
| Simul | WrTD | simul.pas:317 | Simul.cpp | 100 % |
| Simul | RdBasesOld | simul.pas:336 | Simul.cpp |  |
| Simul | RdTD | simul.pas:359 | Simul.cpp |  |
| Simul | TakeRealExtras | simul.pas:385 | Simul.cpp |  |
| Simul | SaveDB | simul.pas:417 | Simul.cpp | 96 % |
| Simul | LoadDB | simul.pas:447 | Simul.cpp |  |
| Simul | SaveGlob | simul.pas:517 | Simul.cpp | 100 % |
| Simul | RestGlob | simul.pas:524 | Simul.cpp | 100 % |
| Simul | UseData | simul.pas:533 | Simul.cpp | 100 % |
| Simul | RandFC | simul.pas:543 | Simul.cpp | 100 % |
| Simul | MoveBy | simul.pas:551 | Simul.cpp | 100 % |
| Simul | NuPlanetImmune | simul.pas:562 | Simul.cpp |  |
| Simul | RateFights | simul.pas:574 | Simul.cpp | 74 % |
| Simul | LayMines | simul.pas:614 | Simul.cpp | 34 % |
| Simul | BaseOrders | simul.pas:666 | Simul.cpp | 54 % |
| Simul | BuildShips | simul.pas:707 | Simul.cpp | 96 % |
| Simul | ForeignHeld | simul.pas:760 | Simul.cpp | 64 % |
| Simul | HostStep.OwnInt | simul.pas:801 | Simul.cpp | 93 % |
| Simul | HostStep.Fill | simul.pas:811 | Simul.cpp | 100 % |
| Simul | HostStep | simul.pas:782 | Simul.cpp | 100 % |
| Simul | Pay | simul.pas:1126 | Simul.cpp |  |
| Simul | ShipOrdersDiffer | simul.pas:1136 | Simul.cpp |  |
| Simul | PlanOrdersDiffer | simul.pas:1154 | Simul.cpp |  |
| Simul | ShipF | simul.pas:1168 | Simul.cpp |  |
| Simul | ShipAll | simul.pas:1182 | Simul.cpp |  |
| Simul | ShipAdd | simul.pas:1195 | Simul.cpp |  |
| Simul | PlanF | simul.pas:1208 | Simul.cpp |  |
| Simul | PlanAdd | simul.pas:1221 | Simul.cpp |  |
| Simul | FreeRoom | simul.pas:1237 | Simul.cpp |  |
| Simul | Touch | simul.pas:1247 | Simul.cpp |  |
| Simul | ApplyOrders.SOk | simul.pas:1268 | Simul.cpp |  |
| Simul | ApplyOrders.POk | simul.pas:1272 | Simul.cpp |  |
| Simul | ApplyOrders.Partner | simul.pas:1276 | Simul.cpp |  |
| Simul | ApplyOrders | simul.pas:1254 | Simul.cpp |  |
| Simul | SetDis | simul.pas:1657 | Simul.cpp | 93 % |
| Simul | SimBDis | simul.pas:1698 | Simul.cpp |  |
| Simul | Compute | simul.pas:1708 | Simul.cpp | 72 % |
| Simul | Ensure | simul.pas:1729 | Simul.cpp | 79 % |
| Simul | NoteEdits | simul.pas:1747 | Simul.cpp | 62 % |
| Simul | LeaveData | simul.pas:1758 | Simul.cpp | 94 % |
| Simul | SaveSim | simul.pas:1775 | Simul.cpp | 75 % |
| Simul | SimLeaveNow | simul.pas:1781 | Simul.cpp | 80 % |
| Simul | SimSaveNow | simul.pas:1789 | Simul.cpp | 79 % |
| Simul | Redraw | simul.pas:1806 | Simul.cpp | 100 % |
| Simul | Show | simul.pas:1815 | Simul.cpp | 100 % |
| Simul | SimDrawMap | simul.pas:1827 | Simul.cpp | 78 % |
| Simul | Busy | simul.pas:1847 | Simul.cpp | 100 % |
| Simul | SimKey | simul.pas:1855 | Simul.cpp | 54 % |
| Simul | AddRow | simul.pas:1932 | Simul.cpp |  |
| Simul | Sgn | simul.pas:1940 | Simul.cpp |  |
| Simul | BuildRows | simul.pas:1945 | Simul.cpp |  |
| Simul | BuildChanges.Add | simul.pas:2031 | Simul.cpp |  |
| Simul | BuildChanges | simul.pas:2023 | Simul.cpp |  |
| Simul | DoTakeover | simul.pas:2114 | Simul.cpp |  |
| Simul | SimComparePage.KeyHelp | simul.pas:2143 | Simul.cpp |  |
| Simul | SimComparePage.Draw | simul.pas:2150 | Simul.cpp |  |
| Simul | SimComparePage.ShowLog | simul.pas:2227 | Simul.cpp |  |
| Simul | SimComparePage | simul.pas:2133 | Simul.cpp | 100 % |
| Simul | DrawStartHint | simul.pas:2318 | Simul.cpp | 38 % |
| Simul | GameOverScreen.Pad | simul.pas:2339 | Simul.cpp |  |
| Simul | GameOverScreen.Win | simul.pas:2342 | Simul.cpp |  |
| Simul | GameOverScreen.LPad | simul.pas:2347 | Simul.cpp |  |
| Simul | GameOverScreen | simul.pas:2331 | Simul.cpp | 100 % |
| Simul | SimStart | simul.pas:2461 | Simul.cpp | 47 % |
| Plansim | myRND | plansim.pas:75 | Plansim.cpp | 100 % |
| Plansim | max | plansim.pas:80 | Plansim.cpp | 100 % |
| Plansim | min | plansim.pas:85 | Plansim.cpp | 100 % |
| Plansim | maxL | plansim.pas:91 | Plansim.cpp | 100 % |
| Plansim | minL | plansim.pas:96 | Plansim.cpp | 100 % |
| Plansim | MaxMonPlanet | plansim.pas:102 | Plansim.cpp | 88 % |
| Plansim | MaxFonPlanet | plansim.pas:109 | Plansim.cpp | 83 % |
| Plansim | MaxDPonPlanet | plansim.pas:115 | Plansim.cpp | 83 % |
| Plansim | MineMinerals | plansim.pas:121 | Plansim.cpp | 78 % |
| Plansim | SuppliesProduction | plansim.pas:157 | Plansim.cpp | 90 % |
| Plansim | PILL | plansim.pas:171 | Plansim.cpp |  |
| Plansim | ClansIncome | plansim.pas:195 | Plansim.cpp | 100 % |
| Plansim | NativesIncome | plansim.pas:206 | Plansim.cpp | 77 % |
| Plansim | MaxNATonPlanet | plansim.pas:220 | Plansim.cpp | 83 % |
| Plansim | NATgrowth | plansim.pas:228 | Plansim.cpp | 84 % |
| Plansim | NATclimatedeaths | plansim.pas:250 | Plansim.cpp | 71 % |
| Plansim | BaseMaxCOLonPlanet | plansim.pas:279 | Plansim.cpp | 60 % |
| Plansim | MaxCOLonPlanet | plansim.pas:313 | Plansim.cpp | 83 % |
| Plansim | COLgrowth | plansim.pas:331 | Plansim.cpp | 75 % |
| Plansim | COLclimatedeaths | plansim.pas:370 | Plansim.cpp | 89 % |
| Plansim | CHappyChange | plansim.pas:402 | Plansim.cpp | 85 % |
| Plansim | NHappyChange | plansim.pas:425 | Plansim.cpp | 83 % |
| Plansim | NativesAssimilation | plansim.pas:449 | Plansim.cpp | 88 % |
| Plansim | COLdeathsAmorphous | plansim.pas:461 | Plansim.cpp | 50 % |
| Plansim | COLdeathsfighting | plansim.pas:474 | Plansim.cpp | 91 % |
| Plansim | NATdeathsfighting | plansim.pas:492 | Plansim.cpp | 100 % |
| Plansim | OverpopulationSupplLoss | plansim.pas:512 | Plansim.cpp | 92 % |
| Plansim | DoNextTurn | plansim.pas:529 | Plansim.cpp | 69 % |
| Plansim | CopyToMyPlanet | plansim.pas:637 | Plansim.cpp | 100 % |
| Plansim | NStrD | plansim.pas:673 | Plansim.cpp | 100 % |
| Plansim | DrawPlanet.WriteTaxes | plansim.pas:685 | Plansim.cpp | 100 % |
| Plansim | DrawPlanet.MaxPlanetStruct | plansim.pas:692 | Plansim.cpp | 90 % |
| Plansim | DrawPlanet | plansim.pas:678 | Plansim.cpp | 100 % |
| Plansim | PlanSimDo.calc | plansim.pas:811 | Plansim.cpp | 35 % |
| Plansim | PlanSimDo.DrawShortCuts | plansim.pas:835 | Plansim.cpp | 98 % |
| Plansim | PlanSimDo.DrawHistory | plansim.pas:893 | Plansim.cpp | 96 % |
| Plansim | PlanSimDo.ShowForecast | plansim.pas:1046 | Plansim.cpp | 95 % |
| Plansim | PlanSimDo.DrawFirst | plansim.pas:1130 | Plansim.cpp | 100 % |
| Plansim | PlanSimDo.ChooseNatRace | plansim.pas:1148 | Plansim.cpp |  |
| Plansim | PlanSimDo.ChooseNatGov | plansim.pas:1166 | Plansim.cpp |  |
| Plansim | PlanSimDo.ChooseRace | plansim.pas:1183 | Plansim.cpp |  |
| Plansim | PlanSimDo.ChooseNumber | plansim.pas:1201 | Plansim.cpp |  |
| Plansim | PlanSimDo | plansim.pas:797 | Plansim.cpp | 100 % |
| VPA2 | DrawDistLine | vpa2.pas:122 | VPA2.cpp | 100 % |
| VPA2 | DrawDistLock | vpa2.pas:141 | VPA2.cpp | 100 % |
| VPA2 | DrawWLine.DrawLine | vpa2.pas:152 | VPA2.cpp | 100 % |
| VPA2 | DrawWLine | vpa2.pas:151 | VPA2.cpp | 100 % |
| VPA2 | DrawCircle | vpa2.pas:183 | VPA2.cpp | 90 % |
| VPA2 | DrawWCircle | vpa2.pas:193 | VPA2.cpp | 93 % |
| VPA2 | NuWebLevel | vpa2.pas:213 | VPA2.cpp |  |
| VPA2 | NuWebImmune | vpa2.pas:220 | VPA2.cpp |  |
| VPA2 | NuSapphire | vpa2.pas:231 | VPA2.cpp |  |
| VPA2 | NuWebFree | vpa2.pas:237 | VPA2.cpp |  |
| VPA2 | NuNoDrain | vpa2.pas:249 | VPA2.cpp |  |
| VPA2 | NuWebNoFC | vpa2.pas:267 | VPA2.cpp | 100 % |
| VPA2 | WebUsable | vpa2.pas:286 | VPA2.cpp |  |
| VPA2 | WebTurns | vpa2.pas:297 | VPA2.cpp |  |
| VPA2 | WebUnitsAfter | vpa2.pas:312 | VPA2.cpp |  |
| VPA2 | OnWebRing | vpa2.pas:318 | VPA2.cpp |  |
| VPA2 | WebNear | vpa2.pas:330 | VPA2.cpp |  |
| VPA2 | FieldR | vpa2.pas:353 | VPA2.cpp |  |
| VPA2 | SweepSpot | vpa2.pas:364 | VPA2.cpp |  |
| VPA2 | FieldFoe | vpa2.pas:374 | VPA2.cpp |  |
| VPA2 | FieldIsWeb | vpa2.pas:386 | VPA2.cpp |  |
| VPA2 | FieldRange | vpa2.pas:393 | VPA2.cpp |  |
| VPA2 | FieldName | vpa2.pas:398 | VPA2.cpp |  |
| VPA2 | CalcOwnSweep | vpa2.pas:411 | VPA2.cpp |  |
| VPA2 | FieldRunR | vpa2.pas:439 | VPA2.cpp |  |
| VPA2 | CourseFieldX | vpa2.pas:456 | VPA2.cpp |  |
| VPA2 | CourseField | vpa2.pas:482 | VPA2.cpp |  |
| VPA2 | ShortInside | vpa2.pas:490 | VPA2.cpp |  |
| VPA2 | StartField | vpa2.pas:523 | VPA2.cpp |  |
| VPA2 | AlsoSwept | vpa2.pas:535 | VPA2.cpp |  |
| VPA2 | FieldPoints | vpa2.pas:559 | VPA2.cpp |  |
| VPA2 | PanClear | vpa2.pas:632 | VPA2.cpp |  |
| VPA2 | PanLine | vpa2.pas:638 | VPA2.cpp |  |
| VPA2 | PanCoord | vpa2.pas:656 | VPA2.cpp |  |
| VPA2 | SweepUnits | vpa2.pas:667 | VPA2.cpp |  |
| VPA2 | WebChoose | vpa2.pas:687 | VPA2.cpp |  |
| VPA2 | FieldAt | vpa2.pas:826 | VPA2.cpp |  |
| VPA2 | InterdictTable | vpa2.pas:850 | VPA2.cpp |  |
| VPA2 | WebAltE.Say | vpa2.pas:905 | VPA2.cpp |  |
| VPA2 | WebAltE | vpa2.pas:900 | VPA2.cpp | 100 % |
| VPA2 | DrawWebSweetSpots | vpa2.pas:971 | VPA2.cpp |  |
| VPA2 | DashDotCircle | vpa2.pas:996 | VPA2.cpp | 93 % |
| VPA2 | DashDotWCircle | vpa2.pas:1020 | VPA2.cpp | 86 % |
| VPA2 | DrawXCircle | vpa2.pas:1034 | VPA2.cpp |  |
| VPA2 | DrawWXCircle | vpa2.pas:1059 | VPA2.cpp |  |
| VPA2 | HatchCircle | vpa2.pas:1073 | VPA2.cpp | 100 % |
| VPA2 | HatchWCircle | vpa2.pas:1090 | VPA2.cpp | 43 % |
| VPA2 | DrawFlyPath | vpa2.pas:1104 | VPA2.cpp | 42 % |
| VPA2 | DrawPath.NearBy | vpa2.pas:1261 | VPA2.cpp | 100 % |
| VPA2 | DrawPath | vpa2.pas:1251 | VPA2.cpp | 100 % |
| VPA2 | DrawShipRange | vpa2.pas:1342 | VPA2.cpp | 100 % |
| VPA2 | MarkOffsetX | vpa2.pas:1383 | VPA2.cpp | 100 % |
| VPA2 | MarkOffsetY | vpa2.pas:1391 | VPA2.cpp | 100 % |
| VPA2 | DrawMark | vpa2.pas:1402 | VPA2.cpp | 100 % |
| VPA2 | NuAddDebris | vpa2.pas:1525 | VPA2.cpp | 83 % |
| VPA2 | SecLabLoad | vpa2.pas:1574 | VPA2.cpp |  |
| VPA2 | SecLabSave | vpa2.pas:1614 | VPA2.cpp |  |
| VPA2 | SecAT2 | vpa2.pas:1635 | VPA2.cpp |  |
| VPA2 | MaxR | vpa2.pas:1644 | VPA2.cpp |  |
| VPA2 | SecRaceText | vpa2.pas:1650 | VPA2.cpp |  |
| VPA2 | SecRaceId | vpa2.pas:1664 | VPA2.cpp |  |
| VPA2 | SecCompute | vpa2.pas:1677 | VPA2.cpp |  |
| VPA2 | SecOwners | vpa2.pas:1780 | VPA2.cpp |  |
| VPA2 | SecMarkRace | vpa2.pas:1820 | VPA2.cpp |  |
| VPA2 | HullShort | vpa2.pas:1844 | VPA2.cpp |  |
| VPA2 | SecEvidence | vpa2.pas:1860 | VPA2.cpp |  |
| VPA2 | SecEvText | vpa2.pas:1930 | VPA2.cpp |  |
| VPA2 | DrawSectors.SC | vpa2.pas:1956 | VPA2.cpp |  |
| VPA2 | DrawSectors | vpa2.pas:1946 | VPA2.cpp |  |
| VPA2 | SecAtPoint | vpa2.pas:2134 | VPA2.cpp |  |
| VPA2 | SecAtLabel | vpa2.pas:2151 | VPA2.cpp |  |
| VPA2 | SecName | vpa2.pas:2161 | VPA2.cpp |  |
| VPA2 | SecPanel | vpa2.pas:2169 | VPA2.cpp |  |
| VPA2 | SecHover | vpa2.pas:2216 | VPA2.cpp | 37 % |
| VPA2 | SecCtrlJ | vpa2.pas:2237 | VPA2.cpp |  |
| VPA2 | SecCtrlH | vpa2.pas:2248 | VPA2.cpp |  |
| VPA2 | SecUnderPtr | vpa2.pas:2260 | VPA2.cpp |  |
| VPA2 | SecCentre | vpa2.pas:2283 | VPA2.cpp |  |
| VPA2 | SecDrawCircle | vpa2.pas:2290 | VPA2.cpp |  |
| VPA2 | SecEditRad | vpa2.pas:2303 | VPA2.cpp |  |
| VPA2 | SecCircle | vpa2.pas:2321 | VPA2.cpp |  |
| VPA2 | SecChooseHW.Build | vpa2.pas:2347 | VPA2.cpp |  |
| VPA2 | SecChooseHW | vpa2.pas:2339 | VPA2.cpp |  |
| VPA2 | SecLabel | vpa2.pas:2465 | VPA2.cpp |  |
| VPA2 | DrawStellar.SC | vpa2.pas:2503 | VPA2.cpp | 80 % |
| VPA2 | DrawStellar | vpa2.pas:2501 | VPA2.cpp | 100 % |
| VPA2 | StellarRadiation | vpa2.pas:2578 | VPA2.cpp | 64 % |
| VPA2 | WormCheck | vpa2.pas:2647 | VPA2.cpp | 52 % |
| VPA2 | StellarWarning | vpa2.pas:2666 | VPA2.cpp | 50 % |
| VPA2 | StellarNoMines | vpa2.pas:2680 | VPA2.cpp |  |
| VPA2 | StellarWarning0 | vpa2.pas:2688 | VPA2.cpp | 52 % |
| VPA2 | StellarFatal | vpa2.pas:2842 | VPA2.cpp |  |
| VPA2 | NuAddWorms.Put | vpa2.pas:2854 | VPA2.cpp | 100 % |
| VPA2 | NuAddWorms | vpa2.pas:2852 | VPA2.cpp | 100 % |
| VPA2 | DrawMap | vpa2.pas:2880 | VPA2.cpp | 100 % |
| VPA2 | DrawMap0 | vpa2.pas:2888 | VPA2.cpp | 66 % |
| VPA2 | LockDistTarget | vpa2.pas:3362 | VPA2.cpp | 77 % |
| VPA2 | CenterMap | vpa2.pas:3585 | VPA2.cpp | 92 % |
| VPA2 | SimHint | vpa2.pas:3599 | VPA2.cpp | 95 % |
| VPA2 | Zoom | vpa2.pas:3617 | VPA2.cpp | 82 % |
| VPA2 | SetScreenPos | vpa2.pas:3649 | VPA2.cpp |  |
| VPA2 | InitObjList | vpa2.pas:3671 | VPA2.cpp | 52 % |
| VPA2 | GoToShipXY | vpa2.pas:3908 | VPA2.cpp | 77 % |
| VPA2 | GoToShipXYSorted | vpa2.pas:3923 | VPA2.cpp | 70 % |
| VPA2 | ShipNumXY | vpa2.pas:3936 | VPA2.cpp | 85 % |
| VPA2 | GoToMinesXY | vpa2.pas:3960 | VPA2.cpp | 80 % |
| VPA2 | GoToIonXY | vpa2.pas:3975 | VPA2.cpp | 80 % |
| VPA2 | GoToWormXY | vpa2.pas:3990 | VPA2.cpp | 80 % |
| VPA2 | GoToUfoXY | vpa2.pas:4005 | VPA2.cpp |  |
| VPA2 | GoToMarkXY | vpa2.pas:4020 | VPA2.cpp | 86 % |
| VPA2 | ObjList.Highlight | vpa2.pas:4053 | VPA2.cpp | 100 % |
| VPA2 | ObjList | vpa2.pas:4036 | VPA2.cpp | 100 % |
| VPA2 | CheckClone | vpa2.pas:4204 | VPA2.cpp | 77 % |
| VPA2 | HullTypes.ScanAllHulls | vpa2.pas:4230 | VPA2.cpp | 88 % |
| VPA2 | HullTypes | vpa2.pas:4225 | VPA2.cpp | 100 % |
| VPA2 | SayMoving | vpa2.pas:4303 | VPA2.cpp | 74 % |
| VPA2 | SayMission | vpa2.pas:4364 | VPA2.cpp | 87 % |
| VPA2 | WebSweepLine.RealMission | vpa2.pas:4428 | VPA2.cpp | 100 % |
| VPA2 | WebSweepLine.InWeb | vpa2.pas:4432 | VPA2.cpp |  |
| VPA2 | WebSweepLine | vpa2.pas:4422 | VPA2.cpp | 100 % |
| VPA2 | ShipInfo | vpa2.pas:4472 | VPA2.cpp | 56 % |
| VPA2 | MineInfo | vpa2.pas:5058 | VPA2.cpp | 85 % |
| VPA2 | IonInfo | vpa2.pas:5235 | VPA2.cpp | 93 % |
| VPA2 | NuWormInfo.L | vpa2.pas:5273 | VPA2.cpp | 100 % |
| VPA2 | NuWormInfo | vpa2.pas:5270 | VPA2.cpp | 100 % |
| VPA2 | WormInfo | vpa2.pas:5313 | VPA2.cpp | 27 % |
| VPA2 | StellarInfo.L | vpa2.pas:5389 | VPA2.cpp | 100 % |
| VPA2 | StellarInfo | vpa2.pas:5387 | VPA2.cpp | 100 % |
| VPA2 | UFOInfo | vpa2.pas:5481 | VPA2.cpp |  |
| VPA2 | MarkInfo | vpa2.pas:5521 | VPA2.cpp | 64 % |
| VPA2 | ObjInfo | vpa2.pas:5572 | VPA2.cpp | 82 % |
| VPA2 | MouseMove | vpa2.pas:5627 | VPA2.cpp | 89 % |
| VPA2 | GetObjectCoord | vpa2.pas:5655 | VPA2.cpp | 74 % |
| VPA2 | MouseLtPress | vpa2.pas:5705 | VPA2.cpp | 86 % |
| VPA2 | MouseRtPress | vpa2.pas:5763 | VPA2.cpp | 76 % |
| VPA2 | SetMark.DrawS | vpa2.pas:5905 | VPA2.cpp | 100 % |
| VPA2 | SetMark | vpa2.pas:5896 | VPA2.cpp | 100 % |
| VPA2 | ClearMark | vpa2.pas:6034 | VPA2.cpp |  |
| VPA2 | AssignMarkText | vpa2.pas:6053 | VPA2.cpp |  |
| VPA2 | MarkAlignment.DrawA | vpa2.pas:6096 | VPA2.cpp |  |
| VPA2 | MarkAlignment | vpa2.pas:6091 | VPA2.cpp |  |
| VPA2 | RmxEdit | vpa2.pas:6147 | VPA2.cpp | 77 % |
| VPA2 | SetMarkRadius | vpa2.pas:6178 | VPA2.cpp |  |
| VPA2 | NextPoint | vpa2.pas:6249 | VPA2.cpp | 77 % |
| VPA2 | AlignWayPoint.Check | vpa2.pas:6286 | VPA2.cpp |  |
| VPA2 | AlignWayPoint | vpa2.pas:6279 | VPA2.cpp | 100 % |
| VPA2 | SetWayPoint | vpa2.pas:6335 | VPA2.cpp |  |
| VPA2 | ChangeMineBeams | vpa2.pas:6451 | VPA2.cpp |  |
| VPA2 | ChangeSweepBeams | vpa2.pas:6458 | VPA2.cpp | 25 % |
| VPA2 | ChangeAmmoBeams | vpa2.pas:6477 | VPA2.cpp | 75 % |
| VPA2 | ResetMouseAndVideo | vpa2.pas:6487 | VPA2.cpp | 100 % |
| VPA2 | DisplayShipFunctions | vpa2.pas:6497 | VPA2.cpp | 42 % |
| VPA2 | Main | vpa2.pas:6516 | VPA2.cpp | 68 % |
| VPACC | CatChar | vpacc.pas:137 | VPACC.cpp |  |
| VPACC | Strip1 | vpacc.pas:142 | VPACC.cpp | 100 % |
| VPACC | RedrawScreen | vpacc.pas:147 | VPACC.cpp |  |
| VPACC | Malloc | vpacc.pas:152 | VPACC.cpp | 89 % |
| VPACC | Realloc | vpacc.pas:162 | VPACC.cpp | 92 % |
| VPACC | TDosStream.Init | vpacc.pas:180 | VPACC.cpp | 100 % |
| VPACC | TDosStream.Done | vpacc.pas:186 | VPACC.cpp | 100 % |
| VPACC | TDosStream.PRead | vpacc.pas:191 | VPACC.cpp | 77 % |
| VPACC | TDosStream.PWrite | vpacc.pas:202 | VPACC.cpp | 77 % |
| VPACC | TDosStream.Seek | vpacc.pas:213 | VPACC.cpp |  |
| VPACC | TDosStream.GetPos | vpacc.pas:218 | VPACC.cpp |  |
| VPACC | TDosStream.GetSize | vpacc.pas:223 | VPACC.cpp |  |
| VPACC | TDosStream.Read | vpacc.pas:233 | VPACC.cpp |  |
| VPACC | TDosStream.Write | vpacc.pas:241 | VPACC.cpp | 60 % |
| VPACC | TDosStream.LSeek | vpacc.pas:248 | VPACC.cpp |  |
| VPACC | SimpleListbox | vpacc.pas:264 | VPACC.cpp |  |
| VPACC | itoa | vpacc.pas:283 | VPACC.cpp |  |
| VPACC | OpenFile | vpacc.pas:294 | VPACC.cpp | 100 % |
| VPACC | CloseFile | vpacc.pas:313 | VPACC.cpp | 100 % |
| PHostM | FreePHostCommand | phostm.pas:227 | PHostM.cpp | 100 % |
| PHostM | IsUniqId | phostm.pas:232 | PHostM.cpp | 100 % |
| PHostM | GetPHostCmd | phostm.pas:240 | PHostM.cpp | 80 % |
| PHostM | SetPHostCmd | phostm.pas:257 | PHostM.cpp | 76 % |
| PHostM | LoadPHostCommands | phostm.pas:285 | PHostM.cpp | 95 % |
| PHostM | PHostCommandString.MakeCommand | phostm.pas:314 | PHostM.cpp |  |
| PHostM | PHostCommandString | phostm.pas:310 | PHostM.cpp | 100 % |
| PHostM | MailPHostCommands | phostm.pas:348 | PHostM.cpp |  |
| PHostM | SavePHostCommandsI | phostm.pas:379 | PHostM.cpp | 96 % |
| PHostM | SavePHostCommands | phostm.pas:416 | PHostM.cpp | 100 % |
| PHostM | FreePHostCommands | phostm.pas:424 | PHostM.cpp | 89 % |
| PHostM | GetRCFlag | phostm.pas:446 | PHostM.cpp |  |
| PHostM | GetNewRCFlag | phostm.pas:478 | PHostM.cpp |  |
| PHostM | RemovePHostCmd | phostm.pas:497 | PHostM.cpp | 59 % |
| PHostM | BringShipIntoRCState | phostm.pas:532 | PHostM.cpp |  |
| PHostM | NRemoteControl | phostm.pas:566 | PHostM.cpp |  |
| PHostM | NGive | phostm.pas:602 | PHostM.cpp |  |
| PHostM | PMatch | phostm.pas:1265 | PHostM.cpp | 100 % |
| PHostM | FindWord | phostm.pas:1286 | PHostM.cpp | 100 % |
| PHostM | ParseCmdFileLine | phostm.pas:1306 | PHostM.cpp | 92 % |
| PHostM | ReverseEngineerPHostCommand | phostm.pas:1331 | PHostM.cpp | 29 % |
| PHostM | IsPHostMessageIntroducer | phostm.pas:1432 | PHostM.cpp |  |
| PHostM | AddBattleResult | phostm.pas:1461 | PHostM.cpp |  |
| PHostM | FreeBattleResults | phostm.pas:1476 | PHostM.cpp |  |
| PHostM | GetBattleResult | phostm.pas:1486 | PHostM.cpp |  |
| PHostM | AddBuildQueueEntry | phostm.pas:1507 | PHostM.cpp |  |
| PHostM | GetQueueEntry | phostm.pas:1517 | PHostM.cpp | 83 % |
| PHostM | FreeQueueEntries | phostm.pas:1524 | PHostM.cpp |  |
| PHostM | AddUnitScore | phostm.pas:1543 | PHostM.cpp |  |
| PHostM | AddUnitScoreEntry | phostm.pas:1568 | PHostM.cpp |  |
| PHostM | FreeScores | phostm.pas:1595 | PHostM.cpp |  |
| PHostM | GetUnitScore | phostm.pas:1609 | PHostM.cpp |  |
| PHostM | GetUnitScoreEntry | phostm.pas:1620 | PHostM.cpp |  |
| PHostM | GetExperienceLevel | phostm.pas:1634 | PHostM.cpp |  |
| PHostM | SaveUnitScores | phostm.pas:1645 | PHostM.cpp |  |
| PHostM | ClearUnitScores | phostm.pas:1658 | PHostM.cpp |  |
| Messages | IsKilled | messages.pas:136 | Messages.cpp |  |
| Messages | AddKillfile | messages.pas:145 | Messages.cpp |  |
| Messages | RemoveKillfile | messages.pas:165 | Messages.cpp |  |
| Messages | MessageIsKilled | messages.pas:182 | Messages.cpp | 100 % |
| Messages | MessageSubject | messages.pas:188 | Messages.cpp |  |
| Messages | GenerateKillfile | messages.pas:243 | Messages.cpp | 69 % |
| Messages | CMessageConfigIO.Match | messages.pas:292 | Messages.cpp |  |
| Messages | CMessageConfigIO.Assign | messages.pas:300 | Messages.cpp |  |
| Messages | CMessageConfigIO.Write | messages.pas:305 | Messages.cpp |  |
| Messages | ReadKillFile | messages.pas:319 | Messages.cpp | 100 % |
| Messages | WriteKillfile | messages.pas:329 | Messages.cpp |  |
| Messages | DetermineSender | messages.pas:336 | Messages.cpp | 62 % |
| Messages | ReadMessage | messages.pas:358 | Messages.cpp | 97 % |
| Messages | PackMessage | messages.pas:392 | Messages.cpp | 100 % |
| Messages | WriteMessage | messages.pas:408 | Messages.cpp | 95 % |
| Messages | OpenMsgFile | messages.pas:433 | Messages.cpp | 54 % |
| Messages | MsgSpace | messages.pas:455 | Messages.cpp |  |
| Messages | Find1stOMsg | messages.pas:471 | Messages.cpp | 100 % |
| Messages | DrawMsgMark | messages.pas:488 | Messages.cpp | 86 % |
| Messages | NNStr | messages.pas:502 | Messages.cpp | 100 % |
| Messages | WriteMsgLine | messages.pas:511 | Messages.cpp | 100 % |
| Messages | DrawMsgRectangle | messages.pas:526 | Messages.cpp | 100 % |
| Messages | DrawMsgScreen | messages.pas:533 | Messages.cpp | 100 % |
| Messages | ClearKeyArea | messages.pas:541 | Messages.cpp | 100 % |
| Messages | ClearMsgArea | messages.pas:546 | Messages.cpp | 100 % |
| Messages | WriteFName | messages.pas:552 | Messages.cpp | 100 % |
| Messages | AskYN | messages.pas:559 | Messages.cpp | 100 % |
| Messages | WriteLine.HighLight | messages.pas:571 | Messages.cpp | 100 % |
| Messages | WriteLine | messages.pas:565 | Messages.cpp | 100 % |
| Messages | WriteOMsgHeader | messages.pas:594 | Messages.cpp | 77 % |
| Messages | DrawMessage.WriteKey | messages.pas:621 | Messages.cpp | 100 % |
| Messages | DrawMessage | messages.pas:616 | Messages.cpp | 100 % |
| Messages | EditMessage.DrawCursor | messages.pas:700 | Messages.cpp | 100 % |
| Messages | EditMessage.WrLine | messages.pas:708 | Messages.cpp | 100 % |
| Messages | EditMessage.CutLine | messages.pas:712 | Messages.cpp |  |
| Messages | EditMessage.DeleteLine | messages.pas:729 | Messages.cpp |  |
| Messages | EditMessage | messages.pas:692 | Messages.cpp | 100 % |
| Messages | ChooseRaces.DrawRace | messages.pas:859 | Messages.cpp | 89 % |
| Messages | ChooseRaces | messages.pas:854 | Messages.cpp | 100 % |
| Messages | AddMessage | messages.pas:933 | Messages.cpp | 61 % |
| Messages | SaveMessage | messages.pas:971 | Messages.cpp |  |
| Messages | LoadMessage.ReadBlock | messages.pas:1002 | Messages.cpp |  |
| Messages | LoadMessage.ReadChar | messages.pas:1008 | Messages.cpp |  |
| Messages | LoadMessage.ReadTextWindow | messages.pas:1021 | Messages.cpp |  |
| Messages | LoadMessage | messages.pas:992 | Messages.cpp |  |
| Messages | NewMessage | messages.pas:1105 | Messages.cpp | 53 % |
| Messages | DeleteMessage | messages.pas:1180 | Messages.cpp |  |
| Messages | FileMessage | messages.pas:1213 | Messages.cpp | 22 % |
| Messages | GetVCR | messages.pas:1267 | Messages.cpp | 67 % |
| Messages | NuVcrRules | messages.pas:1287 | Messages.cpp | 82 % |
| Messages | GetVCRMessage.VTLine | messages.pas:1323 | Messages.cpp | 100 % |
| Messages | GetVCRMessage.VTResult | messages.pas:1330 | Messages.cpp |  |
| Messages | GetVCRMessage | messages.pas:1314 | Messages.cpp | 100 % |
| Messages | GetRptMessage.AddL | messages.pas:1408 | Messages.cpp |  |
| Messages | GetRptMessage.ShipStr | messages.pas:1412 | Messages.cpp |  |
| Messages | GetRptMessage.PlanStr | messages.pas:1421 | Messages.cpp |  |
| Messages | GetRptMessage | messages.pas:1404 | Messages.cpp |  |
| Messages | GetMessage | messages.pas:1457 | Messages.cpp | 68 % |
| Messages | CheckObj | messages.pas:1491 | Messages.cpp | 65 % |
| Messages | ViewVCR | messages.pas:1539 | Messages.cpp | 78 % |
| Messages | CheckPVCR | messages.pas:1641 | Messages.cpp | 68 % |
| Messages | ViewMessages.NextMsg | messages.pas:1677 | Messages.cpp | 100 % |
| Messages | ViewMessages | messages.pas:1669 | Messages.cpp | 100 % |
| Messages | CheckPHOSTMessage.AddLine | messages.pas:1850 | Messages.cpp | 100 % |
| Messages | CheckPHOSTMessage | messages.pas:1846 | Messages.cpp | 100 % |
| Messages | CheckWinPlanMess | messages.pas:1899 | Messages.cpp | 38 % |
| Messages | StoreWinPlanMess | messages.pas:1967 | Messages.cpp | 37 % |
| Messages | EncodeObject | messages.pas:2028 | Messages.cpp |  |
| Messages | TransmitObject | messages.pas:2038 | Messages.cpp |  |
| Messages | CloseMessageFile | messages.pas:2123 | Messages.cpp |  |
| Messages | ChatAddOut | messages.pas:2129 | Messages.cpp |  |
| Messages | ChatOutCount | messages.pas:2141 | Messages.cpp |  |
| Messages | Trim2 | messages.pas:2154 | Messages.cpp |  |
| Messages | ChatOutRead | messages.pas:2165 | Messages.cpp |  |
| Config | AddColorProfile | config.pas:219 | Config.cpp | 100 % |
| Config | InitColorProfiles | config.pas:234 | Config.cpp | 100 % |
| Config | AssignRaceColors | config.pas:253 | Config.cpp | 100 % |
| Config | ParseCost | config.pas:263 | Config.cpp |  |
| Config | PHostDefaults73.F | config.pas:340 | Config.cpp | 100 % |
| Config | PHostDefaults73 | config.pas:339 | Config.cpp | 100 % |
| Config | PHostFinal73 | config.pas:363 | Config.cpp | 100 % |
| Config | PHostKey73.YN | config.pas:384 | Config.cpp |  |
| Config | PHostKey73.GA | config.pas:389 | Config.cpp |  |
| Config | PHostKey73.GB | config.pas:398 | Config.cpp |  |
| Config | PHostKey73 | config.pas:381 | Config.cpp |  |
| Config | ReadConfigFile.YesNo | config.pas:467 | Config.cpp | 100 % |
| Config | ReadConfigFile.GetArray | config.pas:472 | Config.cpp |  |
| Config | ReadConfigFile.GetWraparoundRectangle | config.pas:482 | Config.cpp |  |
| Config | ReadConfigFile.GetColorProfile | config.pas:501 | Config.cpp | 100 % |
| Config | ReadConfigFile | config.pas:458 | Config.cpp | 100 % |
| Config | WriteHConfig | config.pas:795 | Config.cpp | 99 % |
| Config | WriteDConfig | config.pas:865 | Config.cpp | 88 % |
| Config | WriteRConfig | config.pas:889 | Config.cpp | 83 % |
| Config | ReadMIT.NuMission | config.pas:917 | Config.cpp | 100 % |
| Config | ReadMIT | config.pas:908 | Config.cpp | 100 % |
| Config | FinishColorSetup | config.pas:1028 | Config.cpp | 93 % |
| Config | ReadConfig1 | config.pas:1069 | Config.cpp | 100 % |
| Config | ReadConfig2 | config.pas:1085 | Config.cpp | 94 % |
| Config | InitHullFunc | config.pas:1299 | Config.cpp | 100 % |
| VPAData | CheckMem | vpadata.pas:1207 | VPAData.cpp | 75 % |
| VPAData | LockReservedMemory | vpadata.pas:1212 | VPAData.cpp | 71 % |
| VPAData | UnLockReservedMemory | vpadata.pas:1219 | VPAData.cpp | 83 % |
| VPAData | Distance2 | vpadata.pas:1227 | VPAData.cpp | 100 % |
| VPAData | Distance | vpadata.pas:1240 | VPAData.cpp | 100 % |
| VPAData | Distance2Wrap | vpadata.pas:1244 | VPAData.cpp |  |
| VPAData | Ceil | vpadata.pas:1260 | VPAData.cpp | 88 % |
| VPAData | ERND | vpadata.pas:1267 | VPAData.cpp | 100 % |
| VPAData | TSearch | vpadata.pas:1287 | VPAData.cpp | 100 % |
| VPAData | PSearchXY | vpadata.pas:1295 | VPAData.cpp | 100 % |
| VPAData | PSearchNm | vpadata.pas:1308 | VPAData.cpp |  |
| VPAData | PDSearch | vpadata.pas:1330 | VPAData.cpp | 78 % |
| VPAData | BDSearch | vpadata.pas:1338 | VPAData.cpp | 100 % |
| VPAData | BaseFromDat | vpadata.pas:1347 | VPAData.cpp | 100 % |
| VPAData | BaseToDat | vpadata.pas:1356 | VPAData.cpp | 100 % |
| VPAData | BaseFromOld | vpadata.pas:1365 | VPAData.cpp | 100 % |
| VPAData | BaseToOld | vpadata.pas:1372 | VPAData.cpp | 100 % |
| VPAData | BaseFromN | vpadata.pas:1381 | VPAData.cpp |  |
| VPAData | BaseHas48 | vpadata.pas:1392 | VPAData.cpp | 89 % |
| VPAData | Hull48Get | vpadata.pas:1402 | VPAData.cpp | 67 % |
| VPAData | ReadTrueHull | vpadata.pas:1458 | VPAData.cpp | 83 % |
| VPAData | ReadBaseDat | vpadata.pas:1545 | VPAData.cpp | 100 % |
| VPAData | Base11Get | vpadata.pas:1556 | VPAData.cpp | 94 % |
| VPAData | TH48Ptr | vpadata.pas:1601 | VPAData.cpp | 100 % |
| VPAData | Base11Save | vpadata.pas:1606 | VPAData.cpp | 75 % |
| VPAData | LoadBDis | vpadata.pas:1678 | VPAData.cpp | 85 % |
| VPAData | ShipIsHere | vpadata.pas:1693 | VPAData.cpp | 100 % |
| VPAData | ShipIsCloaking | vpadata.pas:1700 | VPAData.cpp | 100 % |
| VPAData | MSearchXY | vpadata.pas:1707 | VPAData.cpp |  |
| VPAData | EraseGameFile | vpadata.pas:1720 | VPAData.cpp | 100 % |
| VPAData | OpenFile | vpadata.pas:1728 | VPAData.cpp | 59 % |
| VPAData | BaseOrdName | vpadata.pas:1755 | VPAData.cpp | 57 % |
| VPAData | OpenData | vpadata.pas:1763 | VPAData.cpp | 86 % |
| VPAData | Exists | vpadata.pas:1783 | VPAData.cpp | 100 % |
| VPAData | OpenRW | vpadata.pas:1798 | VPAData.cpp | 80 % |
| VPAData | OpenW | vpadata.pas:1812 | VPAData.cpp | 64 % |
| VPAData | CloseData | vpadata.pas:1826 | VPAData.cpp | 100 % |
| VPAData | NewBuildQData | vpadata.pas:1832 | VPAData.cpp | 100 % |
| VPAData | NewPlanetExpData | vpadata.pas:1841 | VPAData.cpp |  |
| VPAData | NewShipExpData | vpadata.pas:1850 | VPAData.cpp |  |
| VPAData | ShipExperience | vpadata.pas:1861 | VPAData.cpp | 80 % |
| VPAData | PlanetExperience | vpadata.pas:1879 | VPAData.cpp | 80 % |
| VPAData | BuildQ | vpadata.pas:1890 | VPAData.cpp | 80 % |
| VPAData | PutShipExperience | vpadata.pas:1902 | VPAData.cpp |  |
| VPAData | PutPlanetExperience | vpadata.pas:1912 | VPAData.cpp |  |
| VPAData | PutBuildQ | vpadata.pas:1921 | VPAData.cpp |  |
| VPAData | ClearRepairs | vpadata.pas:1931 | VPAData.cpp |  |
| VPAData | AddRepair | vpadata.pas:1944 | VPAData.cpp |  |
| VPAData | ConvertDatabase6.GoodHdr | vpadata.pas:2012 | VPAData.cpp |  |
| VPAData | ConvertDatabase6.CopyBytes | vpadata.pas:2022 | VPAData.cpp |  |
| VPAData | ConvertDatabase6.PadBytes | vpadata.pas:2033 | VPAData.cpp |  |
| VPAData | ConvertDatabase6 | vpadata.pas:1996 | VPAData.cpp |  |
| VPAData | ReadTurnList.AddTurn | vpadata.pas:2159 | VPAData.cpp | 87 % |
| VPAData | ReadTurnList | vpadata.pas:2152 | VPAData.cpp | 100 % |
| VPAData | NewTurnData | vpadata.pas:2232 | VPAData.cpp | 100 % |
| VPAData | DisposeTurnData | vpadata.pas:2241 | VPAData.cpp |  |
| VPAData | FreeDataMemory | vpadata.pas:2271 | VPAData.cpp | 60 % |
| VPAData | DBFileThere | vpadata.pas:2293 | VPAData.cpp | 100 % |
| VPAData | DBFileName | vpadata.pas:2305 | VPAData.cpp | 88 % |
| VPAData | DBGetBlock | vpadata.pas:2320 | VPAData.cpp | 69 % |
| VPAData | DBRestoreFiles | vpadata.pas:2369 | VPAData.cpp | 48 % |
| VPAData | LoadTurnData.NoMem | vpadata.pas:2414 | VPAData.cpp | 62 % |
| VPAData | LoadTurnData | vpadata.pas:2401 | VPAData.cpp | 100 % |
| VPAData | SetSPlan | vpadata.pas:2656 | VPAData.cpp | 91 % |
| VPAData | SetTurn | vpadata.pas:2672 | VPAData.cpp | 73 % |
| VPAData | CreateMark | vpadata.pas:2683 | VPAData.cpp | 92 % |
| VPAData | EraseMark | vpadata.pas:2713 | VPAData.cpp |  |
| VPAData | SetMarkText | vpadata.pas:2728 | VPAData.cpp |  |
| VPAData | GetMarkText | vpadata.pas:2763 | VPAData.cpp | 77 % |
| VPAData | PlanetIncome | vpadata.pas:2782 | VPAData.cpp | 90 % |
| VPAData | MiningRate | vpadata.pas:2821 | VPAData.cpp | 93 % |
| VPAData | MaxPlanetStruct | vpadata.pas:2851 | VPAData.cpp | 100 % |
| VPAData | HissHChange | vpadata.pas:2862 | VPAData.cpp | 100 % |
| VPAData | GetShipsOverPlanet | vpadata.pas:2867 | VPAData.cpp | 70 % |
| VPAData | CHappyChange | vpadata.pas:2926 | VPAData.cpp | 90 % |
| VPAData | NHappyChange | vpadata.pas:2951 | VPAData.cpp | 85 % |
| VPAData | CalcMaxPop | vpadata.pas:2989 | VPAData.cpp | 62 % |
| VPAData | ClimateType | vpadata.pas:3210 | VPAData.cpp | 100 % |
| VPAData | PlName | vpadata.pas:3217 | VPAData.cpp | 70 % |
| VPAData | Location | vpadata.pas:3229 | VPAData.cpp | 97 % |
| VPAData | HullFit | vpadata.pas:3266 | VPAData.cpp | 100 % |
| VPAData | OwnShipDesign | vpadata.pas:3271 | VPAData.cpp | 92 % |
| VPAData | FuelCargoMass | vpadata.pas:3282 | VPAData.cpp | 95 % |
| VPAData | StdTowPtrID | vpadata.pas:3306 | VPAData.cpp |  |
| VPAData | StdTowPtr | vpadata.pas:3322 | VPAData.cpp | 100 % |
| VPAData | TimDist.BitCount | vpadata.pas:3355 | VPAData.cpp | 100 % |
| VPAData | TimDist | vpadata.pas:3350 | VPAData.cpp | 100 % |
| VPAData | CalcMassMove | vpadata.pas:3397 | VPAData.cpp | 67 % |
| VPAData | NuExtraAlchemy | vpadata.pas:3424 | VPAData.cpp | 100 % |
| VPAData | NuFuelMods | vpadata.pas:3434 | VPAData.cpp | 65 % |
| VPAData | CalcMove.CorrectShipMass | vpadata.pas:3468 | VPAData.cpp | 78 % |
| VPAData | CalcMove.CalcMoveTim | vpadata.pas:3529 | VPAData.cpp | 90 % |
| VPAData | CalcMove.RoundAway | vpadata.pas:3588 | VPAData.cpp | 100 % |
| VPAData | CalcMove.CalcMovePHOST | vpadata.pas:3593 | VPAData.cpp | 86 % |
| VPAData | CalcMove | vpadata.pas:3451 | VPAData.cpp | 100 % |
| VPAData | CalcMovement | vpadata.pas:3757 | VPAData.cpp | 83 % |
| VPAData | SetShipMass | vpadata.pas:3848 | VPAData.cpp | 100 % |
| VPAData | RandomFCode | vpadata.pas:3856 | VPAData.cpp | 100 % |
| VPAData | IonWarpRange | vpadata.pas:3883 | VPAData.cpp | 59 % |
| VPAData | IonWarpChance | vpadata.pas:3896 | VPAData.cpp |  |
| VPAData | IonNextPos | vpadata.pas:3908 | VPAData.cpp | 100 % |
| VPAData | IonDrags | vpadata.pas:3927 | VPAData.cpp |  |
| VPAData | IonDragHost | vpadata.pas:3941 | VPAData.cpp | 53 % |
| VPAData | IonDragAt | vpadata.pas:3989 | VPAData.cpp | 84 % |
| VPAData | IonT0 | vpadata.pas:4044 | VPAData.cpp |  |
| VPAData | IonFixLoad | vpadata.pas:4051 | VPAData.cpp | 45 % |
| VPAData | IonFixed | vpadata.pas:4082 | VPAData.cpp | 64 % |
| VPAData | IonFixSet | vpadata.pas:4095 | VPAData.cpp |  |
| VPAData | InterdictField | vpadata.pas:4136 | VPAData.cpp | 76 % |
| VPAData | NuShipScan | vpadata.pas:4163 | VPAData.cpp | 100 % |
| VPAData | EnemySees | vpadata.pas:4171 | VPAData.cpp | 73 % |
| VPAData | EnemySeesShip | vpadata.pas:4192 | VPAData.cpp |  |
| VPAData | SubspaceMove | vpadata.pas:4224 | VPAData.cpp | 55 % |
| VPAData | HeldBy | vpadata.pas:4247 | VPAData.cpp | 75 % |
| VPAData | TowBlockedBy | vpadata.pas:4285 | VPAData.cpp | 90 % |
| VPAData | InterdictCatch | vpadata.pas:4306 | VPAData.cpp |  |
| VPAData | InterdictInfo | vpadata.pas:4326 | VPAData.cpp | 45 % |
| VPAData | HostMove | vpadata.pas:4391 | VPAData.cpp |  |
| VPAData | EscapePoint.AT2 | vpadata.pas:4424 | VPAData.cpp |  |
| VPAData | EscapePoint | vpadata.pas:4419 | VPAData.cpp |  |
| VPAData | NuHypWellMiss | vpadata.pas:4464 | VPAData.cpp | 44 % |
| VPAData | EscAngle | vpadata.pas:4489 | VPAData.cpp |  |
| VPAData | EscCompute | vpadata.pas:4499 | VPAData.cpp |  |
| VPAData | EnemyHere | vpadata.pas:4552 | VPAData.cpp | 80 % |
| VPAData | HardenedMines | vpadata.pas:4568 | VPAData.cpp |  |
| VPAData | ChangeData | vpadata.pas:4574 | VPAData.cpp | 100 % |
| VPAData | SimBlock | vpadata.pas:4583 | VPAData.cpp | 42 % |
| VPAData | SimRiskOf | vpadata.pas:4595 | VPAData.cpp | 83 % |
| VPAData | IfChanged | vpadata.pas:4601 | VPAData.cpp | 100 % |
| VPAData | IsShipFunc3 | vpadata.pas:4608 | VPAData.cpp | 90 % |
| VPAData | IsShipFunc | vpadata.pas:4630 | VPAData.cpp | 100 % |
| VPAData | EnumNewShipFunctions | vpadata.pas:4635 | VPAData.cpp | 92 % |
| VPAData | EnumExistingShipFunctions | vpadata.pas:4647 | VPAData.cpp | 68 % |
| VPAData | FreeShipFuncQueryResult | vpadata.pas:4665 | VPAData.cpp | 100 % |
| VPAData | RealShipOwner | vpadata.pas:4688 | VPAData.cpp | 83 % |
| VPAData | IsAllied | vpadata.pas:4695 | VPAData.cpp | 89 % |
| VPAData | ChunnelMinFuel | vpadata.pas:4713 | VPAData.cpp |  |
| VPAData | ChunnelDistOK | vpadata.pas:4718 | VPAData.cpp |  |
| VPAData | ChunnelOwnerOK | vpadata.pas:4724 | VPAData.cpp |  |
| VPAData | ControlPosition | vpadata.pas:4738 | VPAData.cpp | 100 % |
| VPAData | UnderTow | vpadata.pas:4758 | VPAData.cpp | 80 % |
| VPAData | InGravityWell | vpadata.pas:4776 | VPAData.cpp |  |
| VPAData | NextTurnOnPlanet | vpadata.pas:4786 | VPAData.cpp |  |
| VPAData | ShipID | vpadata.pas:4807 | VPAData.cpp | 64 % |
| VPAData | PlanetID | vpadata.pas:4820 | VPAData.cpp | 100 % |
| VPAData | GetBaseCost | vpadata.pas:4836 | VPAData.cpp | 73 % |
| VPAData | GetFighterCost | vpadata.pas:4851 | VPAData.cpp | 73 % |
| VPAData | GetShipFighterCost | vpadata.pas:4866 | VPAData.cpp |  |
| VPAData | GetFreeFighterCost | vpadata.pas:4881 | VPAData.cpp |  |
| VPAData | GetMaxFightersOnBase | vpadata.pas:4896 | VPAData.cpp | 83 % |
| VPAData | GetMaxDefenseOnBase | vpadata.pas:4906 | VPAData.cpp | 83 % |
| VPAData | PlanetIdOf | vpadata.pas:4915 | VPAData.cpp | 92 % |
| VPAData | NuAdvOn | vpadata.pas:4925 | VPAData.cpp | 100 % |
| VPAData | NuQuantumShown | vpadata.pas:4930 | VPAData.cpp | 90 % |
| VPAData | NuPlanetoid | vpadata.pas:4938 | VPAData.cpp | 100 % |
| VPAData | NuPlanetoidMaxClans | vpadata.pas:4946 | VPAData.cpp | 87 % |
| VPAData | RmxLineId | vpadata.pas:4973 | VPAData.cpp |  |
| VPAData | RmxStars | vpadata.pas:4987 | VPAData.cpp |  |
| VPAData | RmxSplit | vpadata.pas:4992 | VPAData.cpp |  |
| VPAData | RmxGet | vpadata.pas:5006 | VPAData.cpp | 57 % |
| VPAData | RmxPut.NewLine | vpadata.pas:5050 | VPAData.cpp |  |
| VPAData | RmxPut | vpadata.pas:5044 | VPAData.cpp |  |
| VPAData | NuBaseTypeOf | vpadata.pas:5113 | VPAData.cpp | 100 % |
| VPAData | NuMaxBaseDef | vpadata.pas:5127 | VPAData.cpp | 62 % |
| VPAData | NuMaxBaseFig | vpadata.pas:5137 | VPAData.cpp | 44 % |
| VPAData | BaseIdOf | vpadata.pas:5147 | VPAData.cpp | 83 % |
| VPAData | PlanetoidBaseCost | vpadata.pas:5157 | VPAData.cpp | 100 % |
| VPAData | PlanetCanBuildBase | vpadata.pas:5166 | VPAData.cpp | 100 % |
| VPAData | PlanetMayBuildBase | vpadata.pas:5178 | VPAData.cpp | 100 % |
| VPAData | PlanetCanBuildFighter | vpadata.pas:5210 | VPAData.cpp |  |
| VPAData | InitVPAData | vpadata.pas:5221 | VPAData.cpp | 100 % |
| VPAData | GetSafeWarp | vpadata.pas:5233 | VPAData.cpp | 100 % |
| VPAData | GetOptimalWarp | vpadata.pas:5246 | VPAData.cpp | 39 % |
| VPAData | Unity_Disassemble | vpadata.pas:5288 | VPAData.cpp |  |
| VPAData | CutShipNames | vpadata.pas:5302 | VPAData.cpp | 100 % |
| VPAData | StartLog | vpadata.pas:5334 | VPAData.cpp | 86 % |
| VPAData | PlCfg | vpadata.pas:5361 | VPAData.cpp | 100 % |
| VPAData | PlOwn | vpadata.pas:5366 | VPAData.cpp | 83 % |
| VPAData | FCodeNumeric | vpadata.pas:5373 | VPAData.cpp | 75 % |
| VPAData | ShipBattleOrder | vpadata.pas:5403 | VPAData.cpp |  |
| VPAData | PlanetBattleOrder | vpadata.pas:5423 | VPAData.cpp | 64 % |
| VPAData | PlanetBattleOrderAt | vpadata.pas:5434 | VPAData.cpp | 85 % |
| VPAData | BattleOrderSortKey | vpadata.pas:5454 | VPAData.cpp | 37 % |
| VHLP | HelpOutText | vhlp.pas:184 | VHLP.cpp | 71 % |
| VHLP | ShowHelp | vhlp.pas:211 | VHLP.cpp | 76 % |
| Screen | EGAVGADriverProc | screen.pas:277 | Screen.cpp |  |
| Screen | SmallFontProc | screen.pas:288 | Screen.cpp |  |
| Screen | PortSetGraphMode | screen.pas:293 | Screen.cpp | 83 % |
| Screen | PortRestoreCrtMode | screen.pas:301 | Screen.cpp |  |
| Screen | PortPutPic | screen.pas:309 | Screen.cpp | 95 % |
| Screen | PortSavePalette | screen.pas:352 | Screen.cpp | 100 % |
| Screen | PortRestorePalette | screen.pas:359 | Screen.cpp | 83 % |
| Screen | CloseGraphics | screen.pas:366 | Screen.cpp | 100 % |
| Screen | WaitRetrace | screen.pas:381 | Screen.cpp |  |
| Screen | WriteChar | screen.pas:388 | Screen.cpp | 96 % |
| Screen | WriteXY | screen.pas:417 | Screen.cpp | 100 % |
| Screen | WriteXYAttr | screen.pas:427 | Screen.cpp | 100 % |
| Screen | MakeNumDots | screen.pas:440 | Screen.cpp | 100 % |
| Screen | MouseHandler | screen.pas:447 | Screen.cpp | 100 % |
| Screen | MouseMotionHandler | screen.pas:452 | Screen.cpp |  |
| Screen | MouseOff | screen.pas:474 | Screen.cpp | 78 % |
| Screen | MouseOn | screen.pas:487 | Screen.cpp | 35 % |
| Screen | ResetMouse | screen.pas:509 | Screen.cpp | 88 % |
| Screen | MoveMouseTo | screen.pas:522 | Screen.cpp | 100 % |
| Screen | NewMenu | screen.pas:529 | Screen.cpp | 100 % |
| Screen | SaveMenu | screen.pas:536 | Screen.cpp |  |
| Screen | RestoreMenu | screen.pas:542 | Screen.cpp |  |
| Screen | MenuSize | screen.pas:547 | Screen.cpp | 100 % |
| Screen | AddMenuItem | screen.pas:556 | Screen.cpp | 61 % |
| Screen | FindItem | screen.pas:583 | Screen.cpp | 100 % |
| Screen | CenterPlanetID | screen.pas:591 | Screen.cpp | 77 % |
| Screen | ChooseMenu.ReDraw | screen.pas:629 | Screen.cpp | 100 % |
| Screen | ChooseMenu.Draw | screen.pas:642 | Screen.cpp | 92 % |
| Screen | ChooseMenu.InputVal | screen.pas:655 | Screen.cpp | 81 % |
| Screen | ChooseMenu | screen.pas:605 | Screen.cpp | 100 % |
| Screen | Clear | screen.pas:812 | Screen.cpp | 100 % |
| Screen | GetStr.DrawCursor | screen.pas:825 | Screen.cpp | 100 % |
| Screen | GetStr | screen.pas:818 | Screen.cpp | 100 % |
| Screen | GetStrMore.DrawCursor | screen.pas:879 | Screen.cpp | 100 % |
| Screen | GetStrMore | screen.pas:871 | Screen.cpp | 100 % |
| Screen | ArrowBlink | screen.pas:941 | Screen.cpp | 100 % |
| Screen | WriteTurn | screen.pas:959 | Screen.cpp | 100 % |
| Screen | WriteShows | screen.pas:974 | Screen.cpp | 96 % |
| Screen | WriteFreeMem | screen.pas:1024 | Screen.cpp | 86 % |
| Screen | InitRatios | screen.pas:1034 | Screen.cpp | 100 % |
| Screen | WrapXY | screen.pas:1041 | Screen.cpp | 58 % |
| Screen | WrapWayPoint | screen.pas:1060 | Screen.cpp |  |
| Screen | Scr2Abs | screen.pas:1069 | Screen.cpp | 100 % |
| Screen | Abs2Scr | screen.pas:1078 | Screen.cpp | 100 % |
| Screen | HullChoice | screen.pas:1104 | Screen.cpp | 92 % |
| Screen | EnterHull | screen.pas:1147 | Screen.cpp |  |
| Screen | EnterHullSim | screen.pas:1152 | Screen.cpp | 100 % |
| Screen | EnterEngine | screen.pas:1157 | Screen.cpp |  |
| Screen | EnterBeam | screen.pas:1173 | Screen.cpp |  |
| Screen | EnterTorp | screen.pas:1189 | Screen.cpp |  |
| Screen | DrawHelpPrompt | screen.pas:1207 | Screen.cpp | 100 % |
| Screen | DrawRightScreen | screen.pas:1213 | Screen.cpp | 95 % |
| Screen | ClearInfo | screen.pas:1234 | Screen.cpp | 100 % |
| Screen | PressAnyKey | screen.pas:1243 | Screen.cpp | 86 % |
| Screen | YesNo | screen.pas:1251 | Screen.cpp |  |
| Screen | ScrToBuf | screen.pas:1258 | Screen.cpp | 100 % |
| Screen | ScrFromBuf | screen.pas:1269 | Screen.cpp | 100 % |
| Screen | Help | screen.pas:1279 | Screen.cpp | 92 % |
| Screen | WriteFCode | screen.pas:1305 | Screen.cpp | 100 % |
| Screen | NuHoverText | screen.pas:1317 | Screen.cpp | 68 % |
| Screen | WriteCoord | screen.pas:1350 | Screen.cpp | 86 % |
| Screen | WriteHChange | screen.pas:1380 | Screen.cpp | 68 % |
| Screen | WriteMaxPop | screen.pas:1422 | Screen.cpp | 78 % |
| Screen | WritePlanCombatStrength | screen.pas:1564 | Screen.cpp | 18 % |
| Screen | SayFuel | screen.pas:1606 | Screen.cpp | 88 % |
| Screen | DrawGravityWellEnv | screen.pas:1648 | Screen.cpp |  |
| Screen | WellHypShip | screen.pas:1661 | Screen.cpp |  |
| Screen | DrawGravityWell | screen.pas:1675 | Screen.cpp |  |
| Screen | LoadAlternateFont | screen.pas:1733 | Screen.cpp | 53 % |
| Screen | ShowClock | screen.pas:1749 | Screen.cpp | 100 % |
| Screen | DisplayHullfuncs | screen.pas:1767 | Screen.cpp |  |
| VPAExit | SaveData | vpaexit.pas:36 | VPAExit.cpp | 77 % |
| VPAExit | SaveGameData.OpenCtrl | vpaexit.pas:507 | VPAExit.cpp | 100 % |
| VPAExit | SaveGameData.WriteNewPassword | vpaexit.pas:511 | VPAExit.cpp |  |
| VPAExit | SaveGameData.ReadAndSum | vpaexit.pas:529 | VPAExit.cpp | 100 % |
| VPAExit | SaveGameData | vpaexit.pas:497 | VPAExit.cpp | 100 % |
| VPAExit | Greets | vpaexit.pas:607 | VPAExit.cpp |  |
| VPAExit | WriteGreeting.GetGreetStr | vpaexit.pas:618 | VPAExit.cpp |  |
| VPAExit | WriteGreeting | vpaexit.pas:610 | VPAExit.cpp | 100 % |
| VPAExit | SaveScr | vpaexit.pas:645 | VPAExit.cpp | 88 % |
| VPAExit | SaveActList | vpaexit.pas:657 | VPAExit.cpp | 100 % |
| VPAExit | SaveAll | vpaexit.pas:672 | VPAExit.cpp | 92 % |
| VPAExit | SaveChanges | vpaexit.pas:704 | VPAExit.cpp | 71 % |
| VPAExit | QuitVPA | vpaexit.pas:713 | VPAExit.cpp | 81 % |
| ScrSaver | ScreenSaver | scrsaver.pas:110 | ScrSaver.cpp |  |
| Details | ExplainPlanet | details.pas:17 | Details.cpp |  |
| Details | ExplainShip.L | details.pas:81 | Details.cpp |  |
| Details | ExplainShip | details.pas:74 | Details.cpp |  |
| Details | ExplainMines | details.pas:135 | Details.cpp |  |
| Details | ExplainIons | details.pas:139 | Details.cpp |  |
| Details | ExplainWormhole.L | details.pas:149 | Details.cpp |  |
| Details | ExplainWormhole | details.pas:143 | Details.cpp |  |
| Details | DetailedInfo | details.pas:200 | Details.cpp |  |
| VPA | WriteHex | vpa.pas:20 | VPA.cpp |  |
| VPA | Terminate | vpa.pas:28 | VPA.cpp | 64 % |
