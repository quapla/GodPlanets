# Funktionsmatrix

Erzeugt von `tools/function_matrix.py` aus `orig/src`; nicht von Hand umsortieren. Implementiert: ja = übersetzt; leer = nicht in der Portierung (abgeschalteter Zweig, durch Laufzeitschicht oder angepasste Unit ersetzt). Getestet: Anteil der Zeilen, die in den Vergleichsszenen ausgeführt wurden; leer = nie ausgeführt, also ungetestet.

Ebene 0 = Routine der Unit, ab 1 = verschachtelte Routine. Zeilenzahl von der Kopfzeile bis zum letzten `end`, bei äußeren Routinen samt verschachtelten. `forward`- und Interface-Deklarationen zählen nicht mit; abgeschaltete `$IFDEF`-Zweige zählen mit.

| Unit | Zeilen | Routinen |
|---|---:|---:|
| vpa64/src/vpa/building.pas | 4890 | 86 |
| vpa64/src/vpa/config.pas | 1319 | 31 |
| vpa64/src/vpa/configio.pas | 132 | 6 |
| vpa64/src/vpa/details.pas | 227 | 8 |
| vpa64/src/vpa/extfeat.pas | 5957 | 184 |
| vpa64/src/vpa/ini.pas | 703 | 19 |
| vpa64/src/vpa/messages.pas | 2192 | 74 |
| vpa64/src/vpa/msgread.pas | 2476 | 53 |
| vpa64/src/vpa/phdiplo.pas | 1329 | 57 |
| vpa64/src/vpa/plansim.pas | 1536 | 43 |
| vpa64/src/vpa/pvcralg.pas | 1493 | 76 |
| vpa64/src/vpa/report.pas | 589 | 9 |
| vpa64/src/vpa/rst_trn.pas | 1111 | 20 |
| vpa64/src/vpa/scores.pas | 2217 | 61 |
| vpa64/src/vpa/screen.pas | 1964 | 76 |
| vpa64/src/vpa/scrsaver.pas | 283 | 1 |
| vpa64/src/vpa/simul.pas | 2628 | 88 |
| vpa64/src/vpa/svga.pas | 18 | 1 |
| vpa64/src/vpa/tasks.pas | 991 | 23 |
| vpa64/src/vpa/tcombat.pas | 2114 | 56 |
| vpa64/src/vpa/utilext.pas | 579 | 28 |
| vpa64/src/vpa/utilfmt.pas | 357 | 0 |
| vpa64/src/vpa/vcs.pas | 1959 | 58 |
| vpa64/src/vpa/vpa.pas | 106 | 2 |
| vpa64/src/vpa/vpa2.pas | 7139 | 160 |
| vpa64/src/vpa/vpa3.pas | 3599 | 96 |
| vpa64/src/vpa/vpa4.pas | 2732 | 43 |
| vpa64/src/vpa/vpadata.pas | 5576 | 191 |
| vpa64/src/vpa/vpaexit.pas | 746 | 13 |
| vpa64/src/vpa/vpainit.pas | 1850 | 35 |
| vpa64/src/cc/ccfileut.pas | 234 | 10 |
| vpa64/src/cc/hullfunc.pas | 1375 | 44 |
| vpa64/src/cc/msgwin.pas | 493 | 14 |
| vpa64/src/cc/phostm.pas | 1675 | 55 |
| vpa64/src/cc/vpacc.pas | 320 | 19 |
| vpa64/src/unit/auxf.pas | 110 | 13 |
| vpa64/src/unit/hullhelp.pas | 146 | 2 |
| vpa64/src/unit/keyboard.pas | 133 | 7 |
| vpa64/src/unit/mouse.pas | 331 | 24 |
| vpa64/src/unit/nugame.pas | 879 | 35 |
| vpa64/src/unit/pcspk.pas | 111 | 3 |
| vpa64/src/unit/portwin.pas | 307 | 16 |
| vpa64/src/unit/ptccrt.pas | 669 | 17 |
| vpa64/src/unit/strf.pas | 370 | 27 |
| vpa64/src/unit/tpcompat.pas | 456 | 32 |
| vpa64/src/vhlp/vhlp.pas | 282 | 2 |
| vpa64/src/vhlp/vhlpmake.pas | 164 | 1 |
| vpa64/src/vhlp/vhlpshow.pas | 56 | 1 |
| randmax64/src/dirselector.pas | 47 | 1 |
| randmax64/src/rand_io.pas | 878 | 33 |
| randmax64/src/randmax.pas | 1276 | 17 |
| randmax64/src/randmax_gui.pas | 310 | 12 |
| randmax64/src/randmax_util.pas | 905 | 39 |
| randmax64/src/rnd_type.pas | 488 | 15 |
| randmax64/src/rnd_util.pas | 985 | 49 |
| randgen64/randgen64.pas | 869 | 26 |
| suite/suitecon.pas | 560 | 34 |
| suite/suiteedit.pas | 1565 | 55 |
| suite/suitelang.pas | 34 | 2 |
| suite/suiteview.pas | 815 | 21 |
| suite/vpa64suite.pas | 2938 | 96 |
| **Summe** | **78593** | **2320** |

## vpa64/src/vpa/building.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| ViewFull | 86 | 4 | 0 |  |  |
| ViewSort | 91 | 15 | 0 |  |  |
| ViewLoad | 107 | 12 | 0 |  |  |
| ViewRestore | 120 | 4 | 0 |  |  |
| ViewFind | 126 | 15 | 0 |  |  |
| UpDownBlink | 143 | 16 | 0 |  |  |
| RaceShortById | 160 | 7 | 0 |  |  |
| BaseBuild | 168 | 1254 | 0 |  |  |
| &nbsp;&nbsp;UpgradeCost | 223 | 8 | 1 |  |  |
| &nbsp;&nbsp;WriteTechs | 232 | 12 | 1 |  |  |
| &nbsp;&nbsp;WriteResources | 245 | 23 | 1 |  |  |
| &nbsp;&nbsp;FnMarks | 278 | 40 | 1 |  |  |
| &nbsp;&nbsp;FnHelpKey | 320 | 57 | 1 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Wrapped | 324 | 17 | 2 |  |  |
| &nbsp;&nbsp;DrawShip | 378 | 122 | 1 |  |  |
| &nbsp;&nbsp;Draw1Eng | 501 | 22 | 1 |  |  |
| &nbsp;&nbsp;DrawClear | 524 | 10 | 1 |  |  |
| &nbsp;&nbsp;DrawEng | 535 | 12 | 1 |  |  |
| &nbsp;&nbsp;Draw1Beam | 548 | 20 | 1 |  |  |
| &nbsp;&nbsp;DrawBeams | 569 | 14 | 1 |  |  |
| &nbsp;&nbsp;Draw1Torp | 584 | 20 | 1 |  |  |
| &nbsp;&nbsp;DrawTorps | 605 | 15 | 1 |  |  |
| &nbsp;&nbsp;WriteHull | 621 | 13 | 1 |  |  |
| &nbsp;&nbsp;WriteEng | 635 | 16 | 1 |  |  |
| &nbsp;&nbsp;WriteBeam | 652 | 16 | 1 |  |  |
| &nbsp;&nbsp;WriteTorp | 669 | 16 | 1 |  |  |
| &nbsp;&nbsp;WriteCur | 686 | 9 | 1 |  |  |
| &nbsp;&nbsp;WriteAll | 696 | 36 | 1 |  |  |
| &nbsp;&nbsp;WriteClone | 733 | 12 | 1 |  |  |
| &nbsp;&nbsp;WriteCost | 746 | 23 | 1 |  |  |
| &nbsp;&nbsp;ClearBeams | 770 | 4 | 1 |  |  |
| &nbsp;&nbsp;ClearTorps | 775 | 4 | 1 |  |  |
| &nbsp;&nbsp;GetShip | 780 | 42 | 1 |  |  |
| &nbsp;&nbsp;GetBldVal | 823 | 22 | 1 |  |  |
| &nbsp;&nbsp;PlsLimitNote | 849 | 18 | 1 |  |  |
| &nbsp;&nbsp;WriteCalculation | 868 | 196 | 1 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;NumStr | 878 | 7 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;WriteCalcStr | 885 | 9 | 2 |  |  |
| &nbsp;&nbsp;WriteBuild | 1065 | 27 | 1 |  |  |
| &nbsp;&nbsp;SpendResources | 1093 | 21 | 1 |  |  |
| &nbsp;&nbsp;BuildPart | 1115 | 53 | 1 |  |  |
| &nbsp;&nbsp;ConfirmBuild | 1169 | 12 | 1 |  |  |
| &nbsp;&nbsp;BuildShip | 1182 | 84 | 1 |  |  |
| &nbsp;&nbsp;CancelBuild | 1267 | 45 | 1 |  |  |
| &nbsp;&nbsp;DrawHdr | 1313 | 24 | 1 |  |  |
| &nbsp;&nbsp;DrawFirst | 1338 | 53 | 1 |  |  |
| &nbsp;&nbsp;HSee | 1393 | 15 | 1 |  |  |
| &nbsp;&nbsp;ShowAllHullfuncs | 1409 | 11 | 1 |  |  |
| ViewMove | 1425 | 17 | 0 |  |  |
| HdrKey | 1444 | 49 | 0 |  |  |
| PretendBase | 1659 | 4 | 0 |  |  |
| PretendBuild | 1664 | 231 | 0 |  |  |
| &nbsp;&nbsp;RaceLine | 1686 | 17 | 1 |  |  |
| &nbsp;&nbsp;ChooseOneRace | 1704 | 47 | 1 |  |  |
| RunHost | 1899 | 1650 | 0 |  |  |
| &nbsp;&nbsp;_UnderTow | 2061 | 13 | 1 |  |  |
| &nbsp;&nbsp;SimIntercept | 2082 | 29 | 1 |  |  |
| &nbsp;&nbsp;TowPhase | 2116 | 306 | 1 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Grav | 2125 | 4 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;CanTow | 2130 | 8 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Way | 2139 | 4 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;AllyShips | 2144 | 6 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Load | 2152 | 8 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Strength | 2162 | 17 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Resist | 2181 | 32 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Try_ | 2215 | 22 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;NuStop | 2239 | 42 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;TowThem | 2283 | 45 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Better | 2329 | 14 | 2 |  |  |
| PretendHost | 3550 | 104 | 0 |  |  |
| showPlanetorNot | 3655 | 26 | 0 |  |  |
| ShowForecast | 3682 | 4 | 0 |  |  |
| ShowPlanetNextTurn | 3687 | 4 | 0 |  |  |
| GetPillage | 3692 | 4 | 0 |  |  |
| FcastStr | 3699 | 4 | 0 |  |  |
| PretendHostAnywhere | 3704 | 347 | 0 |  |  |
| ShowShips | 4054 | 298 | 0 |  |  |
| &nbsp;&nbsp;DrawMark | 4068 | 31 | 1 |  |  |
| &nbsp;&nbsp;MarkOffsetY | 4099 | 8 | 1 |  |  |
| &nbsp;&nbsp;ShipIsHere2 | 4107 | 6 | 1 |  |  |
| &nbsp;&nbsp;UnderTow | 4113 | 13 | 1 |  |  |
| &nbsp;&nbsp;GoToShipXYSorted | 4127 | 12 | 1 |  |  |
| ShowShipsNextTurn | 4354 | 119 | 0 |  |  |
| MineSim | 4474 | 381 | 0 |  |  |
| &nbsp;&nbsp;MineSimDecay | 4494 | 12 | 1 |  |  |
| ShowMineSim | 4856 | 32 | 0 |  |  |

## vpa64/src/vpa/config.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| AddColorProfile | 219 | 14 | 0 | ja | 100 % |
| InitColorProfiles | 234 | 18 | 0 | ja | 100 % |
| AssignRaceColors | 253 | 8 | 0 | ja | 100 % |
| ParseCost | 263 | 66 | 0 | ja |  |
| PHostDefaults73 | 339 | 25 | 0 | ja | 100 % |
| &nbsp;&nbsp;F | 340 | 3 | 1 | ja | 100 % |
| PHostFinal73 | 365 | 17 | 0 | ja | 100 % |
| PHostKey73 | 383 | 87 | 0 | ja |  |
| &nbsp;&nbsp;YN | 386 | 5 | 1 | ja |  |
| &nbsp;&nbsp;GA | 391 | 9 | 1 | ja |  |
| &nbsp;&nbsp;GB | 400 | 9 | 1 | ja |  |
| ReadConfigFile | 471 | 334 | 0 |  |  |
| &nbsp;&nbsp;YesNo | 480 | 5 | 1 |  |  |
| &nbsp;&nbsp;GetArray | 485 | 10 | 1 |  |  |
| &nbsp;&nbsp;GetWraparoundRectangle | 495 | 18 | 1 |  |  |
| &nbsp;&nbsp;GetColorProfile | 514 | 10 | 1 |  |  |
| WriteHConfig | 808 | 69 | 0 |  |  |
| WriteDConfig | 878 | 23 | 0 |  |  |
| WriteRConfig | 902 | 18 | 0 |  |  |
| ReadMIT | 921 | 119 | 0 |  |  |
| &nbsp;&nbsp;NuMission | 930 | 13 | 1 |  |  |
| FinishColorSetup | 1041 | 40 | 0 |  |  |
| ReadConfig1 | 1082 | 15 | 0 |  |  |
| ReadConfig2 | 1098 | 13 | 0 |  |  |
| InitHullFunc | 1155 | 156 | 0 |  |  |
| &nbsp;&nbsp;Warning | 1171 | 5 | 1 |  |  |
| &nbsp;&nbsp;BadValue | 1176 | 5 | 1 |  |  |
| &nbsp;&nbsp;ClearInit | 1181 | 4 | 1 |  |  |
| &nbsp;&nbsp;DefaultInit | 1185 | 5 | 1 |  |  |
| &nbsp;&nbsp;CheckAllow | 1190 | 35 | 1 |  |  |
| InitHullFunc | 1312 | 4 | 0 |  |  |

## vpa64/src/vpa/configio.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| CConfigIO.Init | 32 | 4 | 0 | ja | 100 % |
| CConfigIO.Match | 38 | 3 | 0 | ja |  |
| CConfigIO.Assign | 43 | 3 | 0 | ja |  |
| CConfigIO.Write | 48 | 3 | 0 | ja |  |
| CConfigIO.WriteConfig | 52 | 44 | 0 | ja |  |
| CConfigIO.ReadConfig | 97 | 33 | 0 | ja | 42 % |

## vpa64/src/vpa/details.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| ExplainPlanet | 17 | 56 | 0 | ja |  |
| ExplainShip | 74 | 60 | 0 | ja |  |
| &nbsp;&nbsp;L | 81 | 4 | 1 | ja |  |
| ExplainMines | 135 | 3 | 0 | ja |  |
| ExplainIons | 139 | 3 | 0 | ja |  |
| ExplainWormhole | 143 | 56 | 0 | ja |  |
| &nbsp;&nbsp;L | 149 | 4 | 1 | ja |  |
| DetailedInfo | 200 | 25 | 0 | ja |  |

## vpa64/src/vpa/extfeat.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| TestSound | 256 | 10 | 0 | ja |  |
| TestChar | 267 | 7 | 0 | ja |  |
| CheckClone | 275 | 23 | 0 | ja | 82 % |
| DrawCredits | 299 | 7 | 0 | ja | 100 % |
| InitWarning | 307 | 6 | 0 | ja |  |
| CGExtCHappyChange | 318 | 19 | 0 | ja | 100 % |
| TRound | 339 | 13 | 0 | ja | 50 % |
| DecayMineUnits | 354 | 9 | 0 | ja | 100 % |
| AgedMineUnits | 368 | 12 | 0 | ja | 91 % |
| MineRadius | 381 | 10 | 0 | ja | 100 % |
| CGExtNHappyChange | 396 | 19 | 0 | ja | 100 % |
| ExtFeatPlanetIncome | 417 | 39 | 0 | ja | 76 % |
| DrawCheckMark | 466 | 9 | 0 | ja | 100 % |
| DrawCommonItem | 476 | 7 | 0 | ja | 100 % |
| DrawPlanetItem | 484 | 63 | 0 | ja | 91 % |
| DrawTeleportItem | 548 | 65 | 0 | ja | 73 % |
| DrawBaseItem | 614 | 47 | 0 | ja | 84 % |
| DrawShipItem | 662 | 37 | 0 | ja | 87 % |
| DrawItem | 700 | 8 | 0 | ja | 100 % |
| DrawCursor | 709 | 9 | 0 | ja | 100 % |
| ClearArea | 719 | 4 | 0 | ja | 100 % |
| ItemCount | 724 | 28 | 0 | ja | 100 % |
| DrawChoice | 753 | 12 | 0 | ja | 100 % |
| DrawItems | 766 | 58 | 0 | ja | 94 % |
| ItemAt | 825 | 51 | 0 | ja | 62 % |
| SetActList | 877 | 13 | 0 | ja | 80 % |
| GetActList | 891 | 11 | 0 | ja |  |
| ShowQAOverview | 903 | 140 | 0 | ja | 40 % |
| ShowConnections | 1048 | 27 | 0 | ja | 97 % |
| DrawConnections | 1078 | 69 | 0 | ja | 53 % |
| ResRecClear | 1152 | 40 | 0 | ja | 100 % |
| DisposeStats | 1193 | 11 | 0 | ja | 80 % |
| GetStat | 1206 | 9 | 0 | ja | 88 % |
| GetPrevStat | 1216 | 10 | 0 | ja | 78 % |
| GetClosestStat | 1227 | 14 | 0 | ja |  |
| AddStat | 1242 | 33 | 0 | ja | 44 % |
| SupplyProduction | 1276 | 17 | 0 | ja | 89 % |
| NPopulationLimit | 1294 | 22 | 0 | ja | 100 % |
| NativeGrowth | 1317 | 51 | 0 | ja | 100 % |
| CPopulationLimit | 1370 | 35 | 0 | ja | 79 % |
| ColonistGrowth | 1406 | 119 | 0 | ja | 68 % |
| CountResources | 1526 | 88 | 0 | ja | 100 % |
| &nbsp;&nbsp;CalcMining | 1535 | 7 | 1 | ja | 88 % |
| InitOwnStatData | 1615 | 25 | 0 | ja | 85 % |
| NotesFit | 1656 | 29 | 0 |  |  |
| StatsFit | 1686 | 20 | 0 |  |  |
| PtrWidth | 1708 | 12 | 0 |  |  |
| PtrFileDamaged | 1722 | 12 | 0 |  |  |
| KeepDamaged | 1736 | 24 | 0 |  |  |
| SelectStatData | 1761 | 25 | 0 |  |  |
| SaveStatData | 1787 | 19 | 0 |  |  |
| ClearStatList | 1807 | 7 | 0 |  |  |
| ToggleStatValue | 1815 | 15 | 0 |  |  |
| DrawHistory | 1831 | 171 | 0 |  |  |
| &nbsp;&nbsp;GetValue | 1846 | 38 | 1 |  |  |
| &nbsp;&nbsp;GetValueName | 1884 | 36 | 1 |  |  |
| WriteResourceStats | 2005 | 257 | 0 |  |  |
| &nbsp;&nbsp;Clr | 2020 | 8 | 1 |  |  |
| &nbsp;&nbsp;DrawFirst | 2029 | 16 | 1 |  |  |
| &nbsp;&nbsp;DrawStatLine | 2046 | 27 | 1 |  |  |
| CheckSender | 2274 | 13 | 0 |  |  |
| ExtFeatParseData | 2288 | 64 | 0 |  |  |
| &nbsp;&nbsp;GetNumber | 2297 | 13 | 1 |  |  |
| ChooseReceivers | 2353 | 7 | 0 |  |  |
| ExtFeatTransmitDataEncoded | 2361 | 37 | 0 |  |  |
| ExtFeatTransmitData | 2399 | 7 | 0 |  |  |
| ExtFeatTransmitDataChoose | 2407 | 6 | 0 |  |  |
| TransmitObjectTo | 2414 | 53 | 0 |  |  |
| OpenText | 2486 | 16 | 0 |  |  |
| CloseText | 2503 | 4 | 0 |  |  |
| HandleDXCSubscriptions | 2508 | 70 | 0 |  |  |
| &nbsp;&nbsp;HandleFile | 2512 | 60 | 1 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;GetId | 2519 | 8 | 2 |  |  |
| DisposeBC | 2584 | 15 | 0 |  |  |
| GetLastBCLine | 2600 | 9 | 0 |  |  |
| InitBC | 2610 | 14 | 0 |  |  |
| ReCalcDecay | 2625 | 8 | 0 |  |  |
| ReCalcPlanet | 2634 | 40 | 0 |  |  |
| RecalcBC | 2675 | 44 | 0 |  |  |
| AppendBCLine | 2721 | 18 | 0 |  |  |
| BCChangeOwner | 2740 | 11 | 0 |  |  |
| BCAcceptPln | 2752 | 13 | 0 |  |  |
| BCDump | 2766 | 63 | 0 |  |  |
| BCFile | 2830 | 71 | 0 |  |  |
| &nbsp;&nbsp;ClearKeyArea | 2837 | 4 | 1 |  |  |
| &nbsp;&nbsp;WriteFName | 2841 | 6 | 1 |  |  |
| &nbsp;&nbsp;AskYN | 2847 | 5 | 1 |  |  |
| BCStratToolStructures | 2902 | 51 | 0 |  |  |
| BCStratToolTax | 2954 | 35 | 0 |  |  |
| CGColGrow | 2990 | 7 | 0 |  |  |
| BCStratBorgGrowthOptimized | 2998 | 65 | 0 |  |  |
| BCStratBorgConstantTax | 3064 | 59 | 0 |  |  |
| BCStratGrowthOptimized | 3124 | 70 | 0 |  |  |
| BCStratConstantTax | 3195 | 60 | 0 |  |  |
| Borgculator | 3256 | 408 | 0 |  |  |
| &nbsp;&nbsp;SetOwner | 3275 | 32 | 1 |  |  |
| &nbsp;&nbsp;SetStrategy | 3308 | 33 | 1 |  |  |
| &nbsp;&nbsp;SetPercent | 3342 | 38 | 1 |  |  |
| &nbsp;&nbsp;SetValue | 3381 | 45 | 1 |  |  |
| &nbsp;&nbsp;SetIntValue | 3427 | 9 | 1 |  |  |
| &nbsp;&nbsp;Clr | 3437 | 6 | 1 |  |  |
| &nbsp;&nbsp;DrawFirst | 3444 | 43 | 1 |  |  |
| &nbsp;&nbsp;DrawBCLines | 3488 | 56 | 1 |  |  |
| ClearNote | 3669 | 7 | 0 |  |  |
| CopyNote | 3677 | 8 | 0 |  |  |
| CreateNote | 3686 | 10 | 0 |  |  |
| GetItemNotesRoot | 3697 | 12 | 0 |  |  |
| DisposeNotes | 3710 | 18 | 0 |  |  |
| GetItemNotes | 3729 | 24 | 0 |  |  |
| GetNote | 3754 | 15 | 0 |  |  |
| SetNote | 3770 | 23 | 0 |  |  |
| SaveNotes | 3794 | 48 | 0 |  |  |
| LoadNotes | 3843 | 51 | 0 |  |  |
| HasNote | 3896 | 18 | 0 |  |  |
| DrawNoteIcon | 3915 | 12 | 0 |  |  |
| DrawNoteScreen | 3928 | 8 | 0 |  |  |
| ClearKeyArea | 3937 | 4 | 0 |  |  |
| ClearNoteArea | 3942 | 5 | 0 |  |  |
| WriteLine | 3948 | 11 | 0 |  |  |
| AskYN | 3960 | 6 | 0 |  |  |
| EditNote | 3967 | 161 | 0 |  |  |
| &nbsp;&nbsp;DrawCursor | 3975 | 10 | 1 |  |  |
| &nbsp;&nbsp;WrLine | 3985 | 4 | 1 |  |  |
| &nbsp;&nbsp;CutLine | 3989 | 17 | 1 |  |  |
| &nbsp;&nbsp;DeleteLine | 4006 | 11 | 1 |  |  |
| NoteHeaderPlanet | 4130 | 48 | 0 |  |  |
| NoteHeaderShip | 4179 | 31 | 0 |  |  |
| DrawNote | 4211 | 30 | 0 |  |  |
| ShowNote | 4242 | 80 | 0 |  |  |
| InStorm | 4326 | 16 | 0 |  |  |
| IonFcMove | 4358 | 7 | 0 |  |  |
| IonFcGetCenters | 4366 | 23 | 0 |  |  |
| IonFcDraw | 4390 | 39 | 0 |  |  |
| IonForecastHost | 4430 | 23 | 0 |  |  |
| SetIonStormColors | 4454 | 82 | 0 |  |  |
| EscapeShip | 4547 | 106 | 0 |  |  |
| &nbsp;&nbsp;Say | 4555 | 6 | 1 |  |  |
| IonFixShip | 4654 | 33 | 0 |  |  |
| IonStormWayPoint | 4688 | 161 | 0 |  |  |
| &nbsp;&nbsp;CompensateDrag | 4703 | 5 | 1 |  |  |
| &nbsp;&nbsp;Drag | 4709 | 5 | 1 |  |  |
| &nbsp;&nbsp;HandleStorm | 4715 | 66 | 1 |  |  |
| CalcShipCosts | 4854 | 26 | 0 |  |  |
| GetScoringMethod | 4881 | 7 | 0 |  |  |
| GetShipScoreEmpty | 4889 | 24 | 0 |  |  |
| GetShipScoreCargo | 4914 | 31 | 0 |  |  |
| GetShipScoreTotal | 4946 | 19 | 0 |  |  |
| GetShipScoreCurrent | 4966 | 33 | 0 |  |  |
| InitFleetReport | 5003 | 16 | 0 |  |  |
| SortFleet | 5020 | 62 | 0 |  |  |
| DrawPic | 5083 | 8 | 0 |  |  |
| ShowFleetReport | 5092 | 248 | 0 |  |  |
| &nbsp;&nbsp;DrawFirst | 5108 | 8 | 1 |  |  |
| &nbsp;&nbsp;DrawShipXY | 5117 | 38 | 1 |  |  |
| &nbsp;&nbsp;DrawFleet | 5156 | 125 | 1 |  |  |
| ResetDummyShip | 5344 | 35 | 0 |  |  |
| InitConnectionData | 5380 | 21 | 0 |  |  |
| DisposeConnectionData | 5402 | 10 | 0 |  |  |
| BuildConnectionData | 5413 | 96 | 0 |  |  |
| &nbsp;&nbsp;AddNeighbor | 5417 | 9 | 1 |  |  |
| &nbsp;&nbsp;TimeToTravel | 5427 | 20 | 1 |  |  |
| &nbsp;&nbsp;IsConnected | 5448 | 28 | 1 |  |  |
| IsNeighbor | 5510 | 11 | 0 |  |  |
| DrawTerritory | 5522 | 82 | 0 |  |  |
| &nbsp;&nbsp;DistAbs2Scr | 5530 | 4 | 1 |  |  |
| &nbsp;&nbsp;DistScr2Abs | 5534 | 4 | 1 |  |  |
| &nbsp;&nbsp;PlanetDist2 | 5538 | 5 | 1 |  |  |
| &nbsp;&nbsp;DrawPlanet | 5543 | 51 | 1 |  |  |
| ExtFeatKeyHook | 5608 | 67 | 0 |  |  |
| ExtFeatInfoDisplayHook | 5676 | 52 | 0 |  |  |
| ExtFeatChangeDataHook | 5729 | 9 | 0 |  |  |
| ExtFeatStartVPAHook | 5739 | 8 | 0 |  |  |
| ExtFeatQuitVPAHook | 5748 | 5 | 0 |  |  |
| ExtFeatDrawMapBeginHook | 5754 | 21 | 0 |  |  |
| ExtFeatDrawMapEndHook | 5776 | 3 | 0 |  |  |
| CGExtOpenGraphHook | 5780 | 15 | 0 |  |  |
| ExtFeatSaveAllHook | 5796 | 5 | 0 |  |  |
| ExtFeatReadConfigFileHook | 5803 | 67 | 0 |  |  |
| &nbsp;&nbsp;YesNo | 5813 | 5 | 1 |  |  |
| VictoryFromMessage | 5873 | 27 | 0 |  |  |
| ExtFeatReadMessagesHook | 5901 | 21 | 0 |  |  |
| ExtFeatReadDataHook | 5923 | 8 | 0 |  |  |
| ExtFeatBuildingWriteCalcHook | 5932 | 16 | 0 |  |  |
| ExtFeatUnpackRSTEndHook | 5949 | 6 | 0 |  |  |

