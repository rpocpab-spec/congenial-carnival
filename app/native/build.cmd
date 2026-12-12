@echo off
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do set "VS=%%i"
cd /d "%~dp0"
if not exist out mkdir out
call :arch x64 dialog64 || exit /b 1
call :arch x86 dialog32 || exit /b 1
exit /b 0

:arch
setlocal
call "%VS%\VC\Auxiliary\Build\vcvarsall.bat" %1 >nul || exit /b 1
cl /nologo /O2 /MT /EHsc /W3 /utf-8 /DUNICODE /D_UNICODE /LD dialog.cpp /Fo:out\%2.obj /Fe:out\%2.dll /link /DEF:dialog.def ole32.lib shell32.lib shlwapi.lib user32.lib advapi32.lib uuid.lib
set R=%errorlevel%
endlocal & exit /b %R%
