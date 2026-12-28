GodPlanets in the browser - test version (proof of concept), V@V@

VPA64 runs in the browser, the turns come straight from planets.nu. This is a trial and does not replace the
versions for Windows and Linux: the suite, the AI check and the settings are missing.
Tested with Chrome. Please try it first with a game that does not matter.

On your own computer
  Windows: double-click start.bat.         Linux: ./start.sh (needs Python 3)
  The browser opens http://localhost:8070/ . Leave the window open as long as you play.
On a web server
  Upload what is in the folder, without start.bat, start.sh and server.ps1. The page must run over https.
  It needs no PHP and no data base. Apache: rename htaccess.txt to .htaccess.
  vpa64/VPA64.INI must be readable (some servers block .ini).

How it goes
  Log in with your planets.nu account -> choose a game -> Play (fetches the turn, starts VPA64)
  -> Alt-X ends VPA64 -> Send the turn.

On holiday
  1. At home: pack the folder of the game as ZIP (or take the backup in ARCH).
  2. In the browser: choose the game, Import. Data base, notes and settings come from the file.
     If it is the same turn, the orders come too. Access data in the file are skipped.
  3. Turns missing in between: "Missing turns (#)".
  4. Back home: Export in the browser, unpack the ZIP into the folder of the game, then fetch the turn.
THost, PHost
  "New THost/PHost game", then Import: a ZIP of the folder of the game or the files, the RST too.
  Play, then "Save TRN" and upload the file to the game server. Next turn: "Read RST".
Keys
  Ctrl-N and Ctrl-T belong to the browser. In VPA64 use Ctrl-Alt-N and Ctrl-Alt-T.
  "Full screen" (Chrome, Edge) gives Ctrl-N and Ctrl-T back; hold Esc to leave it.

Good to know
  Name and password go straight from the browser to planets.nu. They are not stored.
  Enter your password only on a page that you trust: best on your own computer.
  The games are kept by the browser, for each address. Deleting the browser data deletes them: "Export".
Licenses: folder licenses. Sources: https://github.com/quapla/GodPlanets