## vpa64/src/vpa/ini.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| ini_init_vpa | 97 | 31 | 0 | ja | 100 % |
| ini_add | 130 | 25 | 0 | ja | 56 % |
| ini_showmenu | 156 | 130 | 0 | ja |  |
| ini_initialized | 287 | 13 | 0 | ja |  |
| ini_issection | 301 | 15 | 0 | ja | 100 % |
| ini_findmissing | 317 | 14 | 0 | ja | 82 % |
| ini_valuestr | 332 | 11 | 0 | ja |  |
| ini_getvalue | 344 | 26 | 0 | ja | 48 % |
| ini_copy | 371 | 26 | 0 | ja | 54 % |
| ini_equal | 398 | 18 | 0 | ja | 38 % |
| ini_free | 417 | 9 | 0 | ja | 54 % |
| ini_checkchanged | 427 | 40 | 0 | ja | 82 % |
| ini_readentry | 468 | 39 | 0 | ja | 89 % |
| ini_save | 508 | 114 | 0 | ja | 59 % |
| GetIniFile | 623 | 9 | 0 | ja | 81 % |
| ini_read | 633 | 23 | 0 | ja | 100 % |
| Check_VPAHelp | 657 | 23 | 0 | ja | 82 % |
| ini_resetstate | 681 | 11 | 0 | ja | 100 % |
| ini_initialize | 693 | 9 | 0 | ja | 100 % |

## vpa64/src/vpa/messages.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| IsKilled | 136 | 7 | 0 | ja |  |
| AddKillfile | 145 | 18 | 0 | ja |  |
| RemoveKillfile | 165 | 16 | 0 | ja |  |
| MessageIsKilled | 182 | 5 | 0 | ja | 100 % |
| MessageSubject | 188 | 50 | 0 | ja |  |
| GenerateKillfile | 243 | 42 | 0 | ja | 69 % |
| CMessageConfigIO.Match | 292 | 7 | 0 | ja |  |
| CMessageConfigIO.Assign | 300 | 4 | 0 | ja |  |
| CMessageConfigIO.Write | 305 | 12 | 0 | ja |  |
| ReadKillFile | 319 | 6 | 0 | ja | 100 % |
| WriteKillfile | 329 | 6 | 0 | ja |  |
| DetermineSender | 336 | 21 | 0 | ja | 62 % |
| ReadMessage | 358 | 33 | 0 | ja | 97 % |
| PackMessage | 392 | 15 | 0 | ja | 100 % |
| WriteMessage | 408 | 24 | 0 | ja | 95 % |
| OpenMsgFile | 433 | 21 | 0 | ja | 54 % |
| MsgSpace | 455 | 15 | 0 | ja |  |
| Find1stOMsg | 471 | 16 | 0 | ja | 100 % |
| DrawMsgMark | 488 | 13 | 0 | ja | 86 % |
| NNStr | 502 | 8 | 0 | ja | 100 % |
| WriteMsgLine | 511 | 14 | 0 | ja | 100 % |
| DrawMsgRectangle | 526 | 6 | 0 | ja | 100 % |
| DrawMsgScreen | 533 | 7 | 0 | ja | 100 % |
| ClearKeyArea | 541 | 4 | 0 | ja | 100 % |
| ClearMsgArea | 546 | 5 | 0 | ja | 100 % |
| WriteFName | 552 | 6 | 0 | ja | 100 % |
| AskYN | 559 | 5 | 0 | ja | 100 % |
| WriteLine | 565 | 28 | 0 | ja | 100 % |
| &nbsp;&nbsp;HighLight | 571 | 13 | 1 | ja | 100 % |
| WriteOMsgHeader | 594 | 21 | 0 | ja | 77 % |
| DrawMessage | 616 | 75 | 0 | ja | 100 % |
| &nbsp;&nbsp;WriteKey | 621 | 11 | 1 | ja | 100 % |
| EditMessage | 692 | 161 | 0 | ja | 100 % |
| &nbsp;&nbsp;DrawCursor | 700 | 8 | 1 | ja | 100 % |
| &nbsp;&nbsp;WrLine | 708 | 4 | 1 | ja | 100 % |
| &nbsp;&nbsp;CutLine | 712 | 17 | 1 | ja |  |
| &nbsp;&nbsp;DeleteLine | 729 | 11 | 1 | ja |  |
| ChooseRaces | 854 | 78 | 0 | ja | 100 % |
| &nbsp;&nbsp;DrawRace | 859 | 11 | 1 | ja | 89 % |
| AddMessage | 933 | 37 | 0 | ja | 61 % |
| SaveMessage | 971 | 20 | 0 | ja |  |
| LoadMessage | 992 | 112 | 0 | ja |  |
| &nbsp;&nbsp;ReadBlock | 1002 | 6 | 1 | ja |  |
| &nbsp;&nbsp;ReadChar | 1008 | 13 | 1 | ja |  |
| &nbsp;&nbsp;ReadTextWindow | 1021 | 23 | 1 | ja |  |
| NewMessage | 1105 | 74 | 0 | ja | 53 % |
| DeleteMessage | 1180 | 32 | 0 | ja |  |
| FileMessage | 1213 | 53 | 0 | ja | 22 % |
| GetVCR | 1267 | 17 | 0 | ja | 67 % |
| NuVcrRules | 1287 | 26 | 0 | ja | 82 % |
| GetVCRMessage | 1314 | 86 | 0 | ja | 100 % |
| &nbsp;&nbsp;VTLine | 1323 | 7 | 1 | ja | 100 % |
| &nbsp;&nbsp;VTResult | 1330 | 6 | 1 | ja |  |
| GetRptMessage | 1404 | 52 | 0 | ja |  |
| &nbsp;&nbsp;AddL | 1408 | 4 | 1 | ja |  |
| &nbsp;&nbsp;ShipStr | 1412 | 9 | 1 | ja |  |
| &nbsp;&nbsp;PlanStr | 1421 | 7 | 1 | ja |  |
| GetMessage | 1457 | 33 | 0 | ja | 68 % |
| CheckObj | 1491 | 47 | 0 | ja | 65 % |
| ViewVCR | 1539 | 101 | 0 | ja | 78 % |
| CheckPVCR | 1641 | 27 | 0 | ja | 68 % |
| ViewMessages | 1669 | 176 | 0 | ja | 100 % |
| &nbsp;&nbsp;NextMsg | 1677 | 12 | 1 | ja | 100 % |
| CheckPHOSTMessage | 1846 | 52 | 0 | ja | 100 % |
| &nbsp;&nbsp;AddLine | 1850 | 5 | 1 | ja | 100 % |
| CheckWinPlanMess | 1899 | 67 | 0 | ja | 38 % |
| StoreWinPlanMess | 1967 | 60 | 0 | ja | 37 % |
| EncodeObject | 2028 | 9 | 0 | ja |  |
| TransmitObject | 2038 | 83 | 0 | ja |  |
| CloseMessageFile | 2123 | 4 | 0 | ja |  |
| ChatAddOut | 2129 | 11 | 0 | ja |  |
| ChatOutCount | 2141 | 12 | 0 | ja |  |
| Trim2 | 2154 | 8 | 0 | ja |  |
| ChatOutRead | 2165 | 26 | 0 | ja |  |

## vpa64/src/vpa/msgread.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| DecodeObject | 145 | 7 | 0 | ja |  |
| TransferWildMatch | 158 | 21 | 0 | ja |  |
| IsSafeTransferName | 180 | 30 | 0 | ja |  |
| ReadMessages | 211 | 2263 | 0 | ja | 100 % |
| &nbsp;&nbsp;Warning | 263 | 8 | 1 | ja | 100 % |
| &nbsp;&nbsp;GetLinePos | 272 | 64 | 1 | ja | 61 % |
| &nbsp;&nbsp;GetNumber | 337 | 13 | 1 | ja | 94 % |
| &nbsp;&nbsp;GetName | 351 | 11 | 1 | ja |  |
| &nbsp;&nbsp;GetShipName | 363 | 11 | 1 | ja |  |
| &nbsp;&nbsp;GetRace | 375 | 15 | 1 | ja | 80 % |
| &nbsp;&nbsp;GetNRace | 391 | 13 | 1 | ja |  |
| &nbsp;&nbsp;HeaderPlanetMatches | 407 | 13 | 1 | ja |  |
| &nbsp;&nbsp;GetPlanet | 421 | 19 | 1 | ja |  |
| &nbsp;&nbsp;GetWeb | 441 | 6 | 1 | ja | 100 % |
| &nbsp;&nbsp;GetActivity | 448 | 9 | 1 | ja | 91 % |
| &nbsp;&nbsp;GetStable | 458 | 9 | 1 | ja |  |
| &nbsp;&nbsp;GetYN | 468 | 6 | 1 | ja |  |
| &nbsp;&nbsp;GetRates | 475 | 14 | 1 | ja |  |
| &nbsp;&nbsp;GetPBP | 490 | 20 | 1 | ja | 78 % |
| &nbsp;&nbsp;CheckSender | 511 | 11 | 1 | ja |  |
| &nbsp;&nbsp;GetObject | 523 | 21 | 1 | ja |  |
| &nbsp;&nbsp;GetData | 545 | 81 | 1 | ja |  |
| &nbsp;&nbsp;FindVCR | 627 | 41 | 1 | ja |  |
| &nbsp;&nbsp;KeepMark | 669 | 49 | 1 | ja | 61 % |
| &nbsp;&nbsp;CheckCRC | 719 | 21 | 1 | ja | 90 % |
| &nbsp;&nbsp;CheckMessageCRC | 741 | 15 | 1 | ja | 100 % |
| &nbsp;&nbsp;CheckVcrCRC | 757 | 7 | 1 | ja | 100 % |
| &nbsp;&nbsp;MergeMessage | 765 | 40 | 1 | ja |  |
| &nbsp;&nbsp;MergeVCRs | 806 | 48 | 1 | ja |  |
| &nbsp;&nbsp;WriteHConfigTxt | 855 | 16 | 1 | ja |  |
| &nbsp;&nbsp;PurgeUtilData | 872 | 42 | 1 | ja | 88 % |
| &nbsp;&nbsp;PrepareUtilData | 915 | 33 | 1 | ja | 96 % |
| &nbsp;&nbsp;FinishUtilData | 949 | 15 | 1 | ja | 100 % |
| &nbsp;&nbsp;StoreUtilData | 966 | 27 | 1 | ja | 100 % |
| &nbsp;&nbsp;&nbsp;&nbsp;StoreRecord | 973 | 6 | 2 | ja |  |
| &nbsp;&nbsp;InitRec | 994 | 28 | 1 | ja | 74 % |
| &nbsp;&nbsp;InitRecU | 1023 | 6 | 1 | ja | 100 % |
| &nbsp;&nbsp;StoreRecGen | 1031 | 156 | 1 | ja | 35 % |
| &nbsp;&nbsp;StoreRecU | 1189 | 4 | 1 | ja | 100 % |
| &nbsp;&nbsp;StoreRec | 1195 | 15 | 1 | ja | 100 % |
| &nbsp;&nbsp;CheckMsgObj | 1211 | 28 | 1 | ja | 100 % |
| &nbsp;&nbsp;WriteFile | 1240 | 48 | 1 | ja |  |
| &nbsp;&nbsp;ReadUtilA3 | 1293 | 281 | 1 | ja | 100 % |
| &nbsp;&nbsp;&nbsp;&nbsp;UStr | 1303 | 10 | 2 | ja |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Rd | 1313 | 7 | 2 | ja |  |
| &nbsp;&nbsp;&nbsp;&nbsp;SetDamage | 1320 | 7 | 2 | ja |  |
| &nbsp;&nbsp;&nbsp;&nbsp;IsExec | 1327 | 10 | 2 | ja |  |
| &nbsp;&nbsp;&nbsp;&nbsp;LFWrite | 1337 | 38 | 2 | ja |  |
| &nbsp;&nbsp;ReadUtilData | 1575 | 489 | 1 | ja | 100 % |
| &nbsp;&nbsp;&nbsp;&nbsp;BlockRead | 1643 | 10 | 2 | ja | 67 % |
| &nbsp;&nbsp;CheckIMSN | 2065 | 27 | 1 |  |  |
| &nbsp;&nbsp;MakeMCRC | 2093 | 10 | 1 |  |  |
| &nbsp;&nbsp;MakeVCRC | 2104 | 15 | 1 |  |  |

## vpa64/src/vpa/phdiplo.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| IIFStr | 47 | 4 | 0 | ja |  |
| LoadRaceNames | 59 | 13 | 0 | ja | 100 % |
| RShort | 73 | 9 | 0 | ja | 69 % |
| RAdj | 83 | 9 | 0 | ja |  |
| Title | 93 | 14 | 0 | ja | 100 % |
| Leave | 108 | 11 | 0 | ja | 83 % |
| CanEdit | 120 | 4 | 0 | ja | 100 % |
| DropCmd | 128 | 13 | 0 | ja |  |
| ReadAllianceCommands | 143 | 42 | 0 | ja | 18 % |
| GenAllianceString | 187 | 17 | 0 | ja |  |
| SendAllianceCommands | 207 | 33 | 0 | ja |  |
| HostAlliances | 242 | 10 | 0 | ja | 88 % |
| ReadTAlliance | 255 | 18 | 0 | ja | 47 % |
| SendTAlliance | 274 | 14 | 0 | ja |  |
| THostAllyFCodes | 289 | 12 | 0 | ja |  |
| RenameRace | 304 | 34 | 0 | ja |  |
| PHostDiplomacy | 341 | 250 | 0 | ja | 100 % |
| &nbsp;&nbsp;MineCh | 353 | 6 | 1 | ja | 62 % |
| &nbsp;&nbsp;WebColor | 363 | 7 | 1 |  |  |
| &nbsp;&nbsp;DrawRow | 371 | 59 | 1 |  |  |
| &nbsp;&nbsp;DrawFoot | 431 | 32 | 1 |  |  |
| &nbsp;&nbsp;DrawAll | 464 | 17 | 1 |  |  |
| &nbsp;&nbsp;SetLvl | 482 | 39 | 1 |  |  |
| &nbsp;&nbsp;RemoteDefault | 522 | 13 | 1 |  |  |
| THostDiplomacy | 594 | 109 | 0 |  |  |
| &nbsp;&nbsp;DrawRow | 606 | 23 | 1 |  |  |
| &nbsp;&nbsp;DrawAll | 630 | 32 | 1 |  |  |
| ClassicDiplomacy | 704 | 5 | 0 |  |  |
| FillTempl | 746 | 23 | 0 |  |  |
| PickTemplate | 770 | 33 | 0 |  |  |
| &nbsp;&nbsp;Draw | 773 | 15 | 1 |  |  |
| PHostCommandList | 804 | 122 | 0 |  |  |
| &nbsp;&nbsp;Collect | 813 | 16 | 1 |  |  |
| &nbsp;&nbsp;Draw | 830 | 26 | 1 |  |  |
| &nbsp;&nbsp;AddLine | 857 | 15 | 1 |  |  |
| &nbsp;&nbsp;Input | 873 | 11 | 1 |  |  |
| FCAdd | 942 | 25 | 0 |  |  |
| FCLoad | 968 | 55 | 0 |  |  |
| &nbsp;&nbsp;TryOpen | 974 | 14 | 1 |  |  |
| SameCI | 1024 | 4 | 0 |  |  |
| FCNuSet | 1030 | 15 | 0 |  |  |
| FCIsSpecial | 1046 | 14 | 0 |  |  |
| FCAllowedRandom | 1062 | 10 | 0 |  |  |
| FCRaceOK | 1074 | 19 | 0 |  |  |
| FCHas | 1095 | 10 | 0 |  |  |
| FCHostOK | 1106 | 7 | 0 |  |  |
| RegRestricted | 1115 | 6 | 0 |  |  |
| FCFind | 1122 | 10 | 0 |  |  |
| FCRegOnly | 1133 | 9 | 0 |  |  |
| FCRegWarning | 1143 | 7 | 0 |  |  |
| FCDesc | 1151 | 17 | 0 |  |  |
| FCPick | 1169 | 104 | 0 |  |  |
| &nbsp;&nbsp;Draw | 1180 | 29 | 1 |  |  |
| WinTrailerKeys | 1281 | 42 | 0 |  |  |
| &nbsp;&nbsp;Advance | 1287 | 4 | 1 |  |  |
| &nbsp;&nbsp;Rnd16 | 1291 | 5 | 1 |  |  |
| &nbsp;&nbsp;RndMax | 1296 | 5 | 1 |  |  |

