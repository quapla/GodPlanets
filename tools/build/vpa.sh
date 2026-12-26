#!/bin/bash
# vpa.sh [windows|android|androidx86]   compiles vpa/src, compatibility and core/c2check.cpp (only what changed), then for Linux the test program build/vpa_script
P=${1:-linux}; X=g++; [ $P = windows ] && X=x86_64-w64-mingw32-g++-posix
N=${ANDROID_NDK:-/opt/android/sdk/ndk/28.1.13356709}/toolchains/llvm/prebuilt/linux-x86_64/bin; case $P in android) X="$N/aarch64-linux-android24-clang++";; androidx86) X="$N/x86_64-linux-android24-clang++";; esac
cd "$(dirname "$0")/../.."; B=${GP_BUILD:-/opt/godplanets/build}; O=$B/vpao-$P; mkdir -p $O
F="-std=c++20 -O2 -w -fpermissive -fno-strict-aliasing -fwrapv -fno-aggressive-loop-optimizations -ftrivial-auto-var-init=zero -fno-delete-null-pointer-checks -fPIC -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=0 -fno-stack-protector -DGODPLANET_VPA -Icompatibility -Ivpa/src"
case $P in android*) F="$F -fsigned-char -ffp-contract=off"; F=${F/-fno-aggressive-loop-optimizations /};; esac      # ARM: char without sign, multiply-add in one step
printf '%s\n' "$F" > $O/flags.new; cmp -s $O/flags.new $O/flags || { rm -f $O/*.o; mv $O/flags.new $O/flags; }
V=$(sed -n 's/^config\/core_version="\(.*\)"/\1/p' project.godot); mkdir -p $O/inc; echo "#define GP_VERSION \"$V\"" > $O/version.new; cmp -s $O/version.new $O/inc/gp_version.h || cp $O/version.new $O/inc/gp_version.h
new () { [ -f $O/$1.o ] && [ -f $O/$1.d ] || return 0; local d; for d in $(sed 's/\\$//; s/^[^:]*://' $O/$1.d); do [ $d -nt $O/$1.o ] && return 0; done; return 1; }
L=(core/c2check.cpp); for f in vpa/src/*.cpp compatibility/*.cpp compatibility/fpcreal/*.cpp compatibility/fpgraph/*.cpp; do case $f in *con_main.cpp) ;; *) L+=($f);; esac; done
for f in "${L[@]}"; do new $(basename $f .cpp) && echo $f; done > $O/todo; echo "$P: $(wc -l < $O/todo) of ${#L[@]} files"
xargs -r -P$(nproc) -I{} sh -c "b=\$(basename {} .cpp); $X $F -I$O/inc -MMD -MP -c {} -o $O/\$b.tmp -MF $O/\$b.d 2>$O/\$b.err && mv $O/\$b.tmp $O/\$b.o || { grep -m5 error $O/\$b.err; exit 1; }" < $O/todo || exit 1
[ $P = linux ] || exit 0
g++ $F tests/vpa_script.cpp $O/*.o -o $B/vpa_script.new -lpthread && mv $B/vpa_script.new $B/vpa_script
