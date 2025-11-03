@echo off
chcp 65001 > nul

del /f Quiz.exe > nul 2>&1

echo Iniciando a compilação...
gcc -std=c99 -Wall main.c cJSON.c -o Quiz.exe

if %errorlevel% equ 0 (
    echo.
    echo SUCESSO! O arquivo foi compilado e gerado o executavel Quiz.exe.
    echo.
) else (
    echo.
    echo ERRO! A compilação falhou. Verifique os avisos/erros acima.
    echo.
)

pause