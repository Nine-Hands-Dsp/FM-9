@echo off
rem FM-9 (NINE HANDS | DSP) : compilation locale sous Windows, sans GitHub.
rem Il faut : Visual Studio 2022 (ou ses Build Tools) avec "Developpement Desktop en C++", CMake 3.22 ou plus, Rust (rustup).
setlocal
cd /d "%~dp0"
if exist "%USERPROFILE%\.cargo\bin\cargo.exe" set "PATH=%USERPROFILE%\.cargo\bin;%PATH%"
where cmake >nul 2>nul || (echo CMake est introuvable : installez-le depuis https://cmake.org/download/ ^(cochez "Add CMake to the PATH"^). & pause & exit /b 1)
where cargo >nul 2>nul || (echo Rust est introuvable : installez-le depuis https://rustup.rs ^(choix par defaut^). & pause & exit /b 1)
echo Configuration...
cmake -B build -G "Visual Studio 17 2022" -A x64 || goto erreur
echo Compilation (plusieurs minutes la premiere fois)...
cmake --build build --config Release --parallel || goto erreur
echo.
echo Termine : build\FM9_artefacts\Release\VST3\FM-9.vst3
echo Copiez ce dossier FM-9.vst3 dans C:\Program Files\Common Files\VST3 puis relancez le scan des plugins dans Reaper.
explorer "build\FM9_artefacts\Release\VST3"
pause
exit /b 0
:erreur
echo.
echo La compilation a echoue : voir les messages ci-dessus.
pause
exit /b 1
