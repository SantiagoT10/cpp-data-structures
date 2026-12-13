$ErrorActionPreference = 'Stop'
if (-not (Get-Command g++ -ErrorAction SilentlyContinue)) {
    Write-Host 'FALLO: no se encontró g++. Instala MinGW y agrega g++ al PATH.'
    exit 1
}

$root = $PSScriptRoot
$bin = Join-Path $root 'bin'
New-Item -ItemType Directory -Force -Path $bin | Out-Null
$tests = @(Get-ChildItem -Path (Join-Path $root 'tests\*.cpp') -File)
$sources = @(Get-ChildItem -Path (Join-Path $root 'src\*.cpp') -File | ForEach-Object { $_.FullName })
$failed = $false
foreach ($test in $tests) {
    $exe = Join-Path $bin ($test.BaseName + '.exe')
    & g++ -std=c++17 -Wall -Wextra "-I$(Join-Path $root 'include')" $test.FullName @sources -o $exe
    if ($LASTEXITCODE -ne 0) {
        Write-Host "FALLO: $($test.BaseName) (compilación)"
        $failed = $true
        continue
    }
    & $exe
    if ($LASTEXITCODE -eq 0) {
        Write-Host "OK: $($test.BaseName)"
    } else {
        Write-Host "FALLO: $($test.BaseName) (ejecución)"
        $failed = $true
    }
}
if ($failed) { exit 1 }
exit 0
