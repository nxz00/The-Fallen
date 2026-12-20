#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
mkdir -p .build
if ! test -x "Das Spiel selbst/TheFallen"; then ./build.sh; fi
exec "./Das Spiel selbst/TheFallen" "$@"
