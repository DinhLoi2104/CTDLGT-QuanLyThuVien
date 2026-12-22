@echo off
setlocal
cd /d "%~dp0"
chcp 65001 >nul
call BienDich.bat "kiemtra/test.cpp" "KiemTra.exe"
if errorlevel 1 goto failed

.\bin\KiemTra.exe
set "result=%errorlevel%"
pause
exit /b %result%
:failed
echo Bien dich that bai.
pause
exit /b 1
