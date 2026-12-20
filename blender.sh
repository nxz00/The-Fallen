#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
args=(--factory-startup --python "$PWD/Modelle/import_blender.py")
if command -v blender >/dev/null; then
    exec blender "${args[@]}"
elif command -v flatpak >/dev/null && flatpak info org.blender.Blender >/dev/null 2>&1; then
    exec flatpak run --filesystem="$PWD:ro" org.blender.Blender "${args[@]}"
else
    echo "Blender fehlt. Auf Arch Linux installieren mit sudo pacman -S blender" >&2
    exit 1
fi
