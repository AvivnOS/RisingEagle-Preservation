<#
.SYNOPSIS
    One-click setup for Rising Eagle (2008) — BYOA Edition.
    Downloads official 32-bit DXVK, backs up RisingEagle.exe, applies GameSpy-free
    Direct-IP UDP 29023 patches, and installs RisingEagleLauncher.exe + play.bat.
#>
param(
    [string]$GameDir = ""
)

$ErrorActionPreference = "Stop"

if (-not $GameDir) {
    $GameDir = Read-Host "Enter path to your Rising Eagle (2008) game folder"
}
$GameDir = $GameDir.Trim('"').Trim()
$ExePath = Join-Path $GameDir "bin\win32\RisingEagle.exe"
if (-not (Test-Path $ExePath)) {
    throw "RisingEagle.exe not found at: $ExePath"
}

$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path

# 1. Check Python + pefile
if (-not (Get-Command python -ErrorAction SilentlyContinue)) {
    throw "Python 3.10+ is required for patch_rising_eagle.py. Install Python and re-run."
}
Write-Host "[1/4] Checking Python pefile dependency..."
python -c "import pefile" 2>$null
if ($LASTEXITCODE -ne 0) {
    python -m pip install --quiet pefile
    if ($LASTEXITCODE -ne 0) { throw "Failed to install pefile." }
}

# 2. Fetch official 32-bit DXVK d3d9.dll if missing
$D3d9Path = Join-Path $GameDir "bin\win32\d3d9.dll"
if (-not (Test-Path $D3d9Path)) {
    Write-Host "[2/4] Downloading official DXVK (x32/d3d9.dll)..."
    $release = Invoke-RestMethod -Uri "https://api.github.com/repos/doitsujin/dxvk/releases/latest" -Headers @{ "User-Agent" = "RisingEagle-Preservation" }
    $asset = $release.assets | Where-Object { $_.name -match '\.tar\.gz$' } | Select-Object -First 1
    if (-not $asset) { throw "Could not locate DXVK tar.gz release asset." }
    $tmp = Join-Path $env:TEMP "dxvk_re_tmp"
    if (Test-Path $tmp) { Remove-Item -Recurse -Force $tmp }
    New-Item -ItemType Directory -Force -Path $tmp | Out-Null
    $tgz = Join-Path $tmp $asset.name
    Invoke-WebRequest -Uri $asset.browser_download_url -OutFile $tgz
    tar -xzf $tgz -C $tmp
    $extractedDll = Get-ChildItem -Path $tmp -Recurse -Filter "d3d9.dll" | Where-Object { $_.FullName -match '\\x32\\' } | Select-Object -First 1
    if (-not $extractedDll) { throw "x32/d3d9.dll not found inside DXVK archive." }
    Copy-Item $extractedDll.FullName -Destination $D3d9Path -Force
    Remove-Item -Recurse -Force $tmp
} else {
    Write-Host "[2/4] DXVK d3d9.dll already present — skipping download."
}

# 3. Apply reproducible binary patches (auto-backs up RisingEagle.exe.original)
Write-Host "[3/4] Applying GameSpy bypass & Direct-IP UDP 29023 patch..."
python (Join-Path $ScriptDir "patch_rising_eagle.py") --game-dir $GameDir
if ($LASTEXITCODE -ne 0) { throw "Patching failed." }

# 4. Install or build RisingEagleLauncher.exe + play.bat
Write-Host "[4/4] Installing launcher & play.bat..."
Copy-Item (Join-Path $ScriptDir "play.bat") -Destination (Join-Path $GameDir "play.bat") -Force
$PrebuiltLauncher = Join-Path $ScriptDir "RisingEagleLauncher.exe"
$TargetLauncher   = Join-Path $GameDir "RisingEagleLauncher.exe"
if (Test-Path $PrebuiltLauncher) {
    Copy-Item $PrebuiltLauncher -Destination $TargetLauncher -Force
} else {
    $csc = Get-ChildItem "$env:WINDIR\Microsoft.NET\Framework\v4.0*\csc.exe" -ErrorAction SilentlyContinue | Select-Object -First 1
    if (-not $csc) { throw ".NET Framework 4.x csc.exe not found." }
    & $csc.FullName /nologo /target:winexe /optimize+ /out:$TargetLauncher (Join-Path $ScriptDir "Launcher.cs")
    if ($LASTEXITCODE -ne 0) { throw "Failed to compile RisingEagleLauncher.exe." }
}

Write-Host ""
Write-Host "Done. Launch the game via: $(Join-Path $GameDir 'play.bat')" -ForegroundColor Green