## vpa64/src/vpa/plansim.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| myRND | 75 | 4 | 0 | ja | 100 % |
| max | 80 | 5 | 0 | ja | 100 % |
| min | 85 | 5 | 0 | ja | 100 % |
| maxL | 91 | 5 | 0 | ja | 100 % |
| minL | 96 | 5 | 0 | ja | 100 % |
| MaxMonPlanet | 102 | 6 | 0 | ja | 88 % |
| MaxFonPlanet | 109 | 5 | 0 | ja | 83 % |
| MaxDPonPlanet | 115 | 5 | 0 | ja | 83 % |
| MineMinerals | 121 | 35 | 0 | ja | 78 % |
| SuppliesProduction | 157 | 13 | 0 | ja | 90 % |
| PILL | 171 | 23 | 0 | ja |  |
| ClansIncome | 195 | 10 | 0 | ja | 100 % |
| NativesIncome | 206 | 13 | 0 | ja | 77 % |
| MaxNATonPlanet | 220 | 7 | 0 | ja | 83 % |
| NATgrowth | 228 | 21 | 0 | ja | 84 % |
| NATclimatedeaths | 250 | 28 | 0 | ja | 71 % |
| BaseMaxCOLonPlanet | 279 | 33 | 0 | ja | 60 % |
| MaxCOLonPlanet | 313 | 17 | 0 | ja | 83 % |
| COLgrowth | 331 | 38 | 0 | ja | 75 % |
| COLclimatedeaths | 370 | 31 | 0 | ja | 89 % |
| CHappyChange | 402 | 22 | 0 | ja | 85 % |
| NHappyChange | 425 | 23 | 0 | ja | 83 % |
| NativesAssimilation | 449 | 11 | 0 | ja | 88 % |
| COLdeathsAmorphous | 461 | 12 | 0 | ja | 50 % |
| COLdeathsfighting | 474 | 17 | 0 | ja | 91 % |
| NATdeathsfighting | 492 | 19 | 0 | ja | 100 % |
| OverpopulationSupplLoss | 512 | 16 | 0 | ja | 92 % |
| DoNextTurn | 529 | 107 | 0 | ja | 69 % |
| CopyToMyPlanet | 637 | 35 | 0 | ja | 100 % |
| NStrD | 673 | 4 | 0 | ja | 100 % |
| DrawPlanet | 678 | 118 | 0 | ja | 100 % |
| &nbsp;&nbsp;WriteTaxes | 685 | 6 | 1 | ja | 100 % |
| &nbsp;&nbsp;MaxPlanetStruct | 692 | 9 | 1 | ja | 90 % |
| PlanSimDo | 797 | 737 | 0 | ja | 100 % |
| &nbsp;&nbsp;calc | 811 | 23 | 1 | ja | 35 % |
| &nbsp;&nbsp;DrawShortCuts | 835 | 57 | 1 | ja | 98 % |
| &nbsp;&nbsp;DrawHistory | 893 | 152 | 1 | ja | 96 % |
| &nbsp;&nbsp;ShowForecast | 1046 | 83 | 1 | ja | 95 % |
| &nbsp;&nbsp;DrawFirst | 1130 | 17 | 1 | ja | 100 % |
| &nbsp;&nbsp;ChooseNatRace | 1148 | 17 | 1 | ja |  |
| &nbsp;&nbsp;ChooseNatGov | 1166 | 16 | 1 | ja |  |
| &nbsp;&nbsp;ChooseRace | 1183 | 17 | 1 | ja |  |
| &nbsp;&nbsp;ChooseNumber | 1201 | 15 | 1 | ja |  |

## vpa64/src/vpa/pvcralg.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| MapVCR | 281 | 62 | 0 | ja | 100 % |
| &nbsp;&nbsp;MapSide | 285 | 49 | 1 | ja | 87 % |
| RngSeed | 349 | 4 | 0 | ja | 100 % |
| Random64k | 354 | 6 | 0 | ja | 100 % |
| RandomRange | 361 | 7 | 0 | ja | 100 % |
| RandomRange100 | 369 | 6 | 0 | ja | 100 % |
| RandomRange100LT | 376 | 8 | 0 | ja | 100 % |
| DivRound | 391 | 3 | 0 | ja | 100 % |
| PlayerRace | 395 | 6 | 0 | ja |  |
| EMV | 402 | 11 | 0 | ja | 71 % |
| ComputeBeamHitOdds | 415 | 8 | 0 | ja | 88 % |
| ComputeBeamRechargeRate | 424 | 8 | 0 | ja | 88 % |
| ComputeTorpHitOdds | 433 | 8 | 0 | ja | 88 % |
| ComputeTubeRechargeRate | 442 | 8 | 0 | ja | 88 % |
| ComputeBayRechargeRate | 451 | 8 | 0 | ja | 88 % |
| SetPhost3 | 461 | 2 | 0 | ja | 100 % |
| SetCapabilities | 464 | 2 | 0 | ja | 100 % |
| InitBattle | 468 | 157 | 0 | ja | 100 % |
| &nbsp;&nbsp;PrepSide | 471 | 112 | 1 | ja | 77 % |
| BeamRecharge | 633 | 11 | 0 | ja | 100 % |
| TorpsRecharge | 645 | 11 | 0 | ja | 100 % |
| FighterRecharge | 657 | 8 | 0 | ja | 100 % |
| MinL | 673 | 2 | 0 | ja | 100 % |
| ComputeShieldDamageS | 676 | 9 | 0 | ja | 83 % |
| ComputeHullDamageS | 686 | 8 | 0 | ja | 83 % |
| ComputeCrewKilledS | 695 | 11 | 0 | ja | 80 % |
| Hit | 708 | 40 | 0 | ja | 85 % |
| GetDistance | 749 | 2 | 0 | ja | 100 % |
| BeamFindNearestFighter | 753 | 33 | 0 | ja | 94 % |
| BeamFire | 788 | 51 | 0 | ja | 94 % |
| TorpsFire | 846 | 27 | 0 | ja | 100 % |
| FighterLaunch | 882 | 23 | 0 | ja | 100 % |
| FighterMove | 906 | 23 | 0 | ja | 95 % |
| FighterAttack | 930 | 31 | 0 | ja | 86 % |
| FighterIntercept | 962 | 75 | 0 | ja | 28 % |
| CanStillFight | 1046 | 10 | 0 | ja | 100 % |
| MoveObjects | 1057 | 14 | 0 | ja | 100 % |
| CompareDetectorStatus | 1072 | 9 | 0 | ja |  |
| SetDetectorStatus | 1082 | 8 | 0 | ja | 100 % |
| CheckCombatActivity | 1093 | 31 | 0 | ja | 71 % |
| PlayCycle | 1126 | 41 | 0 | ja | 93 % |
| PlayFastForward | 1168 | 7 | 0 | ja |  |
| DoneBattle | 1177 | 51 | 0 | ja | 100 % |
| &nbsp;&nbsp;FinishSide | 1179 | 34 | 1 | ja | 65 % |
| BattleResult | 1229 | 2 | 0 | ja | 100 % |
| VcrTime | 1234 | 2 | 0 | ja |  |
| VcrDistance | 1237 | 2 | 0 | ja | 100 % |
| VcrObjectX | 1240 | 2 | 0 | ja | 100 % |
| VcrFighterX | 1243 | 2 | 0 | ja | 100 % |
| VcrFighterStatus | 1246 | 2 | 0 | ja | 100 % |
| VcrActiveFighters | 1249 | 2 | 0 | ja |  |
| VcrBeamStatus | 1252 | 2 | 0 | ja | 100 % |
| VcrLauncherStatus | 1255 | 2 | 0 | ja | 100 % |
| VcrCurShield | 1259 | 5 | 0 | ja | 83 % |
| VcrCurDamage | 1265 | 10 | 0 | ja | 88 % |
| VcrCurCrew | 1276 | 5 | 0 | ja | 83 % |
| VcrCurShieldT | 1284 | 5 | 0 | ja | 83 % |
| VcrCurDamageT | 1290 | 7 | 0 | ja | 88 % |
| VcrCurCrewT | 1298 | 5 | 0 | ja | 83 % |
| VcrObjInfo | 1304 | 2 | 0 | ja | 100 % |
| GetShield | 1308 | 2 | 0 | ja |  |
| GetDamage | 1311 | 2 | 0 | ja |  |
| GetCrew | 1314 | 2 | 0 | ja |  |
| GetNumTorps | 1317 | 2 | 0 | ja |  |
| GetNumFighters | 1320 | 2 | 0 | ja |  |
| GetObjectX | 1323 | 2 | 0 | ja |  |
| InitCombatCfgDefaults | 1332 | 43 | 0 | ja | 100 % |
| &nbsp;&nbsp;F | 1333 | 3 | 1 | ja | 100 % |
| &nbsp;&nbsp;FL | 1336 | 3 | 1 | ja | 100 % |
| &nbsp;&nbsp;FE | 1339 | 3 | 1 | ja | 100 % |
| PvcrConfigKey | 1376 | 96 | 0 | ja |  |
| &nbsp;&nbsp;YesNo | 1380 | 5 | 1 | ja |  |
| &nbsp;&nbsp;GetArray | 1385 | 10 | 1 | ja |  |
| &nbsp;&nbsp;GetArrayL | 1395 | 10 | 1 | ja |  |
| &nbsp;&nbsp;GetEMod | 1405 | 10 | 1 | ja |  |
| ExpLevelName | 1473 | 15 | 0 | ja |  |

## vpa64/src/vpa/report.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| WriteReport | 66 | 521 | 0 | ja | 100 % |
| &nbsp;&nbsp;CountHull | 82 | 13 | 1 | ja |  |
| &nbsp;&nbsp;InitData | 96 | 23 | 1 | ja |  |
| &nbsp;&nbsp;NextObject | 120 | 63 | 1 | ja |  |
| &nbsp;&nbsp;FormatNNN | 184 | 15 | 1 | ja |  |
| &nbsp;&nbsp;GetValue | 200 | 145 | 1 | ja |  |
| &nbsp;&nbsp;FormatPrint | 346 | 83 | 1 | ja |  |
| &nbsp;&nbsp;MakeReport | 430 | 46 | 1 | ja |  |
| &nbsp;&nbsp;CreateReport | 477 | 85 | 1 | ja | 24 % |

## vpa64/src/vpa/rst_trn.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| DeScrambleShipNames | 38 | 93 | 0 | ja |  |
| &nbsp;&nbsp;ProcessName | 49 | 13 | 1 | ja |  |
| CheckPlanetsRegistration | 132 | 107 | 0 | ja | 100 % |
| &nbsp;&nbsp;DOSPReadNumber | 145 | 16 | 1 | ja |  |
| MakeTRN | 240 | 473 | 0 | ja | 100 % |
| &nbsp;&nbsp;PutI2 | 263 | 4 | 1 | ja | 100 % |
| &nbsp;&nbsp;PutI4 | 267 | 4 | 1 | ja | 100 % |
| &nbsp;&nbsp;PutCmd | 271 | 7 | 1 | ja | 100 % |
| &nbsp;&nbsp;DiffI0 | 278 | 4 | 1 | ja | 100 % |
| &nbsp;&nbsp;DiffI2 | 282 | 4 | 1 | ja | 100 % |
| &nbsp;&nbsp;DiffI4 | 286 | 4 | 1 | ja | 100 % |
| &nbsp;&nbsp;DiffArr | 290 | 7 | 1 | ja | 100 % |
| &nbsp;&nbsp;DiffTransfer | 297 | 13 | 1 | ja | 100 % |
| &nbsp;&nbsp;CopyFileToFile | 310 | 11 | 1 | ja | 91 % |
| &nbsp;&nbsp;SendFile | 329 | 35 | 1 | ja |  |
| &nbsp;&nbsp;SendString | 364 | 10 | 1 | ja | 100 % |
| &nbsp;&nbsp;SendTAllies | 377 | 21 | 1 | ja |  |
| &nbsp;&nbsp;SendPHostCommands | 398 | 28 | 1 | ja | 85 % |
| UnpackRST | 714 | 395 | 0 | ja | 100 % |
| &nbsp;&nbsp;CheckOffs | 741 | 5 | 1 | ja | 60 % |

## vpa64/src/vpa/scores.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| NuWinLoad | 40 | 22 | 0 | ja | 53 % |
| CalcScore | 63 | 8 | 0 | ja | 100 % |
| ArrangeScores | 72 | 22 | 0 | ja | 100 % |
| ReArrangeScores | 95 | 14 | 0 | ja |  |
| DrawHistory | 110 | 80 | 0 | ja | 25 % |
| WriteScores | 191 | 240 | 0 | ja | 100 % |
| &nbsp;&nbsp;Clr | 207 | 9 | 1 | ja | 89 % |
| &nbsp;&nbsp;DrawFirst | 216 | 44 | 1 | ja | 78 % |
| ScoreScreens | 433 | 12 | 0 | ja | 100 % |
| NuAdvList | 449 | 205 | 0 | ja |  |
| &nbsp;&nbsp;LoadAll | 462 | 51 | 1 | ja |  |
| &nbsp;&nbsp;LoadRace | 514 | 47 | 1 | ja |  |
| &nbsp;&nbsp;Draw | 562 | 61 | 1 | ja |  |
| &nbsp;&nbsp;SetRace | 624 | 6 | 1 | ja |  |
| PTrim | 683 | 6 | 0 | ja |  |
| PVal | 690 | 8 | 0 | ja |  |
| PDay | 700 | 12 | 0 | ja |  |
| PProfLoad | 713 | 82 | 0 | ja | 18 % |
| PStarColor | 796 | 9 | 0 | ja |  |
| PStars | 807 | 20 | 0 | ja |  |
| Place | 830 | 12 | 0 | ja |  |
| PadR | 843 | 4 | 0 | ja |  |
| PProfPage | 848 | 185 | 0 | ja |  |
| &nbsp;&nbsp;Days | 852 | 12 | 1 | ja |  |
| &nbsp;&nbsp;Draw | 865 | 155 | 1 | ja |  |
| NuDiplomacy | 1034 | 890 | 0 | ja | 100 % |
| &nbsp;&nbsp;Limit | 1050 | 9 | 1 | ja | 81 % |
| &nbsp;&nbsp;ChLine | 1063 | 18 | 1 | ja | 100 % |
| &nbsp;&nbsp;&nbsp;&nbsp;Fld | 1066 | 7 | 2 | ja | 73 % |
| &nbsp;&nbsp;ChSeenSave | 1082 | 23 | 1 | ja | 92 % |
| &nbsp;&nbsp;ChScan | 1107 | 56 | 1 | ja | 75 % |
| &nbsp;&nbsp;Envelope | 1164 | 7 | 1 | ja | 100 % |
| &nbsp;&nbsp;PlName | 1172 | 4 | 1 | ja | 100 % |
| &nbsp;&nbsp;DrawRow | 1177 | 61 | 1 | ja | 78 % |
| &nbsp;&nbsp;DrawFoot | 1239 | 47 | 1 | ja | 87 % |
| &nbsp;&nbsp;DrawAll | 1287 | 28 | 1 |  |  |
| &nbsp;&nbsp;ChatOut | 1320 | 20 | 1 |  |  |
| &nbsp;&nbsp;Chat | 1341 | 499 | 1 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Field | 1359 | 8 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;MKey | 1369 | 13 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Side | 1383 | 4 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Mine | 1388 | 4 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Before | 1393 | 7 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Tidy | 1403 | 41 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Load | 1445 | 67 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;LoadNote | 1513 | 23 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;SaveNote | 1537 | 35 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Wrap | 1575 | 21 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Lines | 1597 | 5 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;RN | 1603 | 5 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Draw | 1609 | 73 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Write1 | 1687 | 128 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Wrap | 1697 | 27 | 3 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;Where | 1724 | 8 | 3 |  |  |
| &nbsp;&nbsp;SetLevel | 1841 | 26 | 1 |  |  |
| NuTable | 1927 | 288 | 0 |  |  |
| &nbsp;&nbsp;MakeRows | 1940 | 13 | 1 |  |  |
| &nbsp;&nbsp;LoadTurn | 1956 | 20 | 1 |  |  |
| &nbsp;&nbsp;HullWorth | 1978 | 14 | 1 |  |  |
| &nbsp;&nbsp;Guess | 1993 | 40 | 1 |  |  |
| &nbsp;&nbsp;DrawRow | 2034 | 27 | 1 |  |  |

## vpa64/src/vpa/screen.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| EGAVGADriverProc | 279 | 1 | 0 | ja |  |
| SmallFontProc | 290 | 1 | 0 | ja |  |
| PortSetGraphMode | 295 | 7 | 0 | ja | 83 % |
| PortRestoreCrtMode | 303 | 3 | 0 | ja |  |
| PortPutPic | 311 | 37 | 0 | ja | 95 % |
| PortSavePalette | 354 | 6 | 0 | ja | 100 % |
| PortRestorePalette | 361 | 6 | 0 | ja | 83 % |
| CloseGraphics | 368 | 14 | 0 | ja | 100 % |
| WaitRetrace | 383 | 3 | 0 | ja |  |
| WriteChar | 390 | 26 | 0 | ja | 96 % |
| WriteXY | 417 | 9 | 0 | ja | 100 % |
| WriteXYAttr | 427 | 12 | 0 | ja | 100 % |
| MakeNumDots | 440 | 6 | 0 | ja | 100 % |
| MouseHandler | 447 | 4 | 0 | ja | 100 % |
| MouseMotionHandler | 452 | 21 | 0 | ja |  |
| MouseOff | 474 | 12 | 0 | ja | 78 % |
| MouseOn | 487 | 21 | 0 | ja | 35 % |
| ResetMouse | 509 | 12 | 0 | ja | 88 % |
| MoveMouseTo | 522 | 6 | 0 | ja | 100 % |
| NewMenu | 529 | 6 | 0 | ja | 100 % |
| SaveMenu | 536 | 5 | 0 | ja |  |
| RestoreMenu | 542 | 4 | 0 | ja |  |
| MenuSize | 547 | 8 | 0 | ja | 100 % |
| AddMenuItem | 556 | 26 | 0 | ja | 61 % |
| FindItem | 583 | 7 | 0 | ja | 100 % |
| CenterPlanetID | 591 | 13 | 0 | ja | 77 % |
| ChooseMenu | 605 | 206 | 0 | ja | 100 % |
| &nbsp;&nbsp;ReDraw | 629 | 13 | 1 | ja | 100 % |
| &nbsp;&nbsp;Draw | 642 | 13 | 1 | ja | 92 % |
| &nbsp;&nbsp;InputVal | 655 | 13 | 1 | ja | 81 % |
| Clear | 812 | 5 | 0 | ja | 100 % |
| GetStr | 818 | 52 | 0 | ja | 100 % |
| &nbsp;&nbsp;DrawCursor | 825 | 8 | 1 | ja | 100 % |
| GetStrMore | 871 | 69 | 0 | ja | 100 % |
| &nbsp;&nbsp;DrawCursor | 879 | 8 | 1 | ja | 100 % |
| ArrowBlink | 941 | 17 | 0 | ja | 100 % |
| WriteTurn | 959 | 14 | 0 | ja | 100 % |
| WriteShows | 974 | 49 | 0 | ja | 96 % |
| WriteFreeMem | 1024 | 9 | 0 | ja | 86 % |
| InitRatios | 1034 | 6 | 0 | ja | 100 % |
| WrapXY | 1041 | 19 | 0 | ja | 58 % |
| WrapWayPoint | 1060 | 8 | 0 | ja |  |
| Scr2Abs | 1069 | 8 | 0 | ja | 100 % |
| Abs2Scr | 1078 | 22 | 0 | ja | 100 % |
| HullChoice | 1104 | 42 | 0 | ja | 92 % |
| EnterHull | 1147 | 4 | 0 | ja |  |
| EnterHullSim | 1152 | 4 | 0 | ja | 100 % |
| EnterEngine | 1157 | 15 | 0 | ja |  |
| EnterBeam | 1173 | 15 | 0 | ja |  |
| EnterTorp | 1189 | 16 | 0 | ja |  |
| DrawHelpPrompt | 1207 | 5 | 0 | ja | 100 % |
| DrawRightScreen | 1213 | 20 | 0 | ja | 95 % |
| ClearInfo | 1234 | 8 | 0 | ja | 100 % |
| PressAnyKey | 1243 | 7 | 0 | ja | 86 % |
| YesNo | 1251 | 6 | 0 | ja |  |
| ScrToBuf | 1258 | 10 | 0 | ja | 100 % |
| ScrFromBuf | 1269 | 9 | 0 | ja | 100 % |
| Help | 1279 | 25 | 0 | ja | 92 % |
| WriteFCode | 1305 | 8 | 0 | ja | 100 % |
| NuHoverText | 1317 | 32 | 0 | ja | 68 % |
| WriteCoord | 1350 | 29 | 0 | ja | 86 % |
| WriteHChange | 1380 | 41 | 0 | ja | 68 % |
| WriteBaseNeed | 1425 | 54 | 0 |  |  |
| &nbsp;&nbsp;Col | 1432 | 6 | 1 |  |  |
| &nbsp;&nbsp;Put | 1438 | 6 | 1 |  |  |
| WriteDiskFood | 1484 | 55 | 0 |  |  |
| &nbsp;&nbsp;Stay | 1489 | 20 | 1 |  |  |
| WriteMaxPop | 1540 | 152 | 0 |  |  |
| WritePlanCombatStrength | 1693 | 41 | 0 |  |  |
| SayFuel | 1735 | 41 | 0 |  |  |
| DrawGravityWellEnv | 1777 | 12 | 0 |  |  |
| WellHypShip | 1790 | 13 | 0 |  |  |
| DrawGravityWell | 1804 | 18 | 0 |  |  |
| LoadAlternateFont | 1862 | 15 | 0 |  |  |
| ShowClock | 1878 | 16 | 0 |  |  |
| DisplayHullfuncs | 1896 | 65 | 0 |  |  |

