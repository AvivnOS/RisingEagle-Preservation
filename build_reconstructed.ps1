param(
    [switch]$Clean,
    [switch]$DumpUndefs
)

$ErrorActionPreference = 'Stop'

$Root      = $PSScriptRoot
$FallbackToolchain = 'E:\developer tools\w64devkit\llvm-mingw-20260616-msvcrt-x86_64\bin'
if ($env:MINGW_BIN -and (Test-Path (Join-Path $env:MINGW_BIN 'i686-w64-mingw32-g++.exe'))) {
    $Toolchain = $env:MINGW_BIN
} elseif ($cmdGpp = Get-Command 'i686-w64-mingw32-g++.exe' -ErrorAction SilentlyContinue) {
    $Toolchain = Split-Path -Parent $cmdGpp.Source
} elseif (Test-Path (Join-Path $FallbackToolchain 'i686-w64-mingw32-g++.exe')) {
    $Toolchain = $FallbackToolchain
} else {
    throw "i686-w64-mingw32-g++.exe not found. Set `$env:MINGW_BIN or add llvm-mingw to PATH."
}
$Gpp       = Join-Path $Toolchain 'i686-w64-mingw32-g++.exe'
$Ar        = Join-Path $Toolchain 'i686-w64-mingw32-ar.exe'
$VendorInc = Join-Path $Root 'vendor\nebuladevice2\nebula2\code\nebula2\inc'
$NmapInc   = Join-Path $Root 'vendor\nebuladevice2\nebula2\code\contrib\nmap\inc'
$VendorSrc = Join-Path $Root 'vendor\nebuladevice2\nebula2\code\nebula2\src'
$NmapSrc   = Join-Path $Root 'vendor\nebuladevice2\nebula2\code\contrib\nmap\src\map'
$BuildDir  = Join-Path $Root 'build'
$ObjProp   = Join-Path $BuildDir 'obj\proprietary'
$ObjExt    = Join-Path $BuildDir 'obj\nebula2_ext'
$ObjVend   = Join-Path $BuildDir 'obj\vendor_n2'
$ObjBridge = Join-Path $BuildDir 'obj\bridge'

if ($Clean -and (Test-Path $BuildDir)) {
    Remove-Item -Recurse -Force $BuildDir
}
New-Item -ItemType Directory -Force -Path $ObjProp, $ObjExt, $ObjVend, $ObjBridge | Out-Null

# Ensure documented 2-line MinGW/Clang union-initializer compatibility fix in vendor nstring.h
$NStringH = Join-Path $VendorInc 'util\nstring.h'
if (-not (Test-Path $NStringH)) {
    throw "vendor\nebuladevice2 not found. Clone Teivaz/nebula2 at 7485dd43209183c9b10fad026049498fe770549a into vendor\nebuladevice2 first."
}
$NStrContent = [System.IO.File]::ReadAllText($NStringH, [System.Text.Encoding]::GetEncoding('iso-8859-1'))
if ($NStrContent -match 'strLen\(0\),\s*\r?\n\s*localStrLen\(0\)') {
    Write-Host '[PATCH] Applying 2-line MinGW union-init fix to vendor nstring.h'
    $NStrFixed = [regex]::Replace($NStrContent, 'strLen\(0\),\s*\r?\n(\s*)localStrLen\(0\)\s*\r?\n\{', "strLen(0)`n{`n    this->localStrLen = 0;")
    [System.IO.File]::WriteAllText($NStringH, $NStrFixed, [System.Text.Encoding]::GetEncoding('iso-8859-1'))
}

function Compile-Unit {
    param([string]$Src, [string]$Obj, [string[]]$ExtraFlags)
    if ((Test-Path $Obj) -and ((Get-Item $Obj).LastWriteTimeUtc -ge (Get-Item $Src).LastWriteTimeUtc)) {
        return
    }
    $argsList = @('-c', '-O1') + $ExtraFlags + @($Src, '-o', $Obj)
    & $Gpp @argsList
    if ($LASTEXITCODE -ne 0) {
        throw "Compile failed ($LASTEXITCODE): $Src"
    }
}

