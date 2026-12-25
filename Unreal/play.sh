#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
dest="${FALLEN_PROJECT:-$(dirname "$PWD")/FallenUE}"
ue="${UE_ROOT:-$HOME/Applications/UnrealEngine-5.9.0}"
if ! test -s "$dest/Binaries/Linux/libUnrealEditor-FallenUE.so" || ! test -s "$dest/Content/FallenSteel.uasset"; then
    ./Unreal/build.sh
fi
display=(-windowed -ResX=1280 -ResY=720)
quality='sg.ShadowQuality 2,sg.PostProcessQuality 1,r.ScreenPercentage 100'
opts=()
for arg in "$@"; do
    case "$arg" in
      --fullscreen) display=(-fullscreen) ;;
      --plus|--fast-display) ;;
      --lite) quality='sg.ShadowQuality 1,sg.PostProcessQuality 0,r.ScreenPercentage 75' ;;
      --tour) mkdir -p "$dest/Saved/FinalTour"
        display=(-windowed -ResX=960 -ResY=540)
        opts+=(-FallenTour -RenderOffscreen -unattended -NoSound -NoVSync -stdout) ;;
      *) opts+=("$arg") ;;
    esac
done
exec "$ue/Engine/Binaries/Linux/UnrealEditor" "$dest/FallenUE.uproject" '/Engine/Maps/Entry?game=/Script/FallenUE.HarborMode' -game -NoSplash -NoLiveCoding -NoSourceControl "${display[@]}" "-ExecCmds=$quality" "${opts[@]}"
