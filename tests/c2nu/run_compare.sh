#!/bin/sh
# Runs the original Perl scripts and the GDScript port with the same data and
# compares output, exit code, all files and all HTTP requests byte for byte.
#   tests/c2nu/run_compare.sh [-k WORD] [-v]
# C2NU_ORIG: directory with c2nu.pl and c2connect.pl   GODOT: Godot program
here=$(cd "$(dirname "$0")" && pwd)
exec python3 "$here/compare.py" "$@"
