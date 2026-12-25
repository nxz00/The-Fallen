#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
case "${1:-}" in
    --legacy) shift ;;
    --benchmark|--test|--bridge|--test-display) ;;
    *) exec ./Unreal/play.sh "$@" ;;
esac
mkdir -p .build
if ! test -x "Das Spiel selbst/TheFallen"; then ./build.sh; fi
exec "./Das Spiel selbst/TheFallen" "$@"
