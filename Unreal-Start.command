#!/bin/zsh
set -eu
cd "${0:A:h}"
root="${UE_ROOT:-/Users/Shared/Epic Games/UE_5.9}"
if [[ ! -r "$root/Engine/Build/BatchFiles/Mac/Build.sh" ]]; then
  for engine in /Users/Shared/Epic\ Games/UE_5.*(NOn) /Users/Shared/UnrealEngine/UE_5.*(NOn) /Applications/UE_5.*(NOn) "$HOME"/Epic\ Games/UE_5.*(NOn); do
    if [[ -r "$engine/Engine/Build/BatchFiles/Mac/Build.sh" ]]; then root="$engine"; break; fi
  done
fi
app="$root/Engine/Binaries/Mac/UnrealEditor.app/Contents/MacOS/UnrealEditor"
build="$root/Engine/Build/BatchFiles/Mac/Build.sh"
if [[ ! -r "$build" || ! -x "$app" || ! -s "$root/Engine/Binaries/DotNET/UnrealBuildTool/UnrealBuildTool.dll" ]]; then
  echo 'Die Unreal-Installation ist noch unvollständig. Prüfe den Download in Epic oder setze UE_ROOT.'
  exit 1
fi
project="$PWD/Seefahrt.uproject"
mkdir -p Saved/Logs
if [[ ! -s Binaries/Mac/libUnrealEditor-Seefahrt.dylib || -n "$(find Source Seefahrt.uproject -type f -newer Binaries/Mac/libUnrealEditor-Seefahrt.dylib -print -quit)" || "${REBUILD:-0}" == 1 ]]; then
  /bin/bash "$build" SeefahrtEditor Mac Development "-Project=$project" -WaitMutex -MaxParallelActions=4
fi
if [[ ! -s Content/See/M_See.uasset || Content/Material.py -nt Content/See/M_See.uasset || Content/Surface.hlsl -nt Content/See/M_See.uasset ]]; then
  "$app" "$project" -run=pythonscript "-script=$PWD/Content/Material.py" -unattended -nosplash -nop4 -NoSound -nullrhi -NoShaderCompile -corelimit=3 -NSAppSleepDisabled YES "-abslog=$PWD/Saved/Logs/SeeMaterial.log"
  test -s Content/See/M_See.uasset
fi
if [[ "${1:-}" == --build-only ]]; then exit 0; fi
exec "$app" "$project" -game -windowed -ResX=1280 -ResY=720 -nosplash -NoP4 "-abslog=$PWD/Saved/Logs/SeeGame.log" "$@"
