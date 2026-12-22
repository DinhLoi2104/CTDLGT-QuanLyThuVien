@echo off
setlocal
cd /d "%~dp0"
if not exist "bin" mkdir "bin"
pushd "bin" || exit /b 1
set "zig=%LOCALAPPDATA%\Programs\MaisonLibrary\ziglang\zig.exe"
if exist "%zig%" goto zig
where g++ >nul 2>nul && goto mingw
where cl >nul 2>nul && goto msvc
set "vswhere=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%vswhere%" goto missing
for /f "usebackq delims=" %%V in (`"%vswhere%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "vsdir=%%V"
if not defined vsdir goto missing
call "%vsdir%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64
if errorlevel 1 goto missing
:msvc
cl /nologo /std:c++17 /EHsc /utf-8 /O2 "../%~1" /Fe:"%~2"
goto done
:mingw
g++ -std=c++17 -O2 -Wall -Wextra "../%~1" %~3 -o "%~2"
goto done
:zig
echo Dang bien dich %~1 bang Zig C++17. Vui long cho...
"%zig%" c++ -std=c++17 -O2 -Wno-unqualified-std-cast-call "../%~1" %~3 -o "%~2"
goto done
:missing
popd
echo Can trinh bien dich C++17. Xem README.txt de cai dat.
exit /b 1

:done
set "result=%errorlevel%"
popd
exit /b %result%
