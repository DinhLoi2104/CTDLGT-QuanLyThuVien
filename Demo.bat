@echo off
setlocal
cd /d "%~dp0"
if not exist "bin\MaisonWeb.exe" call BienDich.bat "src/server.cpp" "MaisonWeb.exe" -lws2_32
if not exist "bin\MaisonWeb.exe" goto failed
set "demo=%TEMP%\MaisonDemo_%RANDOM%_%RANDOM%"
mkdir "%demo%\web" || goto failed
mkdir "%demo%\data" || goto failed
copy "data\mau.csv" "%demo%\data\sach.csv" >nul || goto failed
copy "web\index.html" "%demo%\web\index.html" >nul || goto failed
pushd "%demo%" || goto failed
echo Du lieu thu nam tai "%demo%"
echo http://127.0.0.1:8766 - Nhan Ctrl+C de dung truoc khi chay lai.
if not defined TV_NO_BROWSER start "" /b cmd /c "timeout /t 2 /nobreak >nul & start http://127.0.0.1:8766"
"%~dp0bin\MaisonWeb.exe" 8766
popd
pause
exit /b
:failed
echo Khong tao duoc ban demo.
pause
exit /b 1
