#!/bin/bash
# ext.sh linux|windows   the Godot extension bin/libgodplanet.*
P=$1; cd "$(dirname "$0")/../.."; B=${GP_BUILD:-/opt/godplanets/build}; GC=${GODOT_CPP:-/opt/godplanets/tools/godot-cpp}; G=$PWD
[ -f $GC/bin/libgodot-cpp.$P.template_release.x86_64.a ] || (cd $GC; scons -j$(nproc) platform=$P target=template_release arch=x86_64 use_mingw=yes build_profile=$G/core/build_profile.json >$B/gc-$P.log 2>&1) || { tail -5 $B/gc-$P.log; exit 1; }
bash tools/build/vpa.sh $P || exit 1
X=g++; S=so; Z=; [ $P = windows ] && { X=x86_64-w64-mingw32-g++-posix; S=dll; Z="-static -lws2_32 -Wl,--no-insert-timestamp"; }; O=$B/vpao-$P
$X $(cat $O/flags) -I$GC/include -I$GC/gen/include -I$GC/gdextension -I$O/inc -c core/gp_core.cpp -o $O/zcore.obj || exit 1
L=bin/libgodplanet.$P.x86_64.$S; $X -shared -s -o $L $O/*.o $O/zcore.obj -L$GC/bin -lgodot-cpp.$P.template_release.x86_64 $Z -lpthread && ls -la $L
