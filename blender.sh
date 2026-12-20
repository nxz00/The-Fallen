#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
args=(--factory-startup --python "$PWD/Modelle/import_blender.py")
case "${1:-}" in
  --beweis) args=("$PWD/Modelle/Beweis.blend") ;;
  --arsenal) args=("$PWD/Modelle/Arsenal.blend") ;;
  --welt) args=("$PWD/Modelle/Standorte.blend") ;;
  --export) args=(-b "$PWD/Modelle/Standorte.blend" --python-exit-code 1 -P "$PWD/Modelle/standorte_export.py") ;;
  "") ;;
  *) echo "Aufruf: ./blender.sh [--welt|--beweis|--arsenal|--export]" >&2; exit 2 ;;
esac
if command -v blender >/dev/null; then
    exec blender "${args[@]}"
elif command -v flatpak >/dev/null && flatpak info org.blender.Blender >/dev/null 2>&1; then
    exec flatpak run --filesystem="$PWD/Modelle" org.blender.Blender "${args[@]}"
else
    echo "Blender fehlt. Auf Arch Linux installieren mit sudo pacman -S blender" >&2
    exit 1
fi
