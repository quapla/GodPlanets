#!/bin/bash
# GodPlanet: richtet die Entwicklungsumgebung auf Ubuntu 24.04 ein (Pfade wie in den Skripten: /opt/godplanets/...).
# Aufruf im Projektordner /opt/godplanets/GodPlanet:  bash tools/setup.sh
set -e
G=$(cd "$(dirname "$0")/.." && pwd); H=/opt/godplanets; mkdir -p $H/{build,tools}
export DEBIAN_FRONTEND=noninteractive; apt-get update
apt-get install -y --no-install-recommends g++-mingw-w64-x86-64-posix g++ scons wine wine64 xvfb xdotool imagemagick unzip zip openssl python3 python3-numpy python3-pil
V=4.5.1; cd $H/tools; U=https://github.com/godotengine/godot/releases/download/$V-stable
[ -x /usr/local/bin/godot ] || { curl -LO $U/Godot_v$V-stable_linux.x86_64.zip; unzip -qo Godot_v$V-stable_linux.x86_64.zip; ln -sf $PWD/Godot_v$V-stable_linux.x86_64 /usr/local/bin/godot
  curl -LO $U/Godot_v$V-stable_export_templates.tpz; T=~/.local/share/godot/export_templates/$V.stable; mkdir -p $T; unzip -qoj Godot_v$V-stable_export_templates.tpz 'templates/windows_*x86_64*' 'templates/linux_*x86_64' templates/version.txt -d $T; }
[ -d godot-cpp ] || git clone --depth 1 -b godot-4.5-stable https://github.com/godotengine/godot-cpp.git
echo "fertig. Weiter mit documentation/BUILD.md"