## vpa64/src/vpa/scrsaver.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| ScreenSaver | 110 | 171 | 0 | ja |  |

## vpa64/src/vpa/simul.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| Log | 85 | 4 | 0 | ja | 100 % |
| IIFS | 90 | 4 | 0 | ja |  |
| SameFC | 95 | 4 | 0 | ja |  |
| ShipName | 100 | 10 | 0 | ja |  |
| PlName | 111 | 10 | 0 | ja | 100 % |
| SimFileName | 122 | 7 | 0 | ja | 100 % |
| FileThere | 130 | 12 | 0 | ja | 100 % |
| PlanetAt | 144 | 8 | 0 | ja | 100 % |
| WellPlanet | 154 | 10 | 0 | ja | 80 % |
| MyRaceRow | 165 | 4 | 0 | ja | 83 % |
| CopyTD | 173 | 49 | 0 | ja | 86 % |
| FreeTD | 223 | 26 | 0 | ja |  |
| FreeRisk | 250 | 5 | 0 | ja |  |
| HashTD | 257 | 23 | 0 | ja | 100 % |
| &nbsp;&nbsp;Add | 260 | 6 | 1 | ja | 100 % |
| WrPtrs | 281 | 15 | 0 | ja | 100 % |
| RdPtrs | 297 | 19 | 0 | ja |  |
| WrTD | 317 | 16 | 0 | ja | 100 % |
| RdBasesOld | 336 | 21 | 0 | ja |  |
| RdTD | 359 | 24 | 0 | ja |  |
| TakeRealExtras | 385 | 31 | 0 | ja |  |
| SaveDB | 417 | 28 | 0 | ja | 96 % |
| LoadDB | 447 | 56 | 0 | ja |  |
| SaveGlob | 517 | 6 | 0 | ja | 100 % |
| RestGlob | 524 | 7 | 0 | ja | 100 % |
| UseData | 533 | 6 | 0 | ja | 100 % |
| RandFC | 543 | 7 | 0 | ja | 100 % |
| MoveBy | 551 | 8 | 0 | ja | 100 % |
| NuPlanetImmune | 562 | 9 | 0 | ja |  |
| RateFights | 574 | 38 | 0 | ja | 74 % |
| LayMines | 614 | 49 | 0 | ja | 34 % |
| BaseOrders | 666 | 39 | 0 | ja | 54 % |
| BuildShips | 707 | 49 | 0 | ja | 96 % |
| ForeignHeld | 760 | 21 | 0 | ja | 64 % |
| ForeignMoveD | 784 | 23 | 0 |  |  |
| ForeignMove | 808 | 5 | 0 |  |  |
| NoteTow | 819 | 7 | 0 |  |  |
| ClearNotes | 827 | 8 | 0 |  |  |
| IntMission | 837 | 4 | 0 |  |  |
| HostStep | 842 | 382 | 0 |  |  |
| &nbsp;&nbsp;OwnInt | 863 | 10 | 1 |  |  |
| &nbsp;&nbsp;Fill | 873 | 6 | 1 |  |  |
| &nbsp;&nbsp;TakeTows | 879 | 24 | 1 |  |  |
| &nbsp;&nbsp;SayTow | 903 | 22 | 1 |  |  |
| Pay | 1228 | 9 | 0 |  |  |
| ShipOrdersDiffer | 1238 | 17 | 0 |  |  |
| PlanOrdersDiffer | 1256 | 11 | 0 |  |  |
| ShipF | 1270 | 12 | 0 |  |  |
| ShipAll | 1284 | 12 | 0 |  |  |
| ShipAdd | 1297 | 12 | 0 |  |  |
| PlanF | 1310 | 12 | 0 |  |  |
| PlanAdd | 1323 | 12 | 0 |  |  |
| FreeRoom | 1339 | 9 | 0 |  |  |
| Touch | 1349 | 4 | 0 |  |  |
| ApplyOrders | 1356 | 399 | 0 |  |  |
| &nbsp;&nbsp;SOk | 1370 | 4 | 1 |  |  |
| &nbsp;&nbsp;POk | 1374 | 4 | 1 |  |  |
| &nbsp;&nbsp;Partner | 1378 | 7 | 1 |  |  |
| SetDis | 1759 | 40 | 0 |  |  |
| SimBDis | 1800 | 8 | 0 |  |  |
| Compute | 1810 | 20 | 0 |  |  |
| Ensure | 1831 | 17 | 0 |  |  |
| NoteEdits | 1849 | 9 | 0 |  |  |
| LeaveData | 1860 | 16 | 0 |  |  |
| SaveSim | 1877 | 5 | 0 |  |  |
| SimLeaveNow | 1883 | 6 | 0 |  |  |
| SimSaveNow | 1891 | 16 | 0 |  |  |
| Redraw | 1908 | 8 | 0 |  |  |
| Show | 1917 | 10 | 0 |  |  |
| SimDrawMap | 1929 | 27 | 0 |  |  |
| Busy | 1957 | 7 | 0 |  |  |
| SimKey | 1965 | 60 | 0 |  |  |
| AddRow | 2042 | 7 | 0 |  |  |
| Sgn | 2050 | 4 | 0 |  |  |
| BuildRows | 2055 | 76 | 0 |  |  |
| BuildChanges | 2133 | 90 | 0 |  |  |
| &nbsp;&nbsp;Add | 2141 | 4 | 1 |  |  |
| DoTakeover | 2224 | 18 | 0 |  |  |
| SimComparePage | 2243 | 182 | 0 |  |  |
| &nbsp;&nbsp;KeyHelp | 2253 | 7 | 1 |  |  |
| &nbsp;&nbsp;Draw | 2260 | 77 | 1 |  |  |
| &nbsp;&nbsp;ShowLog | 2337 | 18 | 1 |  |  |
| DrawStartHint | 2428 | 8 | 0 |  |  |
| GameOverScreen | 2441 | 129 | 0 |  |  |
| &nbsp;&nbsp;Pad | 2449 | 3 | 1 |  |  |
| &nbsp;&nbsp;Win | 2452 | 5 | 1 |  |  |
| &nbsp;&nbsp;LPad | 2457 | 3 | 1 |  |  |
| SimStart | 2571 | 55 | 0 |  |  |

## vpa64/src/vpa/svga.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| SVGAProc | 15 | 1 | 0 | ja |  |

## vpa64/src/vpa/tasks.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| TaskInit | 130 | 31 | 0 |  |  |
| SaveTasks | 162 | 15 | 0 |  |  |
| TaskFree | 178 | 13 | 0 |  |  |
| FindTask | 192 | 7 | 0 |  |  |
| TaskProgramming | 204 | 785 | 0 |  |  |
| &nbsp;&nbsp;FreeTask | 230 | 10 | 1 |  |  |
| &nbsp;&nbsp;GetTask | 241 | 33 | 1 |  |  |
| &nbsp;&nbsp;PutTask | 275 | 56 | 1 |  |  |
| &nbsp;&nbsp;TaskFrame | 332 | 6 | 1 |  |  |
| &nbsp;&nbsp;DisplayLine | 339 | 99 | 1 |  |  |
| &nbsp;&nbsp;DisplayPage | 439 | 13 | 1 |  |  |
| &nbsp;&nbsp;DrawPrompt | 453 | 31 | 1 |  |  |
| &nbsp;&nbsp;DrawTaskScreen | 485 | 15 | 1 |  |  |
| &nbsp;&nbsp;InsertCommand | 501 | 17 | 1 |  |  |
| &nbsp;&nbsp;DeleteCommand | 519 | 8 | 1 |  |  |
| &nbsp;&nbsp;FindWayPoint | 528 | 9 | 1 |  |  |
| &nbsp;&nbsp;InsertWayPoint | 538 | 26 | 1 |  |  |
| &nbsp;&nbsp;DeleteWayPoint | 565 | 14 | 1 |  |  |
| &nbsp;&nbsp;EditWayPoint | 580 | 25 | 1 |  |  |
| &nbsp;&nbsp;EditOp | 606 | 166 | 1 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;ClearLine | 616 | 4 | 2 |  |  |
| &nbsp;&nbsp;InsertBlanks | 773 | 24 | 1 |  |  |
| &nbsp;&nbsp;EditTask | 798 | 144 | 1 |  |  |

## vpa64/src/vpa/tcombat.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| Delay | 70 | 4 | 0 | ja | 100 % |
| VRound | 77 | 11 | 0 | ja | 100 % |
| convertImage | 428 | 39 | 0 | ja |  |
| GetStep | 468 | 9 | 0 | ja | 57 % |
| RND | 478 | 9 | 0 | ja | 100 % |
| Lemmings | 488 | 112 | 0 | ja | 78 % |
| Gauge | 601 | 15 | 0 | ja | 100 % |
| DrawShield | 617 | 11 | 0 | ja | 100 % |
| Hit | 629 | 56 | 0 | ja | 98 % |
| Blast | 686 | 16 | 0 | ja | 100 % |
| &nbsp;&nbsp;DrawBlast | 687 | 7 | 1 | ja | 100 % |
| Beam | 703 | 25 | 0 | ja | 100 % |
| &nbsp;&nbsp;DrawBeam | 705 | 4 | 1 | ja | 100 % |
| Fighter | 729 | 12 | 0 | ja | 100 % |
| Laser | 742 | 13 | 0 | ja | 100 % |
| Launcher | 756 | 14 | 0 | ja | 100 % |
| Torpedo | 771 | 35 | 0 | ja | 100 % |
| &nbsp;&nbsp;DrawTorp | 773 | 8 | 1 | ja | 100 % |
| FireBeam | 809 | 25 | 0 | ja | 92 % |
| FireAFB | 835 | 30 | 0 | ja | 100 % |
| NuCombatDefaults | 868 | 12 | 0 | ja | 100 % |
| FireTorpedo | 881 | 43 | 0 | ja | 100 % |
| LaunchFighter | 925 | 19 | 0 | ja | 100 % |
| MoveFighters | 945 | 72 | 0 | ja | 65 % |
| RechargeLasers | 1018 | 12 | 0 | ja | 92 % |
| Battle | 1031 | 291 | 0 | ja | 66 % |
| LoadPic | 1323 | 146 | 0 | ja | 100 % |
| &nbsp;&nbsp;FB0 | 1332 | 4 | 1 | ja | 83 % |
| AnalysePic | 1470 | 61 | 0 | ja | 95 % |
| SetPal | 1532 | 13 | 0 | ja | 100 % |
| Combat | 1546 | 109 | 0 | ja | 94 % |
| pvSX | 1676 | 2 | 0 | ja | 100 % |
| pvLR | 1679 | 2 | 0 | ja | 100 % |
| pvFY | 1682 | 5 | 0 | ja | 83 % |
| pvFmt1 | 1688 | 9 | 0 | ja | 86 % |
| pvDrawFighter | 1698 | 6 | 0 | ja | 88 % |
| pvPutShip | 1705 | 9 | 0 | ja | 67 % |
| pvRefreshAmmo | 1715 | 14 | 0 | ja | 100 % |
| pvRefreshGauges | 1730 | 18 | 0 | ja | 100 % |
| pvShipPoint | 1749 | 10 | 0 | ja | 78 % |
| pvStartFighter | 1762 | 5 | 0 | ja | 100 % |
| pvLandFighter | 1768 | 6 | 0 | ja | 100 % |
| pvKillFighter | 1775 | 10 | 0 | ja | 100 % |
| pvFireBeam | 1786 | 15 | 0 | ja | 97 % |
| pvFireTorpedo | 1802 | 18 | 0 | ja | 100 % |
| pvKillObject | 1821 | 10 | 0 | ja | 56 % |
| pvUpdateBeam | 1832 | 8 | 0 | ja | 86 % |
| pvUpdateLauncher | 1841 | 14 | 0 | ja | 95 % |
| pvDrawWeapons | 1856 | 12 | 0 | ja | 100 % |
| pvUpdateShips | 1869 | 23 | 0 | ja | 97 % |
| pvUpdateFighters | 1893 | 24 | 0 | ja | 86 % |
| CombatPHost | 1918 | 171 | 0 | ja | 100 % |
| &nbsp;&nbsp;RClass | 1927 | 4 | 1 | ja | 83 % |
| &nbsp;&nbsp;SimOwner | 1931 | 8 | 1 | ja | 64 % |
| TCombatInit | 2090 | 13 | 0 | ja | 100 % |
| TCombatFinish | 2104 | 9 | 0 | ja | 88 % |

## vpa64/src/vpa/utilext.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| UtilXIsPHost | 120 | 4 | 0 | ja | 100 % |
| StrIf | 125 | 4 | 0 | ja |  |
| ClearAll | 130 | 16 | 0 | ja | 92 % |
| UtilXBegin | 147 | 9 | 0 | ja | 100 % |
| UtilXAddBang | 157 | 15 | 0 | ja |  |
| UtilXSetUfo | 173 | 6 | 0 | ja |  |
| UtilXLoadSkore | 180 | 29 | 0 | ja | 40 % |
| UtilXFindScore | 210 | 22 | 0 | ja | 22 % |
| UtilXHaveScores | 233 | 4 | 0 | ja | 100 % |
| SetDefaults | 240 | 16 | 0 | ja | 100 % |
| UtilXConfigLine | 257 | 60 | 0 | ja | 100 % |
| &nbsp;&nbsp;GetList | 261 | 21 | 1 | ja |  |
| ExpLevelFromPoints | 320 | 7 | 0 | ja |  |
| ExpLevelName | 328 | 17 | 0 | ja |  |
| ExpTurnsUntil | 346 | 5 | 0 | ja |  |
| ShipExpPoints | 352 | 7 | 0 | ja | 78 % |
| PlanetExpPoints | 360 | 7 | 0 | ja | 78 % |
| ShipExpLevelX | 368 | 16 | 0 | ja | 92 % |
| PlanetExpLevelX | 385 | 16 | 0 | ja | 92 % |
| GetShipExpLevel | 402 | 8 | 0 | ja | 90 % |
| GetPlanetExpLevel | 411 | 8 | 0 | ja | 90 % |
| PlanetExpGrowth | 420 | 12 | 0 | ja |  |
| ExpNextText | 433 | 8 | 0 | ja |  |
| ExpInfoLine | 442 | 13 | 0 | ja |  |
| WormStabilityName | 458 | 6 | 0 | ja |  |
| BangKindName | 467 | 10 | 0 | ja |  |
| MineQuotaText | 478 | 13 | 0 | ja | 62 % |
| UtilXScorePage | 492 | 79 | 0 | ja | 46 % |

## vpa64/src/vpa/utilfmt.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|

## vpa64/src/vpa/vcs.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| InitVCR | 51 | 33 | 0 | ja | 58 % |
| CombatSimulation | 93 | 1853 | 0 | ja | 100 % |
| &nbsp;&nbsp;InitVCS | 106 | 34 | 1 | ja | 100 % |
| &nbsp;&nbsp;PhOn | 174 | 4 | 1 | ja | 100 % |
| &nbsp;&nbsp;PhRound | 179 | 4 | 1 | ja | 83 % |
| &nbsp;&nbsp;PhPl | 184 | 11 | 1 | ja | 100 % |
| &nbsp;&nbsp;&nbsp;&nbsp;RC0 | 186 | 2 | 2 | ja | 83 % |
| &nbsp;&nbsp;PhLvlOn | 196 | 4 | 1 | ja | 100 % |
| &nbsp;&nbsp;PhLvl | 201 | 4 | 1 | ja | 83 % |
| &nbsp;&nbsp;PhEMod | 206 | 4 | 1 | ja | 83 % |
| &nbsp;&nbsp;PhESB | 211 | 7 | 1 | ja | 88 % |
| &nbsp;&nbsp;PhDamTech | 219 | 8 | 1 | ja | 80 % |
| &nbsp;&nbsp;PhPlnTorpType | 228 | 10 | 1 | ja |  |
| &nbsp;&nbsp;PhUnits | 241 | 80 | 1 | ja | 74 % |
| &nbsp;&nbsp;PhAfterFight | 324 | 10 | 1 | ja | 89 % |
| &nbsp;&nbsp;PhPlanetResult | 336 | 13 | 1 | ja |  |
| &nbsp;&nbsp;PhWritePlanet | 351 | 10 | 1 | ja | 92 % |
| &nbsp;&nbsp;PhDrawExtra | 363 | 17 | 1 | ja | 77 % |
| &nbsp;&nbsp;PhDrawPln | 382 | 14 | 1 | ja | 64 % |
| &nbsp;&nbsp;PhShipId | 398 | 7 | 1 | ja |  |
| &nbsp;&nbsp;PhBaseId | 405 | 7 | 1 | ja | 82 % |
| &nbsp;&nbsp;PhFromBase | 414 | 11 | 1 | ja | 91 % |
| &nbsp;&nbsp;WriteAtt | 426 | 63 | 1 | ja | 81 % |
| &nbsp;&nbsp;ClearResult | 490 | 9 | 1 | ja | 100 % |
| &nbsp;&nbsp;ClearStats | 500 | 4 | 1 | ja | 100 % |
| &nbsp;&nbsp;WriteResult | 505 | 58 | 1 | ja | 98 % |
| &nbsp;&nbsp;LoadPicture | 564 | 9 | 1 | ja | 100 % |
| &nbsp;&nbsp;DrawPicture | 574 | 10 | 1 | ja | 67 % |
| &nbsp;&nbsp;FillShip | 585 | 30 | 1 | ja | 94 % |
| &nbsp;&nbsp;NuShieldMax | 621 | 7 | 1 | ja | 88 % |
| &nbsp;&nbsp;DrawPln | 629 | 32 | 1 | ja | 93 % |
| &nbsp;&nbsp;DrawShip | 662 | 61 | 1 | ja | 94 % |
| &nbsp;&nbsp;GetResult | 724 | 37 | 1 | ja | 44 % |
| &nbsp;&nbsp;ModShip | 762 | 199 | 1 | ja | 100 % |
| &nbsp;&nbsp;&nbsp;&nbsp;EnterRace | 764 | 13 | 2 | ja |  |
| &nbsp;&nbsp;PhModPln | 962 | 23 | 1 | ja |  |
| &nbsp;&nbsp;ModPln | 986 | 127 | 1 | ja |  |
| &nbsp;&nbsp;AcceptShip | 1114 | 28 | 1 | ja | 90 % |
| &nbsp;&nbsp;AcceptPln | 1143 | 38 | 1 | ja | 68 % |
| &nbsp;&nbsp;NuRules | 1190 | 97 | 1 | ja | 100 % |
| &nbsp;&nbsp;&nbsp;&nbsp;Frigate | 1193 | 9 | 2 | ja |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Note | 1202 | 8 | 2 | ja |  |
| &nbsp;&nbsp;WriteNuNote | 1288 | 7 | 1 | ja | 67 % |
| &nbsp;&nbsp;PvcrOn | 1300 | 4 | 1 | ja | 100 % |
| &nbsp;&nbsp;PvcrCaps | 1304 | 6 | 1 | ja | 75 % |
| &nbsp;&nbsp;PvcrFight | 1310 | 6 | 1 | ja | 100 % |
| &nbsp;&nbsp;StartCombat | 1317 | 117 | 1 | ja | 90 % |
| &nbsp;&nbsp;DoSimFights | 1438 | 172 | 1 | ja |  |
| &nbsp;&nbsp;&nbsp;&nbsp;FromShip | 1445 | 36 | 2 | ja |  |
| &nbsp;&nbsp;&nbsp;&nbsp;FromPlanet | 1481 | 25 | 2 | ja |  |
| &nbsp;&nbsp;FindWorstCase | 1611 | 90 | 1 | ja | 100 % |
| &nbsp;&nbsp;&nbsp;&nbsp;CountStats | 1623 | 8 | 2 | ja | 86 % |
| &nbsp;&nbsp;&nbsp;&nbsp;WriteStats | 1631 | 20 | 2 | ja | 70 % |
| &nbsp;&nbsp;&nbsp;&nbsp;UpdateExtrema | 1651 | 7 | 2 | ja | 100 % |
| &nbsp;&nbsp;ManyFights | 1706 | 71 | 1 | ja | 100 % |
| &nbsp;&nbsp;&nbsp;&nbsp;F1 | 1713 | 6 | 2 | ja | 100 % |
| &nbsp;&nbsp;CombatSimulator | 1778 | 144 | 1 | ja | 55 % |
| SimLossPct | 1949 | 8 | 0 | ja |  |

