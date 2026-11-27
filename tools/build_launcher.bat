@echo off
setlocal
set "CSC=%SystemRoot%\Microsoft.NET\Framework64\v4.0.30319\csc.exe"
if not exist "%CSC%" set "CSC=%SystemRoot%\Microsoft.NET\Framework\v4.0.30319\csc.exe"
if not exist "%CSC%" (
    echo ERROR: .NET Framework 4.x csc.exe not found.
    pause
    exit /b 1
)
"%CSC%" /nologo /target:winexe /optimize+ /out:"%~dp0RisingEagleLauncher.exe" /r:System.Windows.Forms.dll /r:System.Drawing.dll "%~dp0Launcher.cs"
if errorlevel 1 (
    echo Build failed.
    pause
    exit /b 1
)
echo Built RisingEagleLauncher.exe successfully.
