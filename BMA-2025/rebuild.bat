@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

echo ========================================
echo Пересборка проекта BMA-2025
echo ========================================
echo.
echo Использование: rebuild.bat [x86/x64]
echo По умолчанию используется платформа x86
echo.

:: Определение путей
set "SOLUTION_PATH=%~dp0BMA-2025.sln"

:: Определение платформы (x86 или x64)
set "PLATFORM=x86"
if "%1"=="x64" set "PLATFORM=x64"
if "%1"=="x86" set "PLATFORM=x86"

:: Проверка наличия Visual Studio
set "MSBUILD_PATH="
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe" (
    set "MSBUILD_PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe" (
    set "MSBUILD_PATH=C:\Program Files\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe"
) else if exist "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe" (
    set "MSBUILD_PATH=C:\Program Files\Microsoft Visual Studio\2022\Enterprise\MSBuild\Current\Bin\MSBuild.exe"
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\MSBuild\Current\Bin\MSBuild.exe" (
    set "MSBUILD_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\MSBuild\Current\Bin\MSBuild.exe"
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\MSBuild.exe" (
    set "MSBUILD_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2019\Professional\MSBuild\Current\Bin\MSBuild.exe"
) else if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise\MSBuild\Current\Bin\MSBuild.exe" (
    set "MSBUILD_PATH=C:\Program Files (x86)\Microsoft Visual Studio\2019\Enterprise\MSBuild\Current\Bin\MSBuild.exe"
)

if "%MSBUILD_PATH%"=="" (
    echo ОШИБКА: Не найден MSBuild.exe
    echo Пожалуйста, установите Visual Studio или укажите путь к MSBuild вручную
    pause
    exit /b 1
)

:: Пересборка solution
echo Пересборка проекта (Platform: %PLATFORM%)...
echo.
"%MSBUILD_PATH%" "%SOLUTION_PATH%" /p:Configuration=Debug /p:Platform=%PLATFORM% /t:Rebuild /v:minimal

if errorlevel 1 (
    echo.
    echo ОШИБКА: Пересборка не удалась!
    pause
    exit /b 1
)

echo.
echo ========================================
echo [OK] Пересборка завершена успешно!
echo ========================================
echo.
echo Скомпилированные файлы:
echo   - BMA-2025.exe: %~dp0Debug\BMA-2025.exe
echo   - Assembler.exe: %~dp0Debug\Assembler.exe
echo   - StaticLibrary.lib: %~dp0Debug\StaticLibrary.lib
echo.
pause