## vpa64/src/vpa/vpa.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| WriteHex | 20 | 7 | 0 | ja |  |
| Terminate | 28 | 32 | 0 | ja | 64 % |

## vpa64/src/vpa/vpa2.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| DrawDistLine | 123 | 18 | 0 | ja | 100 % |
| DrawDistLock | 142 | 9 | 0 | ja | 100 % |
| DrawWLine | 152 | 31 | 0 | ja | 100 % |
| &nbsp;&nbsp;DrawLine | 153 | 10 | 1 | ja | 100 % |
| DrawCircle | 184 | 9 | 0 | ja | 90 % |
| DrawWCircle | 194 | 13 | 0 | ja | 93 % |
| NuWebLevel | 214 | 6 | 0 | ja |  |
| NuWebImmune | 221 | 9 | 0 | ja |  |
| NuSapphire | 232 | 4 | 0 | ja |  |
| NuWebFree | 238 | 9 | 0 | ja |  |
| NuDrainLevel | 249 | 6 | 0 |  |  |
| NuWebColor | 258 | 11 | 0 |  |  |
| NuNoDrain | 272 | 14 | 0 |  |  |
| NuWebNoFC | 288 | 4 | 0 |  |  |
| WebUsable | 307 | 9 | 0 |  |  |
| WebTurns | 318 | 14 | 0 |  |  |
| WebUnitsAfter | 333 | 5 | 0 |  |  |
| OnWebRing | 339 | 9 | 0 |  |  |
| WebNear | 351 | 21 | 0 |  |  |
| FieldR | 374 | 6 | 0 |  |  |
| SweepSpot | 385 | 7 | 0 |  |  |
| FieldFoe | 395 | 11 | 0 |  |  |
| FieldIsWeb | 407 | 4 | 0 |  |  |
| FieldRange | 414 | 4 | 0 |  |  |
| FieldSpared | 421 | 6 | 0 |  |  |
| FieldSafe | 430 | 4 | 0 |  |  |
| FieldName | 435 | 4 | 0 |  |  |
| CalcOwnSweep | 448 | 25 | 0 |  |  |
| FieldRunR | 476 | 16 | 0 |  |  |
| CourseFieldX | 493 | 25 | 0 |  |  |
| CourseField | 519 | 4 | 0 |  |  |
| ShortInside | 527 | 31 | 0 |  |  |
| StartField | 560 | 9 | 0 |  |  |
| AlsoSwept | 572 | 9 | 0 |  |  |
| FieldPoints | 596 | 68 | 0 |  |  |
| PanClear | 669 | 5 | 0 |  |  |
| PanLine | 675 | 16 | 0 |  |  |
| PanCoord | 693 | 8 | 0 |  |  |
| SweepUnits | 704 | 9 | 0 |  |  |
| WebChoose | 724 | 135 | 0 |  |  |
| FieldAt | 863 | 16 | 0 |  |  |
| InterdictTable | 887 | 49 | 0 |  |  |
| WebAltE | 937 | 83 | 0 |  |  |
| &nbsp;&nbsp;Say | 942 | 5 | 1 |  |  |
| DrawWebSweetSpots | 1023 | 23 | 0 |  |  |
| DashDotCircle | 1048 | 23 | 0 |  |  |
| DashDotWCircle | 1072 | 13 | 0 |  |  |
| DrawXCircle | 1086 | 24 | 0 |  |  |
| DrawWXCircle | 1111 | 13 | 0 |  |  |
| HatchCircle | 1125 | 17 | 0 |  |  |
| HatchWCircle | 1142 | 13 | 0 |  |  |
| DrawFlyPath | 1156 | 146 | 0 |  |  |
| DrawPath | 1303 | 90 | 0 |  |  |
| &nbsp;&nbsp;NearBy | 1313 | 4 | 1 |  |  |
| DrawShipRange | 1394 | 40 | 0 |  |  |
| MarkOffsetX | 1435 | 7 | 0 |  |  |
| MarkOffsetY | 1443 | 10 | 0 |  |  |
| DrawMark | 1454 | 111 | 0 |  |  |
| NuAddDebris | 1577 | 28 | 0 |  |  |
| SecLabLoad | 1626 | 39 | 0 |  |  |
| SecLabSave | 1666 | 20 | 0 |  |  |
| SecAT2 | 1687 | 8 | 0 |  |  |
| MaxR | 1696 | 4 | 0 |  |  |
| SecRaceText | 1702 | 12 | 0 |  |  |
| SecRaceId | 1716 | 11 | 0 |  |  |
| SecCompute | 1729 | 101 | 0 |  |  |
| SecOwners | 1832 | 38 | 0 |  |  |
| SecMarkRace | 1872 | 22 | 0 |  |  |
| HullShort | 1896 | 11 | 0 |  |  |
| SecEvidence | 1912 | 68 | 0 |  |  |
| SecEvText | 1982 | 15 | 0 |  |  |
| DrawSectors | 1998 | 186 | 0 |  |  |
| &nbsp;&nbsp;SC | 2008 | 4 | 1 |  |  |
| SecAtPoint | 2186 | 15 | 0 |  |  |
| SecAtLabel | 2203 | 9 | 0 |  |  |
| SecName | 2213 | 6 | 0 |  |  |
| SecPanel | 2221 | 45 | 0 |  |  |
| SecHover | 2268 | 15 | 0 |  |  |
| SecCtrlJ | 2289 | 8 | 0 |  |  |
| SecCtrlH | 2300 | 9 | 0 |  |  |
| SecUnderPtr | 2312 | 21 | 0 |  |  |
| SecCentre | 2335 | 5 | 0 |  |  |
| SecDrawCircle | 2342 | 11 | 0 |  |  |
| SecEditRad | 2355 | 16 | 0 |  |  |
| SecCircle | 2373 | 13 | 0 |  |  |
| SecChooseHW | 2391 | 124 | 0 |  |  |
| &nbsp;&nbsp;Build | 2399 | 19 | 1 |  |  |
| SecLabel | 2517 | 35 | 0 |  |  |
| DrawStellar | 2553 | 65 | 0 |  |  |
| &nbsp;&nbsp;SC | 2555 | 4 | 1 |  |  |
| StellarRadiation | 2630 | 66 | 0 |  |  |
| WormCheck | 2699 | 14 | 0 |  |  |
| StellarWarning | 2718 | 13 | 0 |  |  |
| StellarNoMines | 2732 | 7 | 0 |  |  |
| StellarWarning0 | 2740 | 153 | 0 |  |  |
| StellarFatal | 2894 | 6 | 0 |  |  |
| NuAddWorms | 2904 | 25 | 0 |  |  |
| &nbsp;&nbsp;Put | 2906 | 9 | 1 |  |  |
| NamesStart | 2941 | 20 | 0 |  |  |
| NamePut | 2962 | 37 | 0 |  |  |
| DrawMap | 3000 | 7 | 0 |  |  |
| DrawMap0 | 3008 | 474 | 0 |  |  |
| LockDistTarget | 3483 | 109 | 0 |  |  |
| CenterMap | 3706 | 12 | 0 |  |  |
| SimHint | 3720 | 17 | 0 |  |  |
| Zoom | 3738 | 31 | 0 |  |  |
| SetScreenPos | 3770 | 21 | 0 |  |  |
| InitObjList | 3792 | 236 | 0 |  |  |
| GoToShipXY | 4029 | 14 | 0 |  |  |
| GoToShipXYSorted | 4044 | 12 | 0 |  |  |
| ShipNumXY | 4057 | 11 | 0 |  |  |
| GoToMinesXY | 4081 | 14 | 0 |  |  |
| GoToIonXY | 4096 | 14 | 0 |  |  |
| GoToWormXY | 4111 | 14 | 0 |  |  |
| GoToUfoXY | 4126 | 14 | 0 |  |  |
| GoToMarkXY | 4141 | 15 | 0 |  |  |
| ObjList | 4157 | 167 | 0 |  |  |
| &nbsp;&nbsp;Highlight | 4174 | 6 | 1 |  |  |
| CheckClone | 4325 | 20 | 0 |  |  |
| HullTypes | 4346 | 77 | 0 |  |  |
| &nbsp;&nbsp;ScanAllHulls | 4351 | 22 | 1 |  |  |
| SayMoving | 4424 | 64 | 0 |  |  |
| SayMission | 4489 | 52 | 0 |  |  |
| WebSweepLine | 4547 | 49 | 0 |  |  |
| &nbsp;&nbsp;RealMission | 4553 | 4 | 1 |  |  |
| &nbsp;&nbsp;InWeb | 4557 | 4 | 1 |  |  |
| ShipInfo | 4597 | 592 | 0 |  |  |
| MineInfo | 5190 | 176 | 0 |  |  |
| IonInfo | 5367 | 33 | 0 |  |  |
| NuWormInfo | 5402 | 42 | 0 |  |  |
| &nbsp;&nbsp;L | 5405 | 4 | 1 |  |  |
| WormInfo | 5445 | 72 | 0 |  |  |
| StellarInfo | 5519 | 93 | 0 |  |  |
| &nbsp;&nbsp;L | 5521 | 6 | 1 |  |  |
| UFOInfo | 5613 | 39 | 0 |  |  |
| MarkInfo | 5653 | 50 | 0 |  |  |
| ObjInfo | 5704 | 54 | 0 |  |  |
| MouseMove | 5759 | 27 | 0 |  |  |
| GetObjectCoord | 5787 | 49 | 0 |  |  |
| MouseLtPress | 5837 | 53 | 0 |  |  |
| MouseRtPress | 5895 | 129 | 0 |  |  |
| SetMark | 6028 | 137 | 0 |  |  |
| &nbsp;&nbsp;DrawS | 6037 | 9 | 1 |  |  |
| ClearMark | 6166 | 18 | 0 |  |  |
| AssignMarkText | 6185 | 37 | 0 |  |  |
| MarkAlignment | 6223 | 53 | 0 |  |  |
| &nbsp;&nbsp;DrawA | 6228 | 7 | 1 |  |  |
| RmxEdit | 6279 | 30 | 0 |  |  |
| SetMarkRadius | 6310 | 29 | 0 |  |  |
| NextPoint | 6381 | 29 | 0 |  |  |
| AlignWayPoint | 6411 | 55 | 0 |  |  |
| &nbsp;&nbsp;Check | 6418 | 17 | 1 |  |  |
| SetWayPoint | 6467 | 49 | 0 |  |  |
| TurnsInMemory | 6544 | 37 | 0 |  |  |
| ChangeMineBeams | 6583 | 6 | 0 |  |  |
| ChangeSweepBeams | 6590 | 18 | 0 |  |  |
| ChangeAmmoBeams | 6609 | 7 | 0 |  |  |
| ResetMouseAndVideo | 6619 | 9 | 0 |  |  |
| DisplayShipFunctions | 6629 | 15 | 0 |  |  |
| Main | 6648 | 489 | 0 |  |  |

## vpa64/src/vpa/vpa3.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| CalcTaxes | 94 | 55 | 0 | ja |  |
| SelectShip | 150 | 37 | 0 | ja | 82 % |
| FindPlanet | 188 | 29 | 0 | ja | 64 % |
| FindShip | 218 | 40 | 0 | ja | 80 % |
| GoTurn | 259 | 28 | 0 | ja | 85 % |
| DrawUserCircle | 288 | 28 | 0 | ja | 96 % |
| DrawRange | 319 | 21 | 0 | ja | 94 % |
| DrawHYPCircles | 342 | 18 | 0 | ja | 86 % |
| MoreInfoOnMinefield | 361 | 84 | 0 | ja |  |
| AdjustMinefieldUnits | 446 | 4 | 0 | ja | 100 % |
| AdjustMinefieldRadius | 451 | 136 | 0 | ja | 73 % |
| DrawMineCircleRadius | 588 | 52 | 0 | ja | 64 % |
| DrawMineCircle | 641 | 86 | 0 | ja | 46 % |
| TimeShift | 729 | 30 | 0 | ja | 54 % |
| InputHull | 760 | 14 | 0 | ja |  |
| ForgetShip | 775 | 17 | 0 | ja | 92 % |
| SetWarp | 793 | 27 | 0 | ja | 100 % |
| NuBaseHere | 822 | 9 | 0 | ja |  |
| SetFCode | 832 | 66 | 0 | ja | 88 % |
| RandAllPCodes | 899 | 19 | 0 | ja |  |
| PBPInfo | 919 | 75 | 0 | ja | 63 % |
| SetName | 995 | 21 | 0 | ja | 72 % |
| NuMissionOK | 1019 | 42 | 0 | ja | 81 % |
| ChooseMission | 1062 | 200 | 0 | ja | 100 % |
| &nbsp;&nbsp;MitOK | 1076 | 5 | 1 | ja | 100 % |
| GetExpShip | 1263 | 10 | 0 | ja |  |
| SetMission | 1275 | 107 | 0 | ja | 50 % |
| ChooseEnemy | 1383 | 12 | 0 | ja | 100 % |
| SetEnemy | 1396 | 21 | 0 | ja | 94 % |
| UnloadShip | 1418 | 29 | 0 | ja |  |
| UnloadAllShips | 1448 | 15 | 0 | ja |  |
| LoadForBuild | 1464 | 95 | 0 | ja | 100 % |
| &nbsp;&nbsp;HowMany | 1468 | 44 | 1 | ja |  |
| ChgSupplies | 1560 | 11 | 0 | ja | 100 % |
| ChgFunds | 1572 | 11 | 0 | ja | 100 % |
| SellSupplies | 1584 | 5 | 0 | ja | 100 % |
| SoldSupp | 1590 | 13 | 0 | ja | 100 % |
| BuildStructures | 1604 | 130 | 0 | ja | 100 % |
| &nbsp;&nbsp;PutNum | 1614 | 7 | 1 | ja | 100 % |
| &nbsp;&nbsp;BuildStruct | 1621 | 41 | 1 | ja | 84 % |
| SellSupp | 1735 | 57 | 0 | ja |  |
| BuildBase | 1793 | 24 | 0 | ja | 18 % |
| CancelBase | 1818 | 21 | 0 | ja | 90 % |
| IncreaseBaseDefense | 1840 | 103 | 0 | ja | 100 % |
| &nbsp;&nbsp;WriteRes | 1849 | 8 | 1 | ja | 100 % |
| &nbsp;&nbsp;BuildBDef | 1857 | 31 | 1 | ja | 57 % |
| NuTradeStationNear | 1946 | 24 | 0 | ja |  |
| NuOrderOK | 1972 | 16 | 0 | ja |  |
| BaseOrdText | 1993 | 35 | 0 | ja |  |
| BaseOrdHelp | 2029 | 45 | 0 | ja |  |
| SetBaseOrder | 2075 | 70 | 0 | ja | 68 % |
| TFBuilt | 2146 | 15 | 0 | ja | 100 % |
| BuyTF | 2162 | 136 | 0 | ja | 100 % |
| &nbsp;&nbsp;WriteBTFs | 2173 | 12 | 1 | ja | 92 % |
| &nbsp;&nbsp;BuyIt | 2185 | 38 | 1 | ja |  |
| BuyShipTF | 2299 | 36 | 0 | ja | 21 % |
| BuyBaseTF | 2336 | 26 | 0 | ja | 92 % |
| Min20 | 2363 | 4 | 0 | ja |  |
| Shipment | 2379 | 185 | 0 | ja | 100 % |
| &nbsp;&nbsp;PutNum | 2389 | 8 | 1 | ja | 100 % |
| &nbsp;&nbsp;MoveCargo | 2397 | 59 | 1 | ja | 68 % |
| TransferCargo | 2565 | 247 | 0 |  |  |
| &nbsp;&nbsp;PrepareShipTransfer | 2586 | 15 | 1 |  |  |
| &nbsp;&nbsp;TransferShipCargo | 2602 | 19 | 1 |  |  |
| &nbsp;&nbsp;Min20 | 2622 | 4 | 1 |  |  |
| &nbsp;&nbsp;EnableTF | 2627 | 12 | 1 |  |  |
| UpgradeBaseTech | 2813 | 120 | 0 |  |  |
| &nbsp;&nbsp;WriteIt | 2825 | 8 | 1 |  |  |
| &nbsp;&nbsp;UpgradeTech | 2833 | 35 | 1 |  |  |
| FixOrRecycleShip | 2934 | 13 | 0 |  |  |
| FixOrRecycle | 2948 | 14 | 0 |  |  |
| BuildClone | 2963 | 11 | 0 |  |  |
| SameOwner | 2975 | 7 | 0 |  |  |
| NextPlanet | 2983 | 18 | 0 |  |  |
| NextBase | 3002 | 18 | 0 |  |  |
| NextShip | 3021 | 16 | 0 |  |  |
| NextActivePlanet | 3038 | 19 | 0 |  |  |
| NextActiveBase | 3058 | 20 | 0 |  |  |
| NextActiveShip | 3079 | 17 | 0 |  |  |
| SwitchActive | 3097 | 9 | 0 |  |  |
| NextMines | 3107 | 19 | 0 |  |  |
| NextIon | 3127 | 16 | 0 |  |  |
| NextWorm | 3144 | 16 | 0 |  |  |
| NextUFO | 3161 | 16 | 0 |  |  |
| ChangePassword | 3178 | 53 | 0 |  |  |
| ResetShipsInWarp | 3232 | 38 | 0 |  |  |
| OKShip | 3271 | 80 | 0 |  |  |
| DrawWarpCircles | 3360 | 76 | 0 |  |  |
| &nbsp;&nbsp;DrawWarpCircle | 3362 | 24 | 1 |  |  |
| &nbsp;&nbsp;DrawWarpShip | 3387 | 11 | 1 |  |  |
| &nbsp;&nbsp;DrawWarpPlanet | 3399 | 7 | 1 |  |  |
| DrawWarpCirclesSelect | 3437 | 36 | 0 |  |  |
| PlanetYnfoSelect | 3496 | 50 | 0 |  |  |
| DrawPlanetYnfos | 3547 | 51 | 0 |  |  |
| &nbsp;&nbsp;DrawYnfoCircle | 3549 | 10 | 1 |  |  |
| &nbsp;&nbsp;DrawYnfoPlanet | 3560 | 19 | 1 |  |  |

## vpa64/src/vpa/vpa4.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| WriteMiningRate | 66 | 40 | 0 | ja | 97 % |
| WriteMineral | 107 | 21 | 0 | ja | 96 % |
| WriteActivity | 129 | 11 | 0 | ja | 82 % |
| WriteIncome | 141 | 12 | 0 | ja | 90 % |
| WriteTaxes | 154 | 6 | 0 | ja | 100 % |
| SetTaxes | 161 | 77 | 0 | ja | 67 % |
| MouseGetTarget | 239 | 81 | 0 | ja |  |
| &nbsp;&nbsp;DrawLine | 245 | 10 | 1 | ja |  |
| &nbsp;&nbsp;NewPoint | 255 | 7 | 1 | ja |  |
| &nbsp;&nbsp;LockObj | 262 | 8 | 1 | ja |  |
| NearestObject | 321 | 90 | 0 | ja | 100 % |
| &nbsp;&nbsp;Check | 327 | 11 | 1 | ja | 100 % |
| Ini_Init_CMistakes | 428 | 36 | 0 | ja | 100 % |
| Ini_Init_Addon | 465 | 22 | 0 | ja | 100 % |
| MyMax | 489 | 684 | 0 | ja | 41 % |
| PlanetInfo | 1174 | 316 | 0 | ja | 79 % |
| BaseStorage | 1491 | 85 | 0 | ja | 100 % |
| &nbsp;&nbsp;Say | 1498 | 10 | 1 | ja | 75 % |
| &nbsp;&nbsp;SLine | 1508 | 9 | 1 | ja | 100 % |
| LastBuilt | 1577 | 22 | 0 | ja | 32 % |
| BaseInfo | 1599 | 132 | 0 | ja | 59 % |
| DoChooseNumber | 1732 | 67 | 0 | ja |  |
| &nbsp;&nbsp;PutNum | 1740 | 9 | 1 | ja |  |
| &nbsp;&nbsp;BuildStruct | 1750 | 5 | 1 | ja |  |
| MyCalc | 1802 | 177 | 0 | ja | 100 % |
| &nbsp;&nbsp;DrawCursor | 1808 | 8 | 1 | ja | 100 % |
| &nbsp;&nbsp;MyGetNum | 1821 | 126 | 1 | ja | 76 % |
| &nbsp;&nbsp;&nbsp;&nbsp;N2S | 1832 | 5 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;GetNums | 1838 | 13 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;ShowLine | 1852 | 6 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;ClearAll | 1859 | 4 | 2 |  |  |
| SimOwnGroundAttack | 2225 | 8 | 0 |  |  |
| SimGroundAttack | 2234 | 125 | 0 |  |  |
| &nbsp;&nbsp;AdvChooseNumber | 2261 | 59 | 1 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;PutNum | 2266 | 9 | 2 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;BuildStruct | 2276 | 5 | 2 |  |  |
| GetTeleportDataTX | 2360 | 39 | 0 |  |  |
| GetTeleportDataRX | 2400 | 47 | 0 |  |  |
| GetTeleport | 2448 | 98 | 0 |  |  |
| ShowTeleport | 2547 | 59 | 0 |  |  |
| Ini_Init_Help | 2607 | 16 | 0 |  |  |
| ShowRules | 2624 | 11 | 0 |  |  |
| Orbiter | 2637 | 92 | 0 |  |  |

