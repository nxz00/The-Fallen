#!/usr/bin/env bash
# Generate the two UE levels in a working copy. Keep existing maps on reruns.
set -eu
cd "$(dirname "$0")/.."
editor="${UE_EDITOR:-$HOME/Applications/UnrealEngine-5.9.0/Engine/Binaries/Linux/UnrealEditor}"
test -x "$editor" || { echo "Set UE_EDITOR to the Linux UnrealEditor executable"; exit 1; }
python3 Modelle/standorte_glb.py
mkdir -p Unreal/SourceArt
cp Modelle/Portico_12.glb .build/Unreal/{Bremen_Roesterei_17,Berlin_Funkhaus_09}.glb Unreal/SourceArt/
cd Unreal
for scene in fallen_import nordhafen; do
    "$editor" "$PWD/FallenUE.uproject" -ExecutePythonScript="$PWD/Content/Python/$scene.py" -NullRHI -NoSound -unattended -stdout -NoSplash
done
test -s Content/Maps/Nordhafen.umap && test -s Content/Maps/Hafenprobe.umap
