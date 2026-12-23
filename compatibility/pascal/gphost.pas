unit GPHost;
{ GodPlanet: the bridge between the translated program and the Godot window; implementation compatibility/gp_host.cpp }
interface
function  HostKey : longint;                       { next BIOS key code or -1 }
function  HostMouse (var x,y,b,wheel:longint) : boolean;   { next mouse event }
function  HostMods : byte;
procedure HostWarp (x,y:longint);
function  HostGraph : boolean;
procedure HostPresent;                             { shows the picture now }
procedure HostLock (n:longint);
procedure HostTone (hz:longint);
procedure HostSleep (ms:double);
function  HostMs : int64;
implementation
end.
