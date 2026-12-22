@echo off
setlocal
cd /d "%~dp0"
chcp 65001 >nul
call BienDich.bat "src/server.cpp" "MaisonWeb.exe" -lws2_32
if errorlevel 1 goto failed
if not defined TV_NO_BROWSER start "" /b cmd /c "timeout /t 2 /nobreak >nul & start http://127.0.0.1:8765"
.\bin\MaisonWeb.exe
set "result=%errorlevel%"
pause
exit /b %result%
:failed
echo Bien dich that bai.
pause
exit /b 1