## vpa64/src/vpa/vpadata.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| CheckMem | 1216 | 4 | 0 |  |  |
| LockReservedMemory | 1221 | 6 | 0 |  |  |
| UnLockReservedMemory | 1228 | 7 | 0 |  |  |
| Distance2 | 1236 | 12 | 0 |  |  |
| Distance | 1249 | 3 | 0 |  |  |
| Distance2Wrap | 1253 | 14 | 0 |  |  |
| Ceil | 1269 | 6 | 0 |  |  |
| ERND | 1276 | 18 | 0 |  |  |
| TSearch | 1296 | 7 | 0 |  |  |
| PSearchXY | 1304 | 12 | 0 |  |  |
| PSearchNm | 1317 | 21 | 0 |  |  |
| PDSearch | 1339 | 7 | 0 |  |  |
| BDSearch | 1347 | 7 | 0 |  |  |
| BaseFromDat | 1356 | 8 | 0 |  |  |
| BaseToDat | 1365 | 7 | 0 |  |  |
| BaseFromOld | 1374 | 6 | 0 |  |  |
| BaseToOld | 1381 | 5 | 0 |  |  |
| BaseFromN | 1390 | 10 | 0 |  |  |
| BaseHas48 | 1401 | 7 | 0 |  |  |
| Hull48Get | 1411 | 52 | 0 |  |  |
| ReadTrueHull | 1467 | 86 | 0 |  |  |
| ReadBaseDat | 1554 | 6 | 0 |  |  |
| Base11Get | 1565 | 43 | 0 |  |  |
| TH48Ptr | 1610 | 4 | 0 |  |  |
| Base11Save | 1615 | 71 | 0 |  |  |
| LoadBDis | 1687 | 14 | 0 |  |  |
| ShipIsHere | 1702 | 6 | 0 |  |  |
| ShipIsCloaking | 1709 | 6 | 0 |  |  |
| MSearchXY | 1716 | 11 | 0 |  |  |
| EraseGameFile | 1729 | 7 | 0 |  |  |
| OpenFile | 1737 | 17 | 0 |  |  |
| BaseOrdName | 1764 | 7 | 0 |  |  |
| OpenData | 1772 | 19 | 0 |  |  |
| Exists | 1792 | 14 | 0 |  |  |
| OpenRW | 1807 | 13 | 0 |  |  |
| OpenW | 1821 | 13 | 0 |  |  |
| CloseData | 1835 | 4 | 0 |  |  |
| NewBuildQData | 1841 | 7 | 0 |  |  |
| NewPlanetExpData | 1850 | 7 | 0 |  |  |
| NewShipExpData | 1859 | 7 | 0 |  |  |
| ShipExperience | 1870 | 15 | 0 |  |  |
| PlanetExperience | 1888 | 8 | 0 |  |  |
| BuildQ | 1899 | 8 | 0 |  |  |
| PutShipExperience | 1911 | 7 | 0 |  |  |
| PutPlanetExperience | 1921 | 7 | 0 |  |  |
| PutBuildQ | 1930 | 7 | 0 |  |  |
| ClearRepairs | 1940 | 10 | 0 |  |  |
| AddRepair | 1953 | 19 | 0 |  |  |
| ConvertDatabase6 | 2005 | 155 | 0 |  |  |
| &nbsp;&nbsp;GoodHdr | 2021 | 10 | 1 |  |  |
| &nbsp;&nbsp;CopyBytes | 2031 | 11 | 1 |  |  |
| &nbsp;&nbsp;PadBytes | 2042 | 11 | 1 |  |  |
| ReadTurnList | 2161 | 87 | 0 |  |  |
| &nbsp;&nbsp;AddTurn | 2169 | 19 | 1 |  |  |
| NewTurnData | 2249 | 8 | 0 |  |  |
| DisposeTurnData | 2258 | 29 | 0 |  |  |
| FreeDataMemory | 2288 | 20 | 0 |  |  |
| DBFileThere | 2310 | 10 | 0 |  |  |
| DBFileName | 2322 | 12 | 0 |  |  |
| DBGetBlock | 2337 | 46 | 0 |  |  |
| DBRestoreFiles | 2386 | 31 | 0 |  |  |
| LoadTurnData | 2418 | 274 | 0 |  |  |
| &nbsp;&nbsp;BadNum | 2431 | 5 | 1 |  |  |
| &nbsp;&nbsp;CheckIonTrail | 2436 | 14 | 1 |  |  |
| &nbsp;&nbsp;&nbsp;&nbsp;Far | 2437 | 6 | 2 |  |  |
| &nbsp;&nbsp;NoMem | 2450 | 9 | 1 |  |  |
| SetSPlan | 2693 | 15 | 0 |  |  |
| SetTurn | 2709 | 10 | 0 |  |  |
| CreateMark | 2720 | 29 | 0 |  |  |
| EraseMark | 2750 | 14 | 0 |  |  |
| SetMarkText | 2765 | 34 | 0 |  |  |
| GetMarkText | 2800 | 18 | 0 |  |  |
| PlanetIncome | 2819 | 38 | 0 |  |  |
| MiningRate | 2858 | 29 | 0 |  |  |
| MaxPlanetStruct | 2888 | 10 | 0 |  |  |
| HissHChange | 2899 | 4 | 0 |  |  |
| GetShipsOverPlanet | 2904 | 57 | 0 |  |  |
| CHappyChange | 2963 | 24 | 0 |  |  |
| NHappyChange | 2988 | 36 | 0 |  |  |
| CalcMaxPop | 3026 | 229 | 0 |  |  |
| ClimateType | 3256 | 6 | 0 |  |  |
| PlName | 3263 | 11 | 0 |  |  |
| Location | 3275 | 36 | 0 |  |  |
| HullFit | 3312 | 4 | 0 |  |  |
| OwnShipDesign | 3317 | 10 | 0 |  |  |
| FuelCargoMass | 3328 | 19 | 0 |  |  |
| StdTowPtrID | 3352 | 14 | 0 |  |  |
| StdTowPtr | 3368 | 15 | 0 |  |  |
| TimDist | 3396 | 46 | 0 |  |  |
| &nbsp;&nbsp;BitCount | 3401 | 6 | 1 |  |  |
| CalcMassMove | 3443 | 26 | 0 |  |  |
| NuExtraAlchemy | 3470 | 6 | 0 |  |  |
| NuFuelMods | 3480 | 16 | 0 |  |  |
| CalcMove | 3497 | 310 | 0 |  |  |
| &nbsp;&nbsp;CorrectShipMass | 3514 | 65 | 1 |  |  |
| &nbsp;&nbsp;CalcMoveTim | 3580 | 46 | 1 |  |  |
| &nbsp;&nbsp;RoundAway | 3639 | 4 | 1 |  |  |
| &nbsp;&nbsp;CalcMovePHOST | 3644 | 43 | 1 |  |  |
| CalcMovement | 3808 | 26 | 0 |  |  |
| SetShipMass | 3899 | 7 | 0 |  |  |
| RandomFCode | 3907 | 11 | 0 |  |  |
| IonWarpRange | 3934 | 11 | 0 |  |  |
| IonWarpChance | 3947 | 10 | 0 |  |  |
| IonNextPos | 3959 | 9 | 0 |  |  |
| IonDrags | 3978 | 10 | 0 |  |  |
| IonDragHost | 3992 | 47 | 0 |  |  |
| IonDragAt | 4040 | 47 | 0 |  |  |
| IonT0 | 4095 | 6 | 0 |  |  |
| IonFixLoad | 4102 | 30 | 0 |  |  |
| IonFixed | 4133 | 12 | 0 |  |  |
| IonFixSet | 4146 | 32 | 0 |  |  |
| InterdictField | 4187 | 25 | 0 |  |  |
| NuShipScan | 4214 | 5 | 0 |  |  |
| EnemySees | 4222 | 17 | 0 |  |  |
| EnemySeesShip | 4243 | 25 | 0 |  |  |
| SubspaceMove | 4275 | 19 | 0 |  |  |
| HeldBy | 4298 | 36 | 0 |  |  |
| TowBlockedBy | 4336 | 17 | 0 |  |  |
| InterdictCatch | 4357 | 19 | 0 |  |  |
| InterdictInfo | 4377 | 60 | 0 |  |  |
| HostMove | 4442 | 18 | 0 |  |  |
| EscapePoint | 4470 | 41 | 0 |  |  |
| &nbsp;&nbsp;AT2 | 4475 | 6 | 1 |  |  |
| NuHypWellMiss | 4515 | 23 | 0 |  |  |
| EscAngle | 4540 | 6 | 0 |  |  |
| EscCompute | 4550 | 51 | 0 |  |  |
| EnemyHere | 4603 | 14 | 0 |  |  |
| HardenedMines | 4619 | 5 | 0 |  |  |
| ChangeData | 4625 | 7 | 0 |  |  |
| SimBlock | 4634 | 11 | 0 |  |  |
| SimRiskOf | 4646 | 5 | 0 |  |  |
| IfChanged | 4652 | 5 | 0 |  |  |
| IsShipFunc3 | 4659 | 20 | 0 |  |  |
| IsShipFunc | 4681 | 4 | 0 |  |  |
| EnumNewShipFunctions | 4686 | 11 | 0 |  |  |
| EnumExistingShipFunctions | 4698 | 17 | 0 |  |  |
| FreeShipFuncQueryResult | 4716 | 4 | 0 |  |  |
| IsHullFunc | 4722 | 8 | 0 |  |  |
| IsShipFunc | 4732 | 4 | 0 |  |  |
| RealShipOwner | 4739 | 6 | 0 |  |  |
| IsAllied | 4746 | 12 | 0 |  |  |
| ChunnelMinFuel | 4764 | 4 | 0 |  |  |
| ChunnelDistOK | 4769 | 5 | 0 |  |  |
| ChunnelOwnerOK | 4775 | 13 | 0 |  |  |
| ControlPosition | 4789 | 7 | 0 |  |  |
| Round | 4800 | 7 | 0 |  |  |
| UnderTow | 4809 | 16 | 0 |  |  |
| InGravityWell | 4827 | 10 | 0 |  |  |
| NextTurnOnPlanet | 4837 | 20 | 0 |  |  |
| ShipID | 4858 | 13 | 0 |  |  |
| PlanetID | 4871 | 13 | 0 |  |  |
| GetBaseCost | 4887 | 13 | 0 |  |  |
| GetFighterCost | 4902 | 13 | 0 |  |  |
| GetShipFighterCost | 4917 | 13 | 0 |  |  |
| GetFreeFighterCost | 4932 | 13 | 0 |  |  |
| GetMaxFightersOnBase | 4947 | 8 | 0 |  |  |
| GetMaxDefenseOnBase | 4957 | 8 | 0 |  |  |
| PlanetIdOf | 4966 | 9 | 0 |  |  |
| NuAdvOn | 4976 | 4 | 0 |  |  |
| NuQuantumShown | 4981 | 7 | 0 |  |  |
| NuPlanetoid | 4989 | 4 | 0 |  |  |
| NuPlanetoidMaxFor | 4997 | 14 | 0 |  |  |
| NuPlanetoidMaxClans | 5012 | 9 | 0 |  |  |
| NuOverpop | 5024 | 12 | 0 |  |  |
| RmxLineId | 5049 | 13 | 0 |  |  |
| RmxStars | 5063 | 4 | 0 |  |  |
| RmxSplit | 5068 | 13 | 0 |  |  |
| RmxGet | 5082 | 35 | 0 |  |  |
| RmxPut | 5120 | 68 | 0 |  |  |
| &nbsp;&nbsp;NewLine | 5126 | 13 | 1 |  |  |
| NuBaseTypeOf | 5189 | 13 | 0 |  |  |
| NuMaxBaseDef | 5203 | 9 | 0 |  |  |
| NuMaxBaseFig | 5213 | 9 | 0 |  |  |
| BaseIdOf | 5223 | 9 | 0 |  |  |
| PlanetoidBaseCost | 5233 | 8 | 0 |  |  |
| PlanetCanBuildBase | 5242 | 11 | 0 |  |  |
| PlanetMayBuildBase | 5254 | 30 | 0 |  |  |
| PlanetCanBuildFighter | 5286 | 10 | 0 |  |  |
| InitVPAData | 5297 | 9 | 0 |  |  |
| GetSafeWarp | 5309 | 10 | 0 |  |  |
| GetOptimalWarp | 5322 | 40 | 0 |  |  |
| Unity_Disassemble | 5364 | 13 | 0 |  |  |
| CutShipNames | 5378 | 29 | 0 |  |  |
| StartLog | 5410 | 24 | 0 |  |  |
| PlCfg | 5437 | 4 | 0 |  |  |
| PlOwn | 5442 | 4 | 0 |  |  |
| FCodeNumeric | 5449 | 29 | 0 |  |  |
| ShipBattleOrder | 5479 | 19 | 0 |  |  |
| PlanetBattleOrder | 5499 | 10 | 0 |  |  |
| PlanetBattleOrderAt | 5510 | 14 | 0 |  |  |
| BattleOrderSortKey | 5530 | 44 | 0 |  |  |

## vpa64/src/vpa/vpaexit.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| SaveData | 36 | 460 | 0 | ja | 77 % |
| SaveGameData | 497 | 109 | 0 | ja | 100 % |
| &nbsp;&nbsp;OpenCtrl | 507 | 4 | 1 | ja | 100 % |
| &nbsp;&nbsp;WriteNewPassword | 511 | 18 | 1 | ja |  |
| &nbsp;&nbsp;ReadAndSum | 529 | 13 | 1 | ja | 100 % |
| Greets | 607 | 1 | 0 | ja |  |
| WriteGreeting | 610 | 34 | 0 | ja | 100 % |
| &nbsp;&nbsp;GetGreetStr | 618 | 6 | 1 | ja |  |
| SaveScr | 645 | 11 | 0 | ja | 88 % |
| SaveActList | 657 | 14 | 0 | ja | 100 % |
| SaveAll | 672 | 31 | 0 | ja | 92 % |
| SaveChanges | 704 | 8 | 0 | ja | 71 % |
| QuitVPA | 713 | 31 | 0 | ja | 81 % |

## vpa64/src/vpa/vpainit.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| InvalidParm | 63 | 5 | 0 | ja |  |
| Parameters | 69 | 110 | 0 | ja | 100 % |
| &nbsp;&nbsp;WriteFeature | 76 | 6 | 1 | ja |  |
| EraseBoundMarkers | 180 | 7 | 0 | ja |  |
| MayBeThatShip | 188 | 16 | 0 | ja | 88 % |
| BackTrack | 205 | 54 | 0 | ja | 25 % |
| ProcessName | 263 | 11 | 0 | ja | 80 % |
| LoadPlanetsData | 275 | 102 | 0 | ja | 100 % |
| ClearAlienShip | 378 | 6 | 0 | ja |  |
| GetShipTarget | 385 | 33 | 0 | ja | 90 % |
| CheckPHOST | 419 | 46 | 0 | ja | 95 % |
| MapInit | 466 | 8 | 0 | ja | 100 % |
| LoadMap | 475 | 96 | 0 | ja | 100 % |
| &nbsp;&nbsp;LoadXYPlan | 483 | 13 | 1 | ja | 100 % |
| &nbsp;&nbsp;MergeMaps | 496 | 46 | 1 | ja |  |
| MergeScores | 572 | 8 | 0 | ja | 100 % |
| ReadData | 581 | 685 | 0 | ja | 77 % |
| NuApplyConfig | 1272 | 31 | 0 | ja | 100 % |
| &nbsp;&nbsp;SetInt | 1273 | 10 | 1 | ja | 38 % |
| &nbsp;&nbsp;SetBool | 1283 | 13 | 1 | ja | 60 % |
| StartC | 1305 | 4 | 0 | ja | 100 % |
| StartL | 1310 | 6 | 0 | ja | 100 % |
| OpenGraph | 1317 | 92 | 0 | ja | 100 % |
| &nbsp;&nbsp;GrErr | 1321 | 8 | 1 | ja | 67 % |
| CheckOutMap | 1410 | 49 | 0 | ja | 67 % |
| InitMouse | 1460 | 28 | 0 | ja | 85 % |
| DecryptPassword | 1489 | 15 | 0 | ja | 100 % |
| HavePassword | 1505 | 7 | 0 | ja |  |
| CheckDataFiles | 1513 | 92 | 0 | ja | 62 % |
| CheckNewRST | 1606 | 90 | 0 | ja | 49 % |
| CheckPassword | 1697 | 60 | 0 | ja | 30 % |
| InitHelp | 1758 | 4 | 0 | ja | 100 % |
| LoadDistanceTable | 1763 | 13 | 0 | ja | 82 % |
| InitMarkers | 1777 | 12 | 0 | ja | 100 % |
| StartVPA | 1790 | 58 | 0 | ja | 96 % |

## vpa64/src/cc/ccfileut.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| IsPathSep | 75 | 4 | 0 | ja |  |
| AppendExt | 86 | 11 | 0 | ja |  |
| ReadStrD | 107 | 38 | 0 | ja | 87 % |
| ReadStr | 149 | 4 | 0 | ja | 100 % |
| ReadBuf | 163 | 19 | 0 | ja |  |
| InitBuf | 186 | 6 | 0 | ja | 100 % |
| FrobFN | 197 | 7 | 0 | ja |  |
| GetFAttr | 209 | 4 | 0 | ja |  |
| EraseFile | 218 | 5 | 0 | ja | 100 % |
| RenameFile | 228 | 5 | 0 | ja |  |

## vpa64/src/cc/hullfunc.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| MemoryFailure | 184 | 5 | 0 | ja |  |
| GetShipExperience | 190 | 4 | 0 | ja | 100 % |
| GetPossibleExperienceLevels | 195 | 7 | 0 | ja | 100 % |
| IsFunctionExistOnThisHost | 203 | 11 | 0 | ja | 37 % |
| Upstr | 215 | 5 | 0 | ja | 100 % |
| Split | 224 | 11 | 0 | ja | 80 % |
| Strip | 236 | 4 | 0 | ja |  |
| MemoryFailure | 248 | 4 | 0 |  |  |
| GetShipExperience | 256 | 4 | 0 |  |  |
| GetPossibleExperienceLevels | 266 | 12 | 0 |  |  |
| IsFunctionExistOnThisHost | 283 | 13 | 0 |  |  |
| GetBasicFunctionByName | 320 | 21 | 0 | ja | 65 % |
| GetFunctionId | 372 | 41 | 0 | ja | 31 % |
| GetFunctionDef | 418 | 12 | 0 | ja | 67 % |
| GetFunctionFromHostId | 435 | 14 | 0 | ja |  |
| AddFunctionToHull | 491 | 30 | 0 | ja | 96 % |
| EnumHullfuncsForHull | 536 | 39 | 0 | ja | 100 % |
| HullDoes | 584 | 33 | 0 | ja | 91 % |
| FindRacialAbilities | 622 | 41 | 0 | ja | 32 % |
| AddFunctionToShip | 685 | 21 | 0 | ja |  |
| EnumHullfuncsForShip | 718 | 29 | 0 | ja | 55 % |
| ShipDoes | 751 | 29 | 0 | ja | 52 % |
| EnumHullfuncs | 781 | 23 | 0 | ja | 88 % |
| LoadDefaultHullfuncs | 815 | 57 | 0 | ja | 100 % |
| LoadBlankHullfuncs | 876 | 6 | 0 | ja | 100 % |
| LoadHullfuncPart | 889 | 203 | 0 | ja | 100 % |
| &nbsp;&nbsp;IncludeHullNum | 903 | 12 | 1 | ja | 78 % |
| &nbsp;&nbsp;ParseAllowed | 916 | 58 | 1 | ja | 60 % |
| GetBasicFunctionName | 1098 | 10 | 0 | ja |  |
| GetBasicFunctionTitle | 1109 | 9 | 0 | ja | 83 % |
| AddSpecialDef | 1122 | 9 | 0 | ja |  |
| AddShipFunctions | 1135 | 8 | 0 | ja |  |
| InitHullfunc | 1147 | 10 | 0 | ja | 82 % |
| DoneHullfunc | 1161 | 19 | 0 | ja |  |
| NuAdvancedCloak | 1184 | 10 | 0 | ja | 100 % |
| LoadHullfuncFile | 1196 | 10 | 0 | ja | 100 % |
| SortHullfuncArray | 1212 | 15 | 0 | ja |  |
| CompareLevelMask | 1228 | 13 | 0 | ja |  |
| SortForNewShip | 1244 | 15 | 0 | ja |  |
| FormatLevelMask | 1262 | 39 | 0 | ja |  |
| FormatRaceMask | 1302 | 36 | 0 | ja |  |
| ShipOrHullDoes | 1340 | 21 | 0 | ja | 80 % |
| ShipHasAnySpecificHullfunc | 1364 | 4 | 0 | ja |  |
| HaveAnyRacialAbilities | 1369 | 4 | 0 | ja |  |

## vpa64/src/cc/msgwin.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| ReadkeyUC | 78 | 4 | 0 | ja |  |
| AddStr | 86 | 11 | 0 | ja |  |
| CountLines | 101 | 37 | 0 | ja |  |
| OutFormatted | 145 | 46 | 0 | ja |  |
| OutFormattedStr | 195 | 7 | 0 | ja |  |
| CTextWindow.Init | 220 | 23 | 0 |  |  |
| CTextWindow.DrawInterior | 244 | 10 | 0 |  |  |
| Hack | 258 | 7 | 0 | ja |  |
| NMessageBox | 271 | 50 | 0 | ja |  |
| NMessageDlg | 325 | 139 | 0 | ja |  |
| NYesNo | 466 | 4 | 0 | ja |  |
| NYesNoCancel | 472 | 4 | 0 | ja |  |
| NMemError | 478 | 5 | 0 | ja |  |
| Warning | 485 | 6 | 0 | ja |  |

