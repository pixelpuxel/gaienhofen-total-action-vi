@echo off
setlocal
cd /d "%~dp0"
for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%i"
if not defined VSROOT exit /b 1
call "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat" || exit /b 1
if not exist Build mkdir Build
rc /nologo /fo Build\game.res game.rc || exit /b 1
cd Build
set "FLAGS=/nologo /std:c++20 /utf-8 /EHsc /O2 /MT /W3"
cl %FLAGS% ..\main.cpp game.res /Fe"Gaienhofen Total Action VI.exe" /link /SUBSYSTEM:WINDOWS d3d11.lib d3dcompiler.lib d2d1.lib dwrite.lib user32.lib gdi32.lib advapi32.lib || exit /b 1
if /I not "%1"=="test" exit /b 0
for %%i in (Run Heights Intro Controls Integration) do (
  cl %FLAGS% ..\..\Tests\%%i.cpp || exit /b 1
  %%i.exe || exit /b 1
)
start "" /wait "Gaienhofen Total Action VI.exe" --test
if errorlevel 1 exit /b 1
type game.log
findstr /c:"PASS" game.log >nul || exit /b 1
