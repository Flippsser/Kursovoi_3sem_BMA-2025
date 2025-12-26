@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

echo ========================================
echo Запуск компилятора BMA-2025
echo ========================================
echo.

:: Определение путей
set "BMA_EXE=%~dp0Debug\BMA-2025.exe"
set "INPUT_FILE=%~dp0BMA-2025\in.txt"
set "OUTPUT_ASM=%~dp0BMA-2025\out.asm"
set "LOG_FILE=%~dp0BMA-2025\in.txt.log"

:: Проверка наличия BMA-2025.exe
if not exist "%BMA_EXE%" (
    echo ОШИБКА: BMA-2025.exe не найден в %BMA_EXE%
    echo Пожалуйста, сначала скомпилируйте проект используя rebuild.bat
    pause
    exit /b 1
)

:: Проверка наличия входного файла
if not exist "%INPUT_FILE%" (
    echo ОШИБКА: Входной файл не найден: %INPUT_FILE%
    pause
    exit /b 1
)

echo Обработка файла: %INPUT_FILE%
echo Выходной файл: %OUTPUT_ASM%
echo Лог файл: %LOG_FILE%
echo.

:: Удаляем старые файлы для гарантии обновления
if exist "%OUTPUT_ASM%" del /F /Q "%OUTPUT_ASM%" >nul 2>&1
if exist "%LOG_FILE%" del /F /Q "%LOG_FILE%" >nul 2>&1

:: Запуск компилятора BMA-2025
"%BMA_EXE%" -in:"%INPUT_FILE%" -out:"%OUTPUT_ASM%" -log:"%LOG_FILE%"

if errorlevel 1 (
    echo.
    echo ОШИБКА: Компиляция исходного кода не удалась!
    pause
    exit /b 1
)

echo.
echo ========================================
echo [OK] Компиляция завершена успешно!
echo ========================================
echo.
echo Результаты:
echo   - Исходный код: %INPUT_FILE%
echo   - Ассемблерный код: %OUTPUT_ASM%
echo   - Лог файл: %LOG_FILE%
echo.

:: Проверка наличия сгенерированного asm файла
if exist "%OUTPUT_ASM%" (
    echo Файл out.asm успешно создан!
) else (
    echo ПРЕДУПРЕЖДЕНИЕ: Файл out.asm не был создан!
)
echo.
pause

