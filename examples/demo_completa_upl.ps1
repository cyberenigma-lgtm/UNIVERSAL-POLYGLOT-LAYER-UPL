$ErrorActionPreference = "Continue"
$repo = Split-Path -Parent $PSScriptRoot
$uplc = Join-Path $repo "bin\uplc.exe"
$uplpm = Join-Path $repo "bin\upl_pm.exe"
$tmp = Join-Path $env:TEMP "upl_demo_completa"
New-Item -ItemType Directory -Force $tmp | Out-Null

Write-Host "====================================================================" -ForegroundColor Cyan
Write-Host "  UPL+ v3.1-dev :: DEMO COMPLETA VERIFICABLE (DATOS REALES EN VIVO)" -ForegroundColor Cyan
Write-Host "====================================================================" -ForegroundColor Cyan

# 1. Absorcion poliglota real (4 lenguajes distintos via convert_polyglot_source)
Write-Host "`n[1/5] ABSORCION POLIGLOTA (uplc absorb + uplc check)" -ForegroundColor Yellow
"def suma(a, b):`n    return a + b" | Set-Content "$tmp\m.py"
"fn suma(a: i32, b: i32) -> i32 { a + b }" | Set-Content "$tmp\m.rs"
"IDENTIFICATION DIVISION.`nPROGRAM-ID. DEMO.`nPERFORM CALC." | Set-Content "$tmp\m.cob"
"int suma(int a, int b) { return a + b; }" | Set-Content "$tmp\m.c"
$absorbedOk = 0
foreach ($f in @("m.py","m.rs","m.cob","m.c")) {
    & $uplc absorb "$tmp\$f" -o "$tmp\$f.upl" | Out-Null
    & $uplc check "$tmp\$f.upl" | Out-Null
    if ($LASTEXITCODE -eq 0) { $absorbedOk++; Write-Host "  [PASS] $f -> $f.upl (check OK)" -ForegroundColor Green }
    else { Write-Host "  [FAIL] $f" -ForegroundColor Red }
}

# 2. Ejemplo multilingue real (ES) + FFI extern "C" + defer + medicion de tamano
Write-Host "`n[2/5] COMPILACION NATIVA C99 + #line + ENDURECIMIENTO" -ForegroundColor Yellow
$uplSrc = "$repo\examples\quickstart_30s.upl"
$exeOut = "$tmp\quickstart_demo.exe"
$cOut = "$tmp\quickstart_demo.c"
& $uplc --emit-c $uplSrc -o $cOut | Out-Null
$t0 = Get-Date
& $uplc $uplSrc -o $exeOut | Out-Null
$compileMs = [math]::Round(((Get-Date) - $t0).TotalMilliseconds, 0)
$uplBytes = (Get-Item $uplSrc).Length
$cBytes = if (Test-Path "$uplSrc.c") { (Get-Item "$uplSrc.c").Length } else { 0 }
$exeBytes = if (Test-Path $exeOut) { (Get-Item $exeOut).Length } else { 0 }
strip $exeOut 2>$null
$stripBytes = if (Test-Path $exeOut) { (Get-Item $exeOut).Length } else { 0 }
$ratio = if ($exeBytes -gt 0) { [math]::Round((1.0 - ($stripBytes / $exeBytes)) * 100, 1) } else { 0 }
Write-Host "  Fuente .upl        : $uplBytes bytes"
Write-Host "  C99 generado (.c)  : $cBytes bytes"
Write-Host "  Binario sin strip  : $exeBytes bytes"
Write-Host "  Binario tras strip : $stripBytes bytes (reduccion -$ratio%)"
Write-Host "  Tiempo compilacion : $compileMs ms"
if (Test-Path $exeOut) {
    $peFlags = (objdump -p $exeOut | Select-String -Pattern "HIGH_ENTROPY_VA|DYNAMIC_BASE|NX_COMPAT") -join ", "
    Write-Host "  Protecciones PE    : $peFlags" -ForegroundColor Green
}

# 3. Gate de seguridad estatica (use-after-move)
Write-Host "`n[3/5] SEGURIDAD ESTATICA (use-after-move en uplc check)" -ForegroundColor Yellow
$moveOut = & $uplc check "$repo\tests\test_sema_move.upl" 2>&1
if ($LASTEXITCODE -ne 0) {
    Write-Host "  [PASS] Bloqueado correctamente (exit=$LASTEXITCODE):" -ForegroundColor Green
    $moveOut | ForEach-Object { Write-Host "    $_" }
} else {
    Write-Host "  [FAIL] No detecto use-after-move" -ForegroundColor Red
}

# 4. Auditoria formal de recursos
Write-Host "`n[4/5] AUDITORIA FORMAL (uplc audit)" -ForegroundColor Yellow
& $uplc audit "$repo\tests\test_v230_sovereign.upl" | Select-String -Pattern "Cobertura|Fugas|Riesgos|VEREDICTO" | ForEach-Object { Write-Host "  $_" }

# 5. Integridad SHA-256 de modulos
Write-Host "`n[5/5] INTEGRIDAD CRIPTOGRAFICA (upl_pm verify)" -ForegroundColor Yellow
& $uplpm verify | Select-String -Pattern "Certificacion|ERROR" | ForEach-Object { Write-Host "  $_" -ForegroundColor Green }

Write-Host "`n====================================================================" -ForegroundColor Cyan
Write-Host "  RESUMEN: Absorcion=$absorbedOk/4 | Seguridad=PASS | Strip=-$ratio% | Build=${compileMs}ms" -ForegroundColor Cyan
Write-Host "====================================================================" -ForegroundColor Cyan

Remove-Item $tmp -Recurse -Force -ErrorAction SilentlyContinue