## vpa64/src/cc/phostm.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| FreePHostCommand | 227 | 4 | 0 | ja | 100 % |
| IsUniqId | 232 | 4 | 0 | ja | 100 % |
| GetPHostCmd | 240 | 9 | 0 | ja | 80 % |
| SetPHostCmd | 257 | 23 | 0 | ja | 76 % |
| LoadPHostCommands | 285 | 21 | 0 | ja | 95 % |
| PHostCommandString | 310 | 33 | 0 | ja | 100 % |
| &nbsp;&nbsp;MakeCommand | 314 | 5 | 1 | ja |  |
| MailPHostCommands | 348 | 27 | 0 | ja |  |
| SavePHostCommandsI | 379 | 36 | 0 | ja | 96 % |
| SavePHostCommands | 416 | 4 | 0 | ja | 100 % |
| FreePHostCommands | 424 | 16 | 0 | ja | 89 % |
| GetRCFlag | 446 | 27 | 0 | ja |  |
| GetNewRCFlag | 478 | 15 | 0 | ja |  |
| RemovePHostCmd | 497 | 15 | 0 | ja | 59 % |
| BringShipIntoRCState | 532 | 29 | 0 | ja |  |
| NRemoteControl | 566 | 35 | 0 | ja |  |
| NGive | 602 | 27 | 0 | ja |  |
| CRenameRaceWindow.DrawInterior | 638 | 10 | 0 |  |  |
| RenameMyRace | 649 | 42 | 0 |  |  |
| CAlliancePanel.Init | 725 | 13 | 0 |  |  |
| CAlliancePanel.DrawPart | 739 | 97 | 0 |  |  |
| CAlliancePanel.Accessible | 837 | 4 | 0 |  |  |
| CAlliancePanel.Handle | 842 | 32 | 0 |  |  |
| CAlliancePanel.SetState | 875 | 5 | 0 |  |  |
| ReadAllianceCommands | 884 | 40 | 0 |  |  |
| GenAllianceString | 928 | 14 | 0 |  |  |
| SendAllianceCommands | 946 | 45 | 0 |  |  |
| ReadTAllianceCommands | 995 | 19 | 0 |  |  |
| SendTAllianceCommands | 1018 | 18 | 0 |  |  |
| InitAlliances | 1042 | 34 | 0 |  |  |
| CAllyWindow.DrawInterior | 1084 | 14 | 0 |  |  |
| DisplayGenAllianceConfig | 1102 | 24 | 0 |  |  |
| RegenGenOffers | 1130 | 16 | 0 |  |  |
| SendGenAllianceCommands | 1147 | 6 | 0 |  |  |
| EditAlliances | 1159 | 98 | 0 |  |  |
| PMatch | 1265 | 17 | 0 | ja | 100 % |
| FindWord | 1286 | 15 | 0 | ja | 100 % |
| ParseCmdFileLine | 1306 | 19 | 0 | ja | 92 % |
| ReverseEngineerPHostCommand | 1331 | 96 | 0 | ja | 29 % |
| IsPHostMessageIntroducer | 1432 | 7 | 0 | ja |  |
| MaybeRequestPConfig | 1441 | 14 | 0 |  |  |
| AddBattleResult | 1461 | 14 | 0 | ja |  |
| FreeBattleResults | 1476 | 9 | 0 | ja |  |
| GetBattleResult | 1486 | 14 | 0 | ja |  |
| AddBuildQueueEntry | 1507 | 9 | 0 | ja |  |
| GetQueueEntry | 1517 | 6 | 0 | ja | 83 % |
| FreeQueueEntries | 1524 | 7 | 0 | ja |  |
| AddUnitScore | 1543 | 23 | 0 | ja |  |
| AddUnitScoreEntry | 1568 | 25 | 0 | ja |  |
| FreeScores | 1595 | 12 | 0 | ja |  |
| GetUnitScore | 1609 | 9 | 0 | ja |  |
| GetUnitScoreEntry | 1620 | 13 | 0 | ja |  |
| GetExperienceLevel | 1634 | 10 | 0 | ja |  |
| SaveUnitScores | 1645 | 12 | 0 | ja |  |
| ClearUnitScores | 1658 | 15 | 0 | ja |  |

## vpa64/src/cc/vpacc.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| CatChar | 137 | 4 | 0 | ja |  |
| Strip1 | 142 | 4 | 0 | ja | 100 % |
| RedrawScreen | 147 | 4 | 0 | ja |  |
| Malloc | 152 | 9 | 0 | ja | 89 % |
| Realloc | 162 | 11 | 0 | ja | 92 % |
| TDosStream.Init | 180 | 5 | 0 | ja | 100 % |
| TDosStream.Done | 186 | 4 | 0 | ja | 100 % |
| TDosStream.PRead | 191 | 10 | 0 | ja | 77 % |
| TDosStream.PWrite | 202 | 10 | 0 | ja | 77 % |
| TDosStream.Seek | 213 | 4 | 0 | ja |  |
| TDosStream.GetPos | 218 | 4 | 0 | ja |  |
| TDosStream.GetSize | 223 | 9 | 0 | ja |  |
| TDosStream.Read | 233 | 7 | 0 | ja |  |
| TDosStream.Write | 241 | 6 | 0 | ja | 60 % |
| TDosStream.LSeek | 248 | 4 | 0 | ja |  |
| SimpleListbox | 264 | 18 | 0 | ja |  |
| itoa | 283 | 6 | 0 | ja |  |
| OpenFile | 294 | 15 | 0 | ja | 100 % |
| CloseFile | 313 | 5 | 0 | ja | 100 % |

## vpa64/src/unit/auxf.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| IIF | 42 | 4 | 0 | ja | 100 % |
| IIFL | 47 | 4 | 0 | ja |  |
| Within | 52 | 5 | 0 | ja |  |
| Sign | 58 | 5 | 0 | ja | 88 % |
| Min | 64 | 4 | 0 | ja | 100 % |
| Max | 69 | 4 | 0 | ja | 100 % |
| MinL | 74 | 4 | 0 | ja | 100 % |
| MaxL | 79 | 4 | 0 | ja | 100 % |
| Diff | 84 | 4 | 0 | ja | 100 % |
| Delay | 89 | 4 | 0 | ja |  |
| Sound | 94 | 4 | 0 | ja |  |
| NoSound | 99 | 4 | 0 | ja |  |
| Timer | 104 | 4 | 0 | ja | 100 % |

## vpa64/src/unit/hullhelp.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| Key | 21 | 15 | 0 | ja |  |
| HullFnText | 118 | 26 | 0 | ja |  |

## vpa64/src/unit/keyboard.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| StuffKey | 36 | 8 | 0 | ja | 86 % |
| Pump | 45 | 29 | 0 | ja | 100 % |
| FastKeyPressed | 75 | 5 | 0 |  |  |
| KeyPressed | 81 | 6 | 0 |  |  |
| ReadKey | 88 | 15 | 0 |  |  |
| PreviewKey | 104 | 5 | 0 |  |  |
| KbdFlags | 110 | 17 | 0 |  |  |

## vpa64/src/unit/mouse.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| InGraphMode | 96 | 4 | 0 | ja | 100 % |
| Dispatch | 101 | 26 | 0 | ja | 84 % |
| IsProgMove | 130 | 11 | 0 | ja | 82 % |
| PollMouse | 142 | 62 | 0 | ja | 51 % |
| LockScreen | 207 | 6 | 0 |  |  |
| UnlockScreen | 214 | 6 | 0 |  |  |
| SuspendScreenLock | 221 | 5 | 0 |  |  |
| ResumeScreenLock | 227 | 4 | 0 |  |  |
| FlushMouse | 234 | 19 | 0 |  |  |
| EnableMouse | 254 | 9 | 0 |  |  |
| DisableMouse | 264 | 4 | 0 |  |  |
| ShowMouse | 270 | 1 | 0 |  |  |
| HideMouse | 271 | 1 | 0 |  |  |
| SuspendMouse | 272 | 1 | 0 |  |  |
| ResumeMouse | 273 | 1 | 0 |  |  |
| HookMouseEvent | 275 | 8 | 0 |  |  |
| UnHookMouseEvent | 284 | 4 | 0 |  |  |
| SetPointerShape | 289 | 3 | 0 |  |  |
| SetMouseSensitivity | 293 | 3 | 0 |  |  |
| SetMouseRange | 297 | 4 | 0 |  |  |
| MoveMouse | 302 | 14 | 0 |  |  |
| AllocateStatusBuffer | 317 | 1 | 0 |  |  |
| SaveMouseStatus | 318 | 1 | 0 |  |  |
| RestoreMouseStatus | 319 | 1 | 0 |  |  |

## vpa64/src/unit/nugame.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| Reset0 | 151 | 26 | 0 | ja | 100 % |
| NuHullOf | 178 | 4 | 0 | ja | 83 % |
| IsOn | 183 | 6 | 0 | ja | 100 % |
| CutNum | 191 | 11 | 0 | ja | 93 % |
| AddStellar | 203 | 17 | 0 | ja | 97 % |
| AddWorm | 221 | 14 | 0 | ja | 94 % |
| NuWormEntry | 236 | 7 | 0 | ja | 78 % |
| NuWormTwoWay | 244 | 9 | 0 | ja |  |
| NuNeutronStar | 254 | 4 | 0 | ja | 100 % |
| CeilL | 259 | 7 | 0 | ja | 100 % |
| NuSegDist | 267 | 12 | 0 | ja | 94 % |
| NuRadiationAt | 280 | 14 | 0 | ja | 100 % |
| NuRadiationSeg | 295 | 15 | 0 | ja | 88 % |
| NuRadiationPath | 313 | 21 | 0 | ja | 92 % |
| NuNebulaIntensity | 335 | 14 | 0 | ja | 87 % |
| NuNebulaVisibility | 350 | 4 | 0 | ja |  |
| NuBlackHoleBand | 355 | 17 | 0 | ja | 71 % |
| NuCoreOnCourse | 373 | 9 | 0 | ja | 80 % |
| RelNum | 384 | 10 | 0 | ja | 100 % |
| NuLoad | 395 | 217 | 0 | ja | 97 % |
| NuSet | 613 | 9 | 0 | ja | 100 % |
| NuSetOn | 623 | 2 | 0 | ja | 100 % |
| NuSetInt | 626 | 7 | 0 | ja | 100 % |
| NuFofInfo | 638 | 31 | 0 | ja | 74 % |
| NuWinInfo | 672 | 59 | 0 | ja | 24 % |
| NuRelUsed | 733 | 8 | 0 | ja | 100 % |
| NuRelName | 742 | 12 | 0 | ja | 75 % |
| NuRelLoad | 758 | 36 | 0 | ja | 48 % |
| NuRelSave | 795 | 27 | 0 | ja | 42 % |
| NuHullGravitonic | 823 | 11 | 0 | ja | 73 % |
| NuHullInterdictor | 837 | 6 | 0 | ja | 86 % |
| NuHullText | 844 | 5 | 0 | ja |  |
| NuHullSpecial | 850 | 5 | 0 | ja | 100 % |
| NuHullElusive | 856 | 11 | 0 | ja | 77 % |
| NuIsRaceHull | 868 | 7 | 0 | ja |  |

## vpa64/src/unit/pcspk.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| SpkThread | 31 | 64 | 0 |  |  |
| SpkSound | 96 | 8 | 0 |  |  |
| SpkNoSound | 105 | 4 | 0 |  |  |

## vpa64/src/unit/portwin.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| PortBeforeInitGraph | 31 | 9 | 0 |  |  |
| KeepOnTop | 45 | 21 | 0 |  |  |
| BackProc | 67 | 22 | 0 |  |  |
| BackThread | 90 | 30 | 0 |  |  |
| GoFullScreen | 121 | 20 | 0 |  |  |
| EnterFull | 148 | 8 | 0 |  |  |
| LeaveFull | 157 | 10 | 0 |  |  |
| PortToggleFullScreen | 168 | 6 | 0 |  |  |
| RefreshThread | 182 | 15 | 0 |  |  |
| PortBeforeCloseGraph | 198 | 7 | 0 |  |  |
| PortAfterInitGraph | 206 | 23 | 0 |  |  |
| SizeWindow | 230 | 24 | 0 |  |  |
| TeeWrite | 264 | 6 | 0 |  |  |
| TeeInOut | 271 | 5 | 0 |  |  |
| TeeFl | 277 | 5 | 0 |  |  |
| TeeStart | 283 | 17 | 0 |  |  |

## vpa64/src/unit/ptccrt.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| InGraphMode | 78 | 4 | 0 |  |  |
| KeyBufEmpty | 87 | 4 | 0 |  |  |
| KeyBufAdd | 92 | 11 | 0 |  |  |
| KeyBufAddUnicode | 105 | 20 | 0 |  |  |
| KeyBufAdd | 126 | 7 | 0 |  |  |
| KeyBufGet | 134 | 10 | 0 |  |  |
| GetKeyEvents | 145 | 418 | 0 |  |  |
| KeyPressed | 564 | 16 | 0 |  |  |
| ReadKey | 581 | 30 | 0 |  |  |
| ClrScr | 612 | 6 | 0 |  |  |
| ClrEol | 619 | 6 | 0 |  |  |
| GotoXY | 626 | 6 | 0 |  |  |
| TextColor | 633 | 6 | 0 |  |  |
| TextBackground | 640 | 6 | 0 |  |  |
| Delay | 647 | 6 | 0 |  |  |
| Sound | 654 | 6 | 0 |  |  |
| NoSound | 661 | 6 | 0 |  |  |

## vpa64/src/unit/strf.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| LTrim | 77 | 5 | 0 | ja | 100 % |
| RTrim | 83 | 5 | 0 | ja | 100 % |
| Trim | 89 | 5 | 0 | ja | 100 % |
| ITrim | 95 | 2 | 0 | ja | 100 % |
| RLen | 98 | 6 | 0 | ja | 100 % |
| LPad | 105 | 5 | 0 | ja | 100 % |
| RPad | 111 | 5 | 0 | ja | 100 % |
| Upper | 117 | 6 | 0 | ja | 100 % |
| Lower | 124 | 6 | 0 | ja |  |
| Capitalize | 131 | 13 | 0 | ja | 92 % |
| ProcessTabs | 145 | 14 | 0 | ja | 60 % |
| Value | 160 | 14 | 0 | ja | 93 % |
| NStr | 175 | 7 | 0 | ja | 100 % |
| NStr0 | 183 | 7 | 0 | ja | 100 % |
| NStr0Pad | 191 | 8 | 0 | ja |  |
| NStr00 | 200 | 7 | 0 | ja | 100 % |
| NSStr | 208 | 7 | 0 | ja | 100 % |
| NStrMax | 216 | 12 | 0 | ja | 100 % |
| NStrDiff | 229 | 16 | 0 | ja |  |
| Proper | 246 | 7 | 0 | ja | 100 % |
| LeftWord | 254 | 11 | 0 | ja | 100 % |
| Parse | 266 | 19 | 0 | ja | 100 % |
| StrSubst | 286 | 13 | 0 | ja | 100 % |
| StrCmp | 300 | 11 | 0 | ja | 100 % |
| PosInStr | 312 | 21 | 0 | ja | 100 % |
| ItemPos | 334 | 16 | 0 | ja | 100 % |
| ItemStr | 351 | 18 | 0 | ja | 100 % |

## vpa64/src/unit/tpcompat.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| V64Names | 74 | 28 | 0 | ja | 85 % |
| V64CopyFile | 103 | 30 | 0 | ja |  |
| V64Do | 134 | 20 | 0 | ja | 46 % |
| FileExistsDos | 155 | 2 | 0 | ja | 100 % |
| V64 | 158 | 2 | 0 | ja | 100 % |
| V64Newer | 161 | 2 | 0 | ja | 100 % |
| MaxAvail | 164 | 1 | 0 | ja | 100 % |
| MemAvail | 165 | 1 | 0 | ja | 100 % |
| AnyNonZero | 167 | 7 | 0 | ja | 100 % |
| RolSum16 | 175 | 9 | 0 | ja | 100 % |
| BiosTicks | 185 | 4 | 0 | ja | 100 % |
| RunTicks | 193 | 7 | 0 |  |  |
| SleepMs | 201 | 4 | 0 |  |  |
| PreciseDelay | 208 | 17 | 0 |  |  |
| MsTimer | 226 | 4 | 0 |  |  |
| DosOpen | 231 | 25 | 0 |  |  |
| Valid | 257 | 4 | 0 |  |  |
| DosClose | 262 | 6 | 0 |  |  |
| DosRead | 269 | 11 | 0 |  |  |
| DosWrite | 281 | 11 | 0 |  |  |
| DosSeek | 293 | 9 | 0 |  |  |
| DosGetAttr | 303 | 7 | 0 |  |  |
| DosErase | 311 | 4 | 0 |  |  |
| DosRename | 316 | 4 | 0 |  |  |
| FindShared | 321 | 20 | 0 |  |  |
| WriteSharedPlaces | 342 | 9 | 0 |  |  |
| PtcRestoreDir | 355 | 6 | 0 |  |  |
| FileTime64 | 362 | 4 | 0 |  |  |
| SecondsSinceProcessStart | 367 | 10 | 0 |  |  |
| EarlyLog | 378 | 22 | 0 |  |  |
| PtcUseGdi | 401 | 23 | 0 |  |  |
| RestoreConsoleMode | 433 | 9 | 0 |  |  |

## vpa64/src/vhlp/vhlp.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| HelpOutText | 184 | 26 | 0 | ja | 71 % |
| ShowHelp | 211 | 70 | 0 | ja | 76 % |

## vpa64/src/vhlp/vhlpmake.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| GetItem | 40 | 13 | 0 |  |  |

## vpa64/src/vhlp/vhlpshow.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| GrErr | 20 | 8 | 0 |  |  |

## randmax64/src/dirselector.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| TfrmChooseDir.Execute | 30 | 15 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |

## randmax64/src/rand_io.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| checksum | 58 | 10 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| getchecksum | 70 | 18 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| genname | 90 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| playercontrolname | 95 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| shipname | 101 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| planname | 106 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| basename | 111 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| xyname | 116 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| controlname | 121 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| bakname | 128 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| disname | 133 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| GetSignature2 | 139 | 23 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| computegenchecks | 165 | 41 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| computefizz | 207 | 36 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| computeracecontrol | 245 | 72 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| computecontrol | 319 | 60 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| write_planets | 381 | 33 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| write_ships | 415 | 37 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| write_bases | 453 | 37 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| Write_Single_Player_Data | 492 | 13 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| read_planets | 510 | 49 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| read_bases | 560 | 31 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| read_ships | 593 | 36 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_RenameFile | 632 | 12 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| clear_planets | 645 | 12 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| ReadXYData | 659 | 21 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| Read_Single_Player_Data | 681 | 6 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| Read_Playerdata | 689 | 24 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| Write_Playerdata | 714 | 14 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_InitPlayerData | 730 | 44 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| IsFileAvailable | 776 | 50 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| CheckFiles | 830 | 39 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_WritePlayerData | 872 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |

## randmax64/src/randmax.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| rm_InitRandmax | 43 | 35 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| HandleS3Command | 83 | 160 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ParseRandmaxIni | 247 | 98 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| ShowHelp | 349 | 23 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| ErrorExit | 373 | 12 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_DumpDefaultIni | 391 | 41 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ParseCommandLine | 438 | 148 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ProcessNativeTaxes | 591 | 72 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ProcessColonistTaxes | 667 | 74 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_CutTaxes | 752 | 74 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_GetPlanetCommands | 827 | 8 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ProcessBuildOrders | 840 | 151 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_NuRace | 999 | 32 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_NuNoSupplies | 1036 | 34 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ProcessPlanets | 1073 | 66 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_DetectNu | 1142 | 41 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_Main | 1187 | 69 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |

## randmax64/src/randmax_gui.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| TfrmRandmax.Button1Click | 68 | 23 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| TfrmRandmax.Randmax | 92 | 7 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| TfrmRandmax.Log | 100 | 10 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| TfrmRandmax.FormCreate | 111 | 26 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| TfrmRandmax.AlignRandmaxControls | 138 | 42 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| TGameInfo.Create | 183 | 60 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| TGameInfo.ClearControls | 244 | 10 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| TfrmRandmax.FormDestroy | 255 | 22 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| TfrmRandmax.btnAddClick | 278 | 12 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| TfrmRandmax.FindPath | 292 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| TfrmRandmax.FormResize | 297 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| TfrmRandmax.FormCanResize | 302 | 6 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |

## randmax64/src/randmax_util.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| rm_InitPlayerData | 245 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_WritePlayerData | 250 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_GetPlanetData | 255 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_IsShipExist | 260 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ShipOrbits | 264 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_GetShipData | 269 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_IsBaseExist | 274 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_GetBaseData | 279 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_SetPlanetData | 284 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_SetShipData | 289 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_SetBaseData | 294 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_LogMessage | 299 | 8 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_BuildFactories | 326 | 21 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_BuildMines | 351 | 21 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_BuildDefense | 376 | 21 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_BuildSBDefense | 401 | 27 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_BuildSBFighters | 429 | 29 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_NativeHappyChange | 472 | 24 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ColonistHappyChange | 501 | 24 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_NativeTaxToTarget | 530 | 11 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ColonistTaxToTarget | 546 | 11 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_MaxColPopulation | 563 | 22 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ColGrowthRate | 592 | 23 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_MaxNatPopulation | 621 | 18 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_NatGrowthRate | 646 | 13 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ColIncome | 664 | 10 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_NatIncome | 679 | 13 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_MaxFactories | 697 | 9 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_MaxMines | 711 | 9 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_MaxDefense | 726 | 9 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_HisssEffect | 740 | 21 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_AddFriendlyCodeToList | 765 | 8 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_AddDefaultFriendlyCodes | 777 | 12 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_DoesFCMatch | 794 | 19 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_IsFCProtected | 817 | 13 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_GenerateRandomFC | 834 | 25 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| Min | 862 | 5 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| Max | 868 | 5 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| StrTok | 878 | 25 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |

## randmax64/src/rnd_type.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| assert | 360 | 7 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| IntToStr | 369 | 7 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| BoolToStr | 377 | 7 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| LowerCase | 385 | 9 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_IsPlanetExist | 400 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_IsShipExist | 406 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_IsBaseExist | 412 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_GetPlanetData | 419 | 5 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_GetShipData | 426 | 5 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_GetBaseData | 433 | 5 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_SetPlanetData | 440 | 5 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_SetShipData | 447 | 5 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_SetBaseData | 454 | 5 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_LogMessage | 465 | 9 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_Fail | 476 | 9 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |

