param(
    [string]$UplcPath = "..\upl_selfhost\uplc_stage1.exe"
)
$ErrorActionPreference = "Stop"
Push-Location $PSScriptRoot
try {
    if (!(Test-Path $UplcPath)) {
        Write-Host "[ERROR] Compiler not found: $UplcPath"
        exit 1
    }
    Write-Host "[BUILD] electronic_sensations_3d.exe ..."
    & $UplcPath electronic_sensations_3d.upl electronic_sensations_3d.exe
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    Write-Host "[BUILD] starlight_vanguard.exe ..."
    & $UplcPath starlight_vanguard.upl starlight_vanguard.exe
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

    $s1 = (Get-Item electronic_sensations_3d.exe).Length
    $s2 = (Get-Item starlight_vanguard.exe).Length
    Write-Host "[OK] electronic_sensations_3d.exe ($s1 bytes)"
    Write-Host "[OK] starlight_vanguard.exe ($s2 bytes)"
} finally {
    Pop-Location
}

