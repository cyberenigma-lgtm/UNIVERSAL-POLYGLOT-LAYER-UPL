$ErrorActionPreference = "Stop"
$repo = Split-Path -Parent $PSScriptRoot
$ext = if ($IsLinux -or $IsMacOS) { "" } else { ".exe" }
$uplc = Join-Path (Join-Path $repo "bin") "uplc$ext"
$uplpm = Join-Path (Join-Path $repo "bin") "upl_pm$ext"
$tmp = Join-Path ([System.IO.Path]::GetTempPath()) "upl_demo_$(Get-Random)"
New-Item -ItemType Directory -Force $tmp | Out-Null

try {
    Write-Host "====================================================================" -ForegroundColor Cyan
    Write-Host "  UPL+ v3.1-dev :: DEMO COMPLETA VERIFICABLE (DATOS REALES EN VIVO)" -ForegroundColor Cyan
    Write-Host "====================================================================" -ForegroundColor Cyan

    # 1. Absorcion poliglota real (4 lenguajes distintos via convert_polyglot_source)
    Write-Host "`n[1/5] ABSORCION POLIGLOTA (uplc absorb + uplc check)" -ForegroundColor Yellow
    "def suma(a, b):`n    return a + b" | Set-Content (Join-Path $tmp "m.py")
    "fn suma(a: i32, b: i32) -> i32 { a + b }" | Set-Content (Join-Path $tmp "m.rs")
    "IDENTIFICATION DIVISION.`nPROGRAM-ID. DEMO.`nPERFORM CALC." | Set-Content (Join-Path $tmp "m.cob")
    "int suma(int a, int b) { return a + b; }" | Set-Content (Join-Path $tmp "m.c")

    $absorbedOk = 0
    $ErrorActionPreference = "Continue"
    foreach ($f in @("m.py", "m.rs", "m.cob", "m.c")) {
        $srcF = Join-Path $tmp $f
        $uplF = Join-Path $tmp "$f.upl"
        & $uplc absorb $srcF -o $uplF | Out-Null
        & $uplc check $uplF | Out-Null
        if ($LASTEXITCODE -eq 0) {
            $absorbedOk++
            Write-Host "  [PASS] $f -> $f.upl (AST & check OK)" -ForegroundColor Green
        } else {
            Write-Host "  [FAIL] $f" -ForegroundColor Red
        }
    }

    # 2. Ejemplo multilingue real (ES) + FFI extern "C" + defer + medicion de tamano
    Write-Host "`n[2/5] COMPILACION NATIVA C99 + #line + ENDURECIMIENTO" -ForegroundColor Yellow
    $uplSrc = Join-Path (Join-Path $repo "examples") "quickstart_30s.upl"
    $exeOut = Join-Path $tmp "quickstart_demo$ext"
    $cOut = Join-Path $tmp "quickstart_demo.c"

    & $uplc --emit-c $uplSrc -o $cOut | Out-Null
    $sw = [System.Diagnostics.Stopwatch]::StartNew()
    & $uplc $uplSrc -o $exeOut | Out-Null
    $sw.Stop()
    $compileMs = $sw.ElapsedMilliseconds

    $uplBytes = (Get-Item $uplSrc).Length
    $cFileReal = if (Test-Path $cOut) { $cOut } elseif (Test-Path "$uplSrc.c") { "$uplSrc.c" } else { $null }
    $cBytes = if ($cFileReal) { (Get-Item $cFileReal).Length } else { 0 }
    $exeBytes = if (Test-Path $exeOut) { (Get-Item $exeOut).Length } else { 0 }

    if ((Test-Path $exeOut) -and (Get-Command strip -ErrorAction SilentlyContinue)) {
        strip $exeOut 2>$null
    }
    $stripBytes = if (Test-Path $exeOut) { (Get-Item $exeOut).Length } else { $exeBytes }
    $ratio = if ($exeBytes -gt 0) { [math]::Round((1.0 - ($stripBytes / $exeBytes)) * 100, 1) } else { 0 }

    Write-Host "  Fuente .upl        : $uplBytes bytes"
    Write-Host "  C99 generado (.c)  : $cBytes bytes"
    Write-Host "  Binario sin strip  : $exeBytes bytes"
    Write-Host "  Binario tras strip : $stripBytes bytes (reduccion -$ratio%)"
    Write-Host "  Tiempo compilacion : $compileMs ms"

    if ((Test-Path $exeOut) -and (-not $IsLinux) -and (-not $IsMacOS) -and (Get-Command objdump -ErrorAction SilentlyContinue)) {
        $peFlags = ((objdump -p $exeOut | Select-String -Pattern "HIGH_ENTROPY_VA|DYNAMIC_BASE|NX_COMPAT") -replace '\s+', ' ').Trim() -join ", "
        Write-Host "  Protecciones PE    : $peFlags" -ForegroundColor Green
    } elseif ((Test-Path $exeOut) -and $IsLinux -and (Get-Command readelf -ErrorAction SilentlyContinue)) {
        $elfFlags = ((readelf -lW $exeOut | Select-String -Pattern "GNU_RELRO|GNU_STACK") -replace '\s+', ' ').Trim() -join ", "
        Write-Host "  Protecciones ELF   : $elfFlags" -ForegroundColor Green
    }

    # 3. Gate de seguridad estatica (use-after-move)
    Write-Host "`n[3/5] SEGURIDAD ESTATICA (use-after-move en uplc check)" -ForegroundColor Yellow
    $moveTest = Join-Path (Join-Path $repo "tests") "test_sema_move.upl"
    $moveOut = & $uplc check $moveTest 2>&1
    $moveBlocked = ($LASTEXITCODE -ne 0)
    if ($moveBlocked) {
        Write-Host "  [PASS] Bloqueado correctamente (exit=$LASTEXITCODE):" -ForegroundColor Green
        $moveOut | ForEach-Object { Write-Host "    $_" }
    } else {
        Write-Host "  [FAIL] No detecto use-after-move" -ForegroundColor Red
    }

    # 4. Auditoria formal de recursos
    Write-Host "`n[4/5] AUDITORIA FORMAL (uplc audit)" -ForegroundColor Yellow
    $auditTest = Join-Path (Join-Path $repo "tests") "test_v230_sovereign.upl"
    & $uplc audit $auditTest | Select-String -Pattern "Cobertura|Fugas|Riesgos|VEREDICTO" | ForEach-Object { Write-Host "  $_" }

    # 5. Integridad SHA-256 de modulos
    Write-Host "`n[5/5] INTEGRIDAD CRIPTOGRAFICA (upl_pm verify)" -ForegroundColor Yellow
    & $uplpm verify | Select-String -Pattern "Certificacion|ERROR" | ForEach-Object { Write-Host "  $_" -ForegroundColor Green }

    Write-Host "`n====================================================================" -ForegroundColor Cyan
    Write-Host "  RESUMEN: Absorcion=$absorbedOk/4 | Seguridad=$(if($moveBlocked){'PASS'}else{'FAIL'}) | Strip=-$ratio% | Build=${compileMs}ms" -ForegroundColor Cyan
    Write-Host "====================================================================" -ForegroundColor Cyan

    if ($absorbedOk -lt 4 -or -not $moveBlocked) {
        exit 1
    }
}
finally {
    Remove-Item $tmp -Recurse -Force -ErrorAction SilentlyContinue
}
