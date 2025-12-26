@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

echo ========================================
echo Тест
echo ========================================
echo.
echo Использование: test_bat.bat [x86 или x64]
echo По умолчанию используется платформа x86
echo.

rem Определение путей
set "SCRIPT_DIR=%~dp0"
set "SOLUTION_PATH=%SCRIPT_DIR%BMA-2025.sln"

rem Определение платформы
set "PLATFORM=x86"
if "%1"=="x64" set "PLATFORM=x64"
if "%1"=="x86" set "PLATFORM=x86"

echo SCRIPT_DIR = %SCRIPT_DIR%
echo SOLUTION_PATH = %SOLUTION_PATH%
echo PLATFORM = %PLATFORM%
pause

