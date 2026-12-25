#!/bin/sh
# c2nu and c2connect with invented games against a local server: output, exit code, all files and all
# requests must be the stored ones (expected.json.gz).
#   tests/c2nu/run.sh [-k WORD] [-v]     check
#   tests/c2nu/run.sh --accept           store the new results after a wanted change (look at the differences first)
exec python3 "$(dirname "$0")/check.py" "$@"
