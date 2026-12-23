{ GodPlanet: the window belongs to Godot (ui/vpa_screen.gd); the switches /W /FS /FI /FF are read there.
  Interface of the original PortWin unit (C) 2026 by Steffen Frey, MPL 2.0. }
unit PortWin;
interface
const BigWindow  : boolean = True;
      FullScreen : byte = 0;
procedure PortBeforeInitGraph;
procedure PortAfterInitGraph;
procedure PortToggleFullScreen;
procedure PortBeforeCloseGraph;
implementation
procedure PortBeforeInitGraph; begin end;
procedure PortAfterInitGraph; begin end;
procedure PortToggleFullScreen; begin end;
procedure PortBeforeCloseGraph; begin end;
end.
