#!/usr/bin/env bash
# Build the Unreal development client, preserving all editor maps.
set -euo pipefail
cd "$(dirname "$0")/.."
dest="${FALLEN_PROJECT:-$(dirname "$PWD")/FallenUE}"
ue="${UE_ROOT:-$HOME/Applications/UnrealEngine-5.9.0}"
mkdir -p "$dest"/{Content/{Geometry,Python},Config,SourceArt}
python3 Unreal/prepare.py
cp -r Unreal/{Source,FallenUE.uproject} "$dest/"
cp Unreal/Content/Python/*.py "$dest/Content/Python/"
cp Modelle/{Standorte,Portico,Berth}.bin "$dest/Content/Geometry/"
python3 Unreal/audio.py "$dest"
if [ ! -e "$dest/Config/DefaultEngine.ini" ]; then
    cp Unreal/Config/DefaultEngine.ini "$dest/Config/"
fi
"$ue/Engine/Build/BatchFiles/Linux/Build.sh" FallenUEEditor Linux Development -Project="$dest/FallenUE.uproject" -MaxParallelActions=3 -NoHotReload
if [ ! -s "$dest/Content/FallenSteel.uasset" ]; then
    cp Private/Steel.png "$dest/SourceArt/"
    "$ue/Engine/Binaries/Linux/UnrealEditor" "$dest/FallenUE.uproject" -RenderOffscreen -NoSound -unattended -NoSplash -NoSourceControl -ExecutePythonScript="$dest/Content/Python/surface.py"
fi
test -s "$dest/Content/FallenSteel.uasset"
