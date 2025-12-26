@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

echo ========================================
echo Компиляция проекта и запуск ассемблера
echo ========================================
echo.
echo Использование: assemble.bat [x86/x64]
echo По умолчанию используется платформа x86
echo.

:: Определение путей
set "SOLUTION_PATH=%~dp0BMA-2025.sln"

:: Определение платформы (x86 или x64)
set "PLATFORM=x86"
if "%1"=="x64" set "PLATFORM=x64"
if "%1"=="x86" set "PLATFORM=x86"

set "BMA_EXE=%~dp0Debug\BMA-2025.exe"
set "ASSEMBLER_EXE=%~dp0Debug\Assembler.exe"
set "INPUT_FILE=%~dp0BMA-2025\in.txt"
set "OUTPUT_ASM=%~dp0BMA-2025\out.asm"
set "LOG_FILE=%~dp0BMA-2025\in.txt.log"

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

:: Шаг 1: Компиляция solution
echo [1/3] Компиляция проекта (Platform: %PLATFORM%)...
echo.
:: Используем Debug|x86 или Debug|x64 в зависимости от выбора
"%MSBUILD_PATH%" "%SOLUTION_PATH%" /p:Configuration=Debug /p:Platform=%PLATFORM% /t:Rebuild /v:minimal

if errorlevel 1 (
    echo.
    echo ОШИБКА: Компиляция не удалась!
    pause
    exit /b 1
)

echo.
echo [OK] Компиляция завершена успешно!
echo.

:: Проверка наличия скомпилированных файлов
if not exist "%BMA_EXE%" (
    echo ОШИБКА: BMA-2025.exe не найден в %BMA_EXE%
    pause
    exit /b 1
)

if not exist "%ASSEMBLER_EXE%" (
    echo ОШИБКА: Assembler.exe не найден в %ASSEMBLER_EXE%
    pause
    exit /b 1
)

:: Шаг 2: Запуск компилятора BMA-2025
echo [2/3] Запуск компилятора BMA-2025...
echo Обработка файла: %INPUT_FILE%
echo.
if not exist "%INPUT_FILE%" (
    echo ОШИБКА: Входной файл не найден: %INPUT_FILE%
    pause
    exit /b 1
)

:: Удаляем старые файлы для гарантии обновления
if exist "%OUTPUT_ASM%" del /F /Q "%OUTPUT_ASM%" >nul 2>&1
if exist "%LOG_FILE%" del /F /Q "%LOG_FILE%" >nul 2>&1

"%BMA_EXE%" -in:"%INPUT_FILE%" -out:"%OUTPUT_ASM%" -log:"%LOG_FILE%"

if errorlevel 1 (
    echo.
    echo ОШИБКА: Компиляция исходного кода не удалась!
    pause
    exit /b 1
)

echo.
echo [OK] Компиляция исходного кода завершена!
echo.

:: Проверка наличия сгенерированного asm файла
if not exist "%OUTPUT_ASM%" (
    echo ОШИБКА: Файл out.asm не был создан!
    pause
    exit /b 1
)

:: Шаг 3: Копирование out.asm в директорию Assembler
echo [3/4] Копирование out.asm в директорию Assembler...
echo.
set "ASSEMBLER_ASM=%~dp0Assembler\out.asm"
echo Копирование %OUTPUT_ASM% в %ASSEMBLER_ASM%...
copy /Y "%OUTPUT_ASM%" "%ASSEMBLER_ASM%" >nul
if errorlevel 1 (
    echo ПРЕДУПРЕЖДЕНИЕ: Не удалось скопировать файл, но продолжаем...
) else (
    echo [OK] Файл скопирован успешно
)
echo.

:: Шаг 4: Пересборка проекта Assembler
echo [4/4] Пересборка проекта Assembler (Platform: %PLATFORM%)...
echo.
set "ASSEMBLER_PROJECT=%~dp0Assembler\Assembler.vcxproj"
:: Для проекта Assembler x86 соответствует Win32
set "ASSEMBLER_PLATFORM=%PLATFORM%"
if "%PLATFORM%"=="x86" set "ASSEMBLER_PLATFORM=Win32"
"%MSBUILD_PATH%" "%ASSEMBLER_PROJECT%" /p:Configuration=Debug /p:Platform=%ASSEMBLER_PLATFORM% /t:Rebuild /v:minimal

if errorlevel 1 (
    echo.
    echo ОШИБКА: Пересборка Assembler не удалась!
    pause
    exit /b 1
)

echo.
echo [OK] Пересборка Assembler завершена успешно!
echo.

:: Проверка наличия скомпилированного файла
if not exist "%ASSEMBLER_EXE%" (
    echo ОШИБКА: Assembler.exe не найден в %ASSEMBLER_EXE%
    pause
    exit /b 1
)

:: Шаг 5: Запуск ассемблера
echo [5/5] Запуск ассемблера...
echo.

:: Запускаем ассемблер
cd /d "%~dp0Assembler"
"%ASSEMBLER_EXE%"

if errorlevel 1 (
    echo.
    echo ОШИБКА: Ассемблирование не удалось!
    cd /d "%~dp0"
    pause
    exit /b 1
)

cd /d "%~dp0"

echo.
echo.
echo ========================================
echo [OK] Все этапы выполнены успешно!
echo ========================================
echo.
echo Результаты:
echo   - Исходный код: %INPUT_FILE%
echo   - Ассемблерный код: %OUTPUT_ASM%
echo   - Лог файл: %LOG_FILE%
echo   - Объектный файл: %~dp0Assembler\Debug\out.obj
echo.
pause
