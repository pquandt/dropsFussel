$ErrorActionPreference = 'Stop'
$PSNativeCommandUseErrorActionPreference = $true
Set-Location "$PSScriptRoot/.."
$dest = "$PWD/build/Windows"
$qt = Split-Path (Get-Command qmake.exe).Source -Parent
$qt = Split-Path $qt -Parent
cmake -S . -B build/win -G 'Visual Studio 17 2022' -A x64 -DBUNDLE_LZ4=ON "-DCMAKE_PREFIX_PATH=$qt"
cmake --build build/win --config Release --parallel
ctest --test-dir build/win -C Release --output-on-failure

# CMake selects the redistributable DLLs for this Visual Studio version.
$runtime = "$PWD/build/msvc"
cmake --install build/win --config Release --prefix "$runtime"
New-Item -ItemType Directory -Force "$dest/platforms" | Out-Null
$dlls = Get-ChildItem "$runtime/*.dll"
if (!(Test-Path "$runtime/msvcp140.dll")) { throw 'MSVC runtime missing' }
$dlls | Copy-Item -Destination $dest
$dlls | ForEach-Object {
    '!insertmacro $' + '{action} "' + $_.Name + '"'
} | Set-Content build/runtime.nsh
Copy-Item build/win/Release/katzen.exe "$dest/Katzen.exe"
foreach ($module in 'Core','Gui','Widgets') {
    Copy-Item "$qt/bin/Qt6$module.dll" $dest
}
Copy-Item "$qt/plugins/platforms/qwindows.dll","$qt/plugins/platforms/qoffscreen.dll" "$dest/platforms"
Copy-Item installer/Lizenzen $dest -Recurse -Force
$preview = Start-Process "$dest/Katzen.exe" -ArgumentList '-platform offscreen --preview' -Wait -PassThru
if ($preview.ExitCode -ne 0 -or !(Test-Path "$dest/posen.bin")) { throw 'Preview failed' }
& "$([Environment]::GetFolderPath('ProgramFilesX86'))\NSIS\makensis.exe" /INPUTCHARSET UTF8 installer/setup.nsi

# Test the installed files without access to the build's Qt libraries.
if ($env:GITHUB_ACTIONS -eq 'true') {
    $target = "$env:RUNNER_TEMP\KatzenTest"
    $setup = Start-Process build/Drops-und-Fussel-Setup-x64.exe -ArgumentList "/S /D=$target" -Wait -PassThru
    if ($setup.ExitCode -ne 0 -or !(Test-Path "$target/posen.bin")) { throw 'Setup failed' }
    $env:PATH = "$env:SystemRoot\System32;$env:SystemRoot"
    Remove-Item Env:QT_PLUGIN_PATH -ErrorAction SilentlyContinue
    $test = Start-Process "$target/Katzen.exe" -ArgumentList '--test' -WorkingDirectory $target -PassThru
    if (!$test.WaitForExit(30000) -or $test.ExitCode -ne 0) { throw 'Installed app failed' }
}