# 1. Proprietary Rising Eagle modules (116 .cc files)
$propFiles = Get-ChildItem (Join-Path $Root 'src_reconstructed') -Recurse -Filter '*.cc' |
    Where-Object { $_.FullName -notmatch '_legacy_stubs' -and $_.FullName -notmatch '\\nebula2\\' } |
    Sort-Object FullName
$propObjs = @()
Write-Host "[1/4] Compiling $($propFiles.Count) proprietary Rising Eagle TUs..."
foreach ($f in $propFiles) {
    $rel = $f.FullName.Substring((Join-Path $Root 'src_reconstructed\').Length).Replace('\', '_')
    $obj = Join-Path $ObjProp ($rel + '.o')
    Compile-Unit -Src $f.FullName -Obj $obj -ExtraFlags @('-Wall', '-Wextra', '-Wno-invalid-offsetof')
    $propObjs += $obj
}

# 2. Reconstructed Custom Nebula2 Extensions (non-bridge, non-smoke, non-stubs)
$extFiles = Get-ChildItem (Join-Path $Root 'src_reconstructed\nebula2') -Filter '*.cc' |
    Where-Object { $_.Name -notin @('re_nebula_bridge.cc', 're_unresolved_stubs.cc', 're_smoke_main.cc') } |
    Sort-Object FullName
$extObjs = @()
Write-Host "[2/4] Compiling $($extFiles.Count) reconstructed custom Nebula2 extension TUs..."
foreach ($f in $extFiles) {
    $obj = Join-Path $ObjExt ($f.Name + '.o')
    Compile-Unit -Src $f.FullName -Obj $obj -ExtraFlags @('-Wall', '-Wextra', '-Wno-invalid-offsetof')
    $extObjs += $obj
}

# 3. Genuine Stock Radon Labs Nebula2 Core Subset (DX9/Tcl/DevIL-free, 91 TUs)
$vendExcluded = @(
    'ndirectorywatchhandler.cc',
    'nscriptserver_main.cc',
    'nnpkfileserver_main.cc',
    'nnpkfile.cc',
    'nnpkdirectory.cc',
    'nnpkfilewrapper.cc',
    'nstream.cc',
    'ndbgalloc.cc'
)
$vendFiles = @()
foreach ($mod in @('kernel', 'file', 'variable', 'resource', 'mathlib', 'misc', 'util', 'signals')) {
    $dir = Join-Path $VendorSrc $mod
    if (Test-Path $dir) {
        $vendFiles += Get-ChildItem $dir -Filter '*.cc' | Where-Object { $_.Name -notin $vendExcluded } | Sort-Object FullName
    }
}
foreach ($nm in @('nbmpfile.cc', 'nimagefile.cc', 'npixelformat.cc')) {
    $p = Join-Path $NmapSrc $nm
    if (Test-Path $p) { $vendFiles += Get-Item $p }
}
$vendObjs = @()
Write-Host "[3/4] Compiling $($vendFiles.Count) genuine stock Nebula2 core TUs..."
foreach ($f in $vendFiles) {
    $raw = [System.IO.File]::ReadAllText($f.FullName, [System.Text.Encoding]::GetEncoding('iso-8859-1'))
    $m = [regex]::Match($raw, 'nNebula(?:Script|Root|ClassStaticInit)?Class(?:StaticInit)?\s*\(\s*(\w+)')
    if ($f.Name.EndsWith('_cmds.cc')) {
        $stem = $f.Name.Substring(0, $f.Name.Length - 8).ToLower()
    } elseif ($m.Success) {
        $stem = $m.Groups[1].Value.ToLower()
    } else {
        $stem = [regex]::Replace([System.IO.Path]::GetFileNameWithoutExtension($f.Name), '_(main|cmds|load|beginend|ver)$', '').ToLower()
    }
    $obj = Join-Path $ObjVend ($f.Directory.Name + '_' + $f.Name + '.o')
    $flags = @(
        '-fpermissive', '-w', '-D__WIN32__', '-DWIN32',
        "-Dn_init=n_init_$stem", "-Dn_create=n_create_$stem", "-Dn_initcmds=n_initcmds_$stem",
        "-I$VendorInc", "-I$NmapInc"
    )
    Compile-Unit -Src $f.FullName -Obj $obj -ExtraFlags $flags
    $vendObjs += $obj
}

# 4. Bridge + Unresolved Boundary Stubs + Smoke Entry
$bridgeSrc = Join-Path $Root 'src_reconstructed\nebula2\re_nebula_bridge.cc'
$bridgeObj = Join-Path $ObjBridge 're_nebula_bridge.o'
Write-Host '[4/4] Compiling Nebula2 bridge and linking targets...'
Compile-Unit -Src $bridgeSrc -Obj $bridgeObj -ExtraFlags @('-fpermissive', '-Wno-invalid-offsetof', '-D__WIN32__', '-DWIN32', "-I$VendorInc")

$bridgeObjs = @($bridgeObj)
$stubsSrc = Join-Path $Root 'src_reconstructed\nebula2\re_unresolved_stubs.cc'
if ((-not $DumpUndefs) -and (Test-Path $stubsSrc)) {
    $stubsObj = Join-Path $ObjBridge 're_unresolved_stubs.o'
    Compile-Unit -Src $stubsSrc -Obj $stubsObj -ExtraFlags @('-Wno-unused-parameter')
    $bridgeObjs += $stubsObj
}

$smokeSrc = Join-Path $Root 'src_reconstructed\nebula2\re_smoke_main.cc'
$smokeObj = Join-Path $ObjBridge 're_smoke_main.o'
Compile-Unit -Src $smokeSrc -Obj $smokeObj -ExtraFlags @('-fpermissive', '-Wno-invalid-offsetof', '-D__WIN32__', '-DWIN32', "-I$VendorInc")

$allLibObjs = $propObjs + $extObjs + $vendObjs + $bridgeObjs
$rspLib = Join-Path $BuildDir 'lib_objs.rsp'
$allLibObjs | ForEach-Object { '"' + $_.Replace('\', '/') + '"' } | Set-Content -Encoding ASCII $rspLib

$libPath = Join-Path $BuildDir 'libRisingEagle.a'
if (Test-Path $libPath) { Remove-Item -Force $libPath }
& $Ar rcs $libPath "@$rspLib"
if ($LASTEXITCODE -ne 0) { throw "Archive failed ($LASTEXITCODE)" }
Write-Host "[OK] Archived $libPath ($($allLibObjs.Count) object files)"

$exePath = Join-Path $BuildDir 'RisingEagle_re_smoke.exe'
$linkArgs = @(
    $smokeObj, "@$rspLib",
    '-static', '-Wl,--error-limit=0',
    '-lkernel32', '-luser32', '-lws2_32', '-ladvapi32', '-lwinmm', '-lole32', '-lshell32', '-ldbghelp', '-lwininet',
    '-o', $exePath
)

if ($DumpUndefs) {
    $undefOut = Join-Path $BuildDir 'fresh_undefs.log'
    $prevEap = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    $rawErr = & $Gpp @linkArgs 2>&1 | Out-String
    $code = $LASTEXITCODE
    $ErrorActionPreference = $prevEap
    [System.IO.File]::WriteAllText($undefOut, $rawErr, [System.Text.Encoding]::UTF8)
    Write-Host "[DUMP] Fresh link exit=$code; saved $(($rawErr -split "`n").Count) lines to $undefOut"
    exit 0
}

& $Gpp @linkArgs
if ($LASTEXITCODE -ne 0) {
    throw "Final link failed ($LASTEXITCODE)"
}
Write-Host "[OK] Linked $exePath (0 unresolved linker symbols, 0 ODR duplicates; boundary/thunk stubs explicitly categorized in re_unresolved_stubs.cc)"

Write-Host '[RUN] Executing RisingEagle_re_smoke.exe...'
& $exePath
if ($LASTEXITCODE -ne 0) {
    throw "Smoke test failed ($LASTEXITCODE)"
}
Write-Host "[DONE] Total TUs linked: $($allLibObjs.Count) ($($propObjs.Count) proprietary + $($extObjs.Count) custom Nebula2 ext + $($vendObjs.Count) genuine Nebula2 core + $($bridgeObjs.Count) bridge/stub) + smoke main"