## randmax64/src/rnd_util.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| rm_ShipOrbits | 117 | 7 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_LogDebug | 125 | 8 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_PrintPlanet | 134 | 33 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_InitPlayerData | 177 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_WritePlayerData | 181 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_GetPlanetData | 185 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_IsPlanetExist | 189 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_IsShipExist | 193 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ShipOrbits | 197 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_GetShipData | 201 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_IsBaseExist | 205 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_GetBaseData | 209 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_SetPlanetData | 213 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_SetShipData | 217 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_SetBaseData | 221 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_LogMessage | 225 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_LogDebug | 229 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_PrintPlanet | 233 | 3 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_BuildFactories | 249 | 39 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_BuildMines | 292 | 39 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_BuildDefense | 335 | 38 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_BuildSBDefense | 377 | 36 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_BuildSBFighters | 417 | 37 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_SellSupplies | 459 | 17 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_NativeHappyChange | 490 | 28 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ColonistHappyChange | 523 | 30 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_NativeTaxToTarget | 558 | 14 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ColonistTaxToTarget | 577 | 16 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_MaxColPopulation | 599 | 22 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ColGrowthRate | 628 | 23 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_MaxNatPopulation | 657 | 18 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_NatGrowthRate | 682 | 13 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_ColIncome | 700 | 10 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_NatIncome | 715 | 14 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_Income | 733 | 8 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_NatIncomePerPercent | 748 | 13 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_StructRound | 763 | 6 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_MaxFactories | 774 | 9 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_MaxMines | 788 | 9 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_MaxDefense | 803 | 9 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_HisssEffect | 817 | 21 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_AddFriendlyCodeToList | 842 | 8 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_AddDefaultFriendlyCodes | 854 | 12 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_DoesFCMatch | 871 | 19 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_IsFCProtected | 894 | 16 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| rm_GenerateRandomFC | 914 | 25 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| Min | 942 | 5 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| Max | 948 | 5 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| StrTok | 958 | 25 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |

## randgen64/randgen64.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| MaxL | 113 | 1 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| MinL | 114 | 1 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| MinD | 115 | 1 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| CInt | 118 | 1 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| CShort | 119 | 1 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| AToI | 122 | 11 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| getIncome | 136 | 11 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| getHappinessChange | 148 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| getMaxColonistPopulation | 153 | 5 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| getMiningRate | 159 | 9 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| safetaxFor | 170 | 7 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| safetaxOf | 178 | 6 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| getNativesPopulationLimitForPlanet | 185 | 7 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| getGrowthForPlanetWith | 193 | 19 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| getGrowthForPlanet | 213 | 5 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| GetPlanet | 221 | 259 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| &nbsp;&nbsp;TryIntendedMines | 231 | 18 | 1 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| CommentPos | 481 | 7 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| GenerateOrder | 491 | 70 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| &nbsp;&nbsp;NumberAfter | 496 | 8 | 1 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| ReadPlanets | 564 | 57 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| IsStars | 628 | 4 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| IsFixed | 637 | 6 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| GenerateIni | 644 | 110 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| PrintHelp | 755 | 25 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |
| ParseArgs | 781 | 38 | 0 | ja (übersetzt) | nur als Ganzes: rand_compare.sh |

## suite/suitecon.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| IsUtf8 | 85 | 25 | 0 | siehe SUITE_PORTING.md |  |
| U | 113 | 17 | 0 | siehe SUITE_PORTING.md |  |
| UpperW | 131 | 4 | 0 | siehe SUITE_PORTING.md |  |
| PadW | 136 | 5 | 0 | siehe SUITE_PORTING.md |  |
| RepW | 142 | 8 | 0 | siehe SUITE_PORTING.md |  |
| CutW | 152 | 6 | 0 | siehe SUITE_PORTING.md |  |
| Alloc | 159 | 6 | 0 | siehe SUITE_PORTING.md |  |
| ConClear | 166 | 5 | 0 | siehe SUITE_PORTING.md |  |
| ConPut | 172 | 11 | 0 | siehe SUITE_PORTING.md |  |
| ConPutA | 184 | 11 | 0 | siehe SUITE_PORTING.md |  |
| ConFill | 196 | 7 | 0 | siehe SUITE_PORTING.md |  |
| ConAttr | 204 | 7 | 0 | siehe SUITE_PORTING.md |  |
| IsWT | 239 | 17 | 0 | siehe SUITE_PORTING.md |  |
| ConIsWT | 257 | 4 | 0 | siehe SUITE_PORTING.md |  |
| SizeFrom | 263 | 18 | 0 | siehe SUITE_PORTING.md |  |
| ConNormalWindow | 284 | 7 | 0 | siehe SUITE_PORTING.md |  |
| ApplyFont | 292 | 20 | 0 | siehe SUITE_PORTING.md |  |
| SetSize | 313 | 30 | 0 | siehe SUITE_PORTING.md |  |
| ConOpen | 344 | 52 | 0 | siehe SUITE_PORTING.md |  |
| ConClose | 397 | 20 | 0 | siehe SUITE_PORTING.md |  |
| ConCheckSize | 418 | 23 | 0 | siehe SUITE_PORTING.md |  |
| ConZoom | 442 | 26 | 0 | siehe SUITE_PORTING.md |  |
| ConFlush | 469 | 17 | 0 | siehe SUITE_PORTING.md |  |
| ConCursor | 487 | 9 | 0 | siehe SUITE_PORTING.md |  |
| ConKey | 497 | 38 | 0 | siehe SUITE_PORTING.md |  |
| ConOpen | 538 | 4 | 0 | siehe SUITE_PORTING.md |  |
| ConZoom | 543 | 1 | 0 | siehe SUITE_PORTING.md |  |
| ConIsWT | 544 | 1 | 0 | siehe SUITE_PORTING.md |  |
| ConNormalWindow | 545 | 1 | 0 | siehe SUITE_PORTING.md |  |
| ConClose | 547 | 1 | 0 | siehe SUITE_PORTING.md |  |
| ConCheckSize | 548 | 1 | 0 | siehe SUITE_PORTING.md |  |
| ConFlush | 549 | 1 | 0 | siehe SUITE_PORTING.md |  |
| ConCursor | 550 | 1 | 0 | siehe SUITE_PORTING.md |  |
| ConKey | 551 | 5 | 0 | siehe SUITE_PORTING.md |  |

## suite/suiteedit.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| L2 | 55 | 4 | 0 | siehe SUITE_PORTING.md |  |
| FontKeysDe | 62 | 4 | 0 | siehe SUITE_PORTING.md |  |
| FontKeysEn | 67 | 4 | 0 | siehe SUITE_PORTING.md |  |
| TU | 72 | 4 | 0 | siehe SUITE_PORTING.md |  |
| AddPara | 77 | 4 | 0 | siehe SUITE_PORTING.md |  |
| LoadCatalogue | 82 | 86 | 0 | siehe SUITE_PORTING.md |  |
| Match | 170 | 8 | 0 | siehe SUITE_PORTING.md |  |
| FindEntry | 179 | 7 | 0 | siehe SUITE_PORTING.md |  |
| Enc | 195 | 19 | 0 | siehe SUITE_PORTING.md |  |
| LoadFile | 215 | 25 | 0 | siehe SUITE_PORTING.md |  |
| CopyRaw | 241 | 15 | 0 | siehe SUITE_PORTING.md |  |
| VpaTemplate | 275 | 28 | 0 | siehe SUITE_PORTING.md |  |
| NewFileTemplate | 304 | 5 | 0 | siehe SUITE_PORTING.md |  |
| NewFileNote | 311 | 16 | 0 | siehe SUITE_PORTING.md |  |
| SaveFile | 328 | 23 | 0 | siehe SUITE_PORTING.md |  |
| IniSectOf | 354 | 11 | 0 | siehe SUITE_PORTING.md |  |
| IniIsKey | 366 | 13 | 0 | siehe SUITE_PORTING.md |  |
| IniSetLine | 380 | 11 | 0 | siehe SUITE_PORTING.md |  |
| IniAdd | 393 | 33 | 0 | siehe SUITE_PORTING.md |  |
| RmPart | 429 | 7 | 0 | siehe SUITE_PORTING.md |  |
| RmParse | 438 | 21 | 0 | siehe SUITE_PORTING.md |  |
| RmSetLine | 461 | 24 | 0 | siehe SUITE_PORTING.md |  |
| RmComment | 486 | 4 | 0 | siehe SUITE_PORTING.md |  |
| RmPartEnd | 492 | 12 | 0 | siehe SUITE_PORTING.md |  |
| RmEnsureParts | 505 | 7 | 0 | siehe SUITE_PORTING.md |  |
| AddItem | 530 | 7 | 0 | siehe SUITE_PORTING.md |  |
| SectTitle | 538 | 12 | 0 | siehe SUITE_PORTING.md |  |
| BuildIni | 551 | 74 | 0 | siehe SUITE_PORTING.md |  |
| BuildRandmax | 626 | 52 | 0 | siehe SUITE_PORTING.md |  |
| BuildItems | 679 | 5 | 0 | siehe SUITE_PORTING.md |  |
| ColorName | 693 | 5 | 0 | siehe SUITE_PORTING.md |  |
| RawValue | 700 | 13 | 0 | siehe SUITE_PORTING.md |  |
| TypOf | 714 | 4 | 0 | siehe SUITE_PORTING.md |  |
| ShowValue | 720 | 32 | 0 | siehe SUITE_PORTING.md |  |
| Geometry | 769 | 15 | 0 | siehe SUITE_PORTING.md |  |
| WrapText | 786 | 30 | 0 | siehe SUITE_PORTING.md |  |
| TypeText | 817 | 36 | 0 | siehe SUITE_PORTING.md |  |
| HelpLines | 855 | 78 | 0 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;Add | 861 | 8 | 1 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;AddWrapped | 870 | 6 | 1 | siehe SUITE_PORTING.md |  |
| DrawScreen | 934 | 90 | 0 | siehe SUITE_PORTING.md |  |
| ShowLong | 1026 | 32 | 0 | siehe SUITE_PORTING.md |  |
| FullHelp | 1059 | 9 | 0 | siehe SUITE_PORTING.md |  |
| AboutFile | 1069 | 26 | 0 | siehe SUITE_PORTING.md |  |
| InputBox | 1099 | 40 | 0 | siehe SUITE_PORTING.md |  |
| PickBox | 1141 | 47 | 0 | siehe SUITE_PORTING.md |  |
| YesNo | 1189 | 10 | 0 | siehe SUITE_PORTING.md |  |
| Valid | 1200 | 34 | 0 | siehe SUITE_PORTING.md |  |
| SetIniValue | 1236 | 5 | 0 | siehe SUITE_PORTING.md |  |
| EditIni | 1242 | 64 | 0 | siehe SUITE_PORTING.md |  |
| EditRandmax | 1307 | 90 | 0 | siehe SUITE_PORTING.md |  |
| EditSettings | 1400 | 163 | 0 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;NextSel | 1408 | 10 | 1 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;FixSel | 1419 | 10 | 1 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;AskSave | 1430 | 14 | 1 | siehe SUITE_PORTING.md |  |

## suite/suitelang.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| T | 23 | 4 | 0 | siehe SUITE_PORTING.md |  |
| IsEN | 28 | 4 | 0 | siehe SUITE_PORTING.md |  |

## suite/suiteview.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| AddLine | 56 | 12 | 0 | siehe SUITE_PORTING.md |  |
| AddPlain | 69 | 8 | 0 | siehe SUITE_PORTING.md |  |
| AddBlank | 78 | 5 | 0 | siehe SUITE_PORTING.md |  |
| SpanAdd | 92 | 8 | 0 | siehe SUITE_PORTING.md |  |
| Inline | 102 | 53 | 0 | siehe SUITE_PORTING.md |  |
| WrapSpan | 158 | 48 | 0 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;Emit | 166 | 16 | 1 | siehe SUITE_PORTING.md |  |
| SplitRow | 209 | 20 | 0 | siehe SUITE_PORTING.md |  |
| RenderTable | 230 | 112 | 0 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;Frame | 241 | 12 | 1 | siehe SUITE_PORTING.md |  |
| Layout | 345 | 174 | 0 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;FlushPara | 355 | 10 | 1 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;IsTableSep | 366 | 8 | 1 | siehe SUITE_PORTING.md |  |
| ViewMarkdown | 522 | 291 | 0 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;Load | 533 | 20 | 1 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;H | 554 | 4 | 1 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;Fit | 559 | 5 | 1 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;Draw | 565 | 50 | 1 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;Contents | 617 | 59 | 1 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;InputLine | 678 | 21 | 1 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;Find | 700 | 12 | 1 | siehe SUITE_PORTING.md |  |

## suite/vpa64suite.pas

| Prozedur/Funktion | Zeile | Zeilenzahl | Ebene | Implementiert | Getestet |
|---|---:|---:|---:|---|---|
| Ask | 62 | 8 | 0 | siehe SUITE_PORTING.md |  |
| AskSecret | 72 | 15 | 0 | siehe SUITE_PORTING.md |  |
| SetConsoleIcon | 111 | 19 | 0 | siehe SUITE_PORTING.md |  |
| SaveConsole | 135 | 9 | 0 | siehe SUITE_PORTING.md |  |
| RestoreConsole | 145 | 9 | 0 | siehe SUITE_PORTING.md |  |
| AskTimed | 161 | 33 | 0 | siehe SUITE_PORTING.md |  |
| Pause | 201 | 4 | 0 | siehe SUITE_PORTING.md |  |
| ClearScreen | 208 | 14 | 0 | siehe SUITE_PORTING.md |  |
| AbsPath | 227 | 6 | 0 | siehe SUITE_PORTING.md |  |
| ExePath | 236 | 16 | 0 | siehe SUITE_PORTING.md |  |
| GameSection | 253 | 4 | 0 | siehe SUITE_PORTING.md |  |
| GamePath | 258 | 5 | 0 | siehe SUITE_PORTING.md |  |
| PutStr | 269 | 56 | 0 | siehe SUITE_PORTING.md |  |
| PutBool | 326 | 5 | 0 | siehe SUITE_PORTING.md |  |
| PutInt | 332 | 4 | 0 | siehe SUITE_PORTING.md |  |
| IsYes | 338 | 6 | 0 | siehe SUITE_PORTING.md |  |
| LoadGlobal | 345 | 21 | 0 | siehe SUITE_PORTING.md |  |
| SaveGlobalDefaults | 367 | 15 | 0 | siehe SUITE_PORTING.md |  |
| LoadGame | 383 | 21 | 0 | siehe SUITE_PORTING.md |  |
| SaveGame | 405 | 20 | 0 | siehe SUITE_PORTING.md |  |
| SetStatus | 426 | 6 | 0 | siehe SUITE_PORTING.md |  |
| StatusText | 434 | 15 | 0 | siehe SUITE_PORTING.md |  |
| GameTurn | 451 | 14 | 0 | siehe SUITE_PORTING.md |  |
| NextHost | 468 | 43 | 0 | siehe SUITE_PORTING.md |  |
| NoteNextHost | 515 | 21 | 0 | siehe SUITE_PORTING.md |  |
| IsNetScript | 541 | 4 | 0 | siehe SUITE_PORTING.md |  |
| RunDots | 546 | 43 | 0 | siehe SUITE_PORTING.md |  |
| Run | 590 | 31 | 0 | siehe SUITE_PORTING.md |  |
| FileSizeOf | 629 | 6 | 0 | siehe SUITE_PORTING.md |  |
| RunVpa | 636 | 62 | 0 | siehe SUITE_PORTING.md |  |
| Backup | 702 | 40 | 0 | siehe SUITE_PORTING.md |  |
| FetchPlayers | 746 | 15 | 0 | siehe SUITE_PORTING.md |  |
| PccPath | 767 | 46 | 0 | siehe SUITE_PORTING.md |  |
| Fetch | 814 | 49 | 0 | siehe SUITE_PORTING.md |  |
| InitRandmaxIni | 869 | 42 | 0 | siehe SUITE_PORTING.md |  |
| RunRandmax | 912 | 56 | 0 | siehe SUITE_PORTING.md |  |
| RefreshNuIni | 973 | 31 | 0 | siehe SUITE_PORTING.md |  |
| WasReady | 1008 | 4 | 0 | siehe SUITE_PORTING.md |  |
| PlayHint | 1014 | 10 | 0 | siehe SUITE_PORTING.md |  |
| Play | 1025 | 31 | 0 | siehe SUITE_PORTING.md |  |
| CopyFileSimple | 1057 | 9 | 0 | siehe SUITE_PORTING.md |  |
| CheckTurn | 1072 | 32 | 0 | siehe SUITE_PORTING.md |  |
| Upload | 1105 | 44 | 0 | siehe SUITE_PORTING.md |  |
| ServerList | 1150 | 6 | 0 | siehe SUITE_PORTING.md |  |
| RunCapture | 1162 | 40 | 0 | siehe SUITE_PORTING.md |  |
| LocalTurn | 1203 | 4 | 0 | siehe SUITE_PORTING.md |  |
| NewTurnThere | 1208 | 4 | 0 | siehe SUITE_PORTING.md |  |
| SeenFile | 1216 | 4 | 0 | siehe SUITE_PORTING.md |  |
| SeenMsg | 1221 | 13 | 0 | siehe SUITE_PORTING.md |  |
| MarkSeen | 1235 | 9 | 0 | siehe SUITE_PORTING.md |  |
| CheckGame | 1245 | 47 | 0 | siehe SUITE_PORTING.md |  |
| NewMsgThere | 1293 | 4 | 0 | siehe SUITE_PORTING.md |  |
| KeepFontSize | 1300 | 4 | 0 | siehe SUITE_PORTING.md |  |
| EditFile | 1307 | 12 | 0 | siehe SUITE_PORTING.md |  |
| ShowGuide | 1322 | 14 | 0 | siehe SUITE_PORTING.md |  |
| EditVpaIni | 1337 | 26 | 0 | siehe SUITE_PORTING.md |  |
| VcrSim | 1367 | 5 | 0 | siehe SUITE_PORTING.md |  |
| StartVcrSim | 1373 | 38 | 0 | siehe SUITE_PORTING.md |  |
| RaceShort | 1418 | 20 | 0 | siehe SUITE_PORTING.md |  |
| ShowMessages | 1439 | 93 | 0 | siehe SUITE_PORTING.md |  |
| PrintNewMessages | 1535 | 41 | 0 | siehe SUITE_PORTING.md |  |
| CheckAllGames | 1577 | 35 | 0 | siehe SUITE_PORTING.md |  |
| ShowGames | 1613 | 53 | 0 | siehe SUITE_PORTING.md |  |
| UnpackStartup | 1671 | 44 | 0 | siehe SUITE_PORTING.md |  |
| CopyAccess | 1718 | 35 | 0 | siehe SUITE_PORTING.md |  |
| AccessFile | 1756 | 5 | 0 | siehe SUITE_PORTING.md |  |
| AccessValue | 1764 | 22 | 0 | siehe SUITE_PORTING.md |  |
| HasAccess | 1787 | 4 | 0 | siehe SUITE_PORTING.md |  |
| TakeAccess | 1794 | 30 | 0 | siehe SUITE_PORTING.md |  |
| Login | 1829 | 39 | 0 | siehe SUITE_PORTING.md |  |
| NewGame | 1869 | 45 | 0 | siehe SUITE_PORTING.md |  |
| CheckSetup | 1915 | 35 | 0 | siehe SUITE_PORTING.md |  |
| &nbsp;&nbsp;Chk | 1916 | 6 | 1 | siehe SUITE_PORTING.md |  |
| RunHost | 1953 | 20 | 0 | siehe SUITE_PORTING.md |  |
| VpaBatch | 1978 | 22 | 0 | siehe SUITE_PORTING.md |  |
| CatchUp | 2001 | 54 | 0 | siehe SUITE_PORTING.md |  |
| RemoveGameSection | 2061 | 50 | 0 | siehe SUITE_PORTING.md |  |
| CountTree | 2112 | 13 | 0 | siehe SUITE_PORTING.md |  |
| ZipTree | 2126 | 13 | 0 | siehe SUITE_PORTING.md |  |
| DeleteTree | 2140 | 23 | 0 | siehe SUITE_PORTING.md |  |
| OldDir | 2169 | 5 | 0 | siehe SUITE_PORTING.md |  |
| DeleteGame | 2175 | 97 | 0 | siehe SUITE_PORTING.md |  |
| NuRaceName | 2276 | 6 | 0 | siehe SUITE_PORTING.md |  |
| Statistics | 2283 | 126 | 0 | siehe SUITE_PORTING.md |  |
| GameMenu | 2410 | 96 | 0 | siehe SUITE_PORTING.md |  |
| ReloadIni | 2533 | 4 | 0 | siehe SUITE_PORTING.md |  |
| IsAbsPath | 2538 | 4 | 0 | siehe SUITE_PORTING.md |  |
| IsOldDefaultHelp | 2544 | 14 | 0 | siehe SUITE_PORTING.md |  |
| VpaHelps | 2562 | 46 | 0 | siehe SUITE_PORTING.md |  |
| LoadHelps | 2610 | 34 | 0 | siehe SUITE_PORTING.md |  |
| DropHelpLines | 2646 | 34 | 0 | siehe SUITE_PORTING.md |  |
| SaveHelps | 2682 | 10 | 0 | siehe SUITE_PORTING.md |  |
| OpenHelp | 2693 | 28 | 0 | siehe SUITE_PORTING.md |  |
| AskHelp | 2723 | 21 | 0 | siehe SUITE_PORTING.md |  |
| HelpsMenu | 2745 | 64 | 0 | siehe SUITE_PORTING.md |  |
| MainMenu | 2810 | 69 | 0 | siehe SUITE_PORTING.md |  |
