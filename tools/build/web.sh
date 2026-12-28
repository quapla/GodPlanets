#!/bin/bash
# web.sh   VPA64 as WebAssembly (web/vpa64.js, web/vpa64.wasm) for the browser version.  Needs emscripten (emcc 3.1.6 or later).
cd "$(dirname "$0")/../.."; B=${GP_BUILD:-/opt/godplanets/build}; export O=$B/vpao-web; mkdir -p $O/inc $B/web
V=$(sed -n 's/^config\/core_version="\(.*\)"/\1/p' project.godot); echo "#define GP_VERSION \"$V\"" > $O/version.new; cmp -s $O/version.new $O/inc/gp_version.h || cp $O/version.new $O/inc/gp_version.h
export F="-std=c++20 -O2 -w -fpermissive -fno-strict-aliasing -fwrapv -ftrivial-auto-var-init=zero -enable-trivial-auto-var-init-zero-knowing-it-will-be-removed-from-clang -fno-delete-null-pointer-checks -fsigned-char -DGODPLANET_VPA -include compatibility/web_sizes.h -Icompatibility -Ivpa/src -I$O/inc"
for f in vpa/src/*.cpp compatibility/*.cpp compatibility/fpcreal/*.cpp compatibility/fpgraph/*.cpp core/web_core.cpp; do case $f in *con_main.cpp) continue;; esac
  b=$(basename $f .cpp); [ -f $O/$b.o ] && [ -z "$(find $f compatibility vpa/src $O/inc -newer $O/$b.o \( -name '*.h' -o -path $f \) -print -quit)" ] || echo $f; done > $O/todo
echo "web: $(wc -l < $O/todo) files"
xargs -r -P$(nproc) -I{} sh -c 'b=$(basename {} .cpp); em++ $F -c {} -o $O/$b.o 2>$O/$b.err || { echo "{}:"; grep -m3 " error" $O/$b.err | cut -c1-250; exit 1; }' < $O/todo || exit 1
[ "$1" = objects ] && exit
em++ -O2 $O/*.o -o $B/web/vpa64.js -sASYNCIFY -sASYNCIFY_STACK_SIZE=1048576 -sTOTAL_STACK=33554432 -sINITIAL_MEMORY=134217728 -sALLOW_MEMORY_GROWTH -sMODULARIZE -sEXPORT_NAME=VPA64 -sFORCE_FILESYSTEM -sENVIRONMENT=web,node -sEXPORTED_RUNTIME_METHODS=FS,ccall,HEAPU8,UTF8ToString $EXTRA || exit 1
ls -la $B/web/vpa64.*
