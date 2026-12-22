@echo off
setlocal
cd /d "%~dp0"
chcp 65001 >nul
call BienDich.bat "src/main.cpp" "ThuVien.exe"
if errorlevel 1 goto failed

.\bin\ThuVien.exe
set "result=%errorlevel%"
pause
exit /b %result%
:failed
echo Bien dich that bai.
pause
exit /b 1
