@echo off
setlocal EnableDelayedExpansion

set "ROOT_DIR=%~dp0"
if "%ROOT_DIR:~-1%"=="\" set "ROOT_DIR=%ROOT_DIR:~0,-1%"
set "BUILD_DIR=%ROOT_DIR%\build"

if "%~1"=="" goto :usage
if not "%~2"=="" goto :usage
if /I not "%~1"=="run" if /I not "%~1"=="comp" goto :usage

:: Vérifie que build n'est pas un lien symbolique ou une jonction NTFS
fsutil reparsepoint query "%BUILD_DIR%" >nul 2>&1
if %errorlevel% equ 0 (
    echo Erreur : "%BUILD_DIR%" ne doit pas etre un lien symbolique. >&2
    exit /b 1
)

if /I "%~1"=="run" (
    if not exist "%BUILD_DIR%" (
        echo Erreur : le dossier build n'existe pas. Lancez d'abord %~nx0 comp. >&2
        exit /b 1
    )
    cmake --build "%BUILD_DIR%" -j %NUMBER_OF_PROCESSORS% || exit /b 1
    pushd "%BUILD_DIR%"
    application.exe
    set "APP_EXIT=!errorlevel!"
    popd
    exit /b !APP_EXIT!
)

if /I "%~1"=="comp" (
    if exist "%BUILD_DIR%" rmdir /s /q "%BUILD_DIR%"
    mkdir "%BUILD_DIR%" || exit /b 1
    cmake -S "%ROOT_DIR%" -B "%BUILD_DIR%" -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release || exit /b 1
    cmake --build "%BUILD_DIR%" -j %NUMBER_OF_PROCESSORS% || exit /b 1
    exit /b 0
)

:usage
echo Usage: %~nx0 {run^|comp} >&2
exit /b 2