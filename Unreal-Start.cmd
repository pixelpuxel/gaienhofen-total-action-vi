@echo off
setlocal
cd /d "%~dp0"
if not defined UE_ROOT set "UE_ROOT=%ProgramFiles%\Epic Games\UE_5.9"
set "EDITOR=%UE_ROOT%\Engine\Binaries\Win64\UnrealEditor.exe"
if not exist "%EDITOR%" (
  echo Unreal Engine 5.9 fehlt. Setze UE_ROOT auf den Installationsordner.
  pause
  exit /b 1
)
set "PROJECT=%CD%\Seefahrt.uproject"
call "%UE_ROOT%\Engine\Build\BatchFiles\Build.bat" SeefahrtEditor Win64 Development "-Project=%PROJECT%" -WaitMutex || goto fail
"%EDITOR%" "%PROJECT%" -run=pythonscript "-script=%CD%\Content\Material.py" -unattended -nosplash -nop4 -NoSound -AllowCommandletRendering || goto fail
if not exist "Content\See\M_See.uasset" goto fail
"%EDITOR%" "%PROJECT%" -game -windowed -ResX=1280 -ResY=720 -nosplash -nop4 %*
exit /b %errorlevel%
:fail
echo Der Aufbau ist fehlgeschlagen. Details stehen in Saved\Logs.
pause
exit /b 1
