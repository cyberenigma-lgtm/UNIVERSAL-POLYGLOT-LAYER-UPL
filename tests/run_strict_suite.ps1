# ============================================================================
# UPL+ v3.4.0 Strict Verification Suite (Real exit codes + -Werror C99)
# ============================================================================
# Verifies retrocompatibility, polyglot coexistence, std.arena hardware
# alignment, std.result, std.ffi / extern C, negative move semantics,
# and strict ANSI C99 compilation (-std=c99 -O2 -Wall -Wextra -Wpedantic -Werror).
# ============================================================================

$ErrorActionPreference = "Stop"
$pass = 0
$fail = 0

function Run-Test([string]$Name, [string]$File, [int]$ExpectedExit = 0, [switch]$CheckOnly, [switch]$StrictC99) {
    if ($CheckOnly) {
        & .\bin\uplc.exe check $File | Out-Host
    } else {
        & .\bin\uplc.exe run $File | Out-Host
    }
    $rc = $LASTEXITCODE
    if ($rc -ne $ExpectedExit) {
        Write-Host "[FAIL] $Name (exit=$rc, expected=$ExpectedExit)" -ForegroundColor Red
        $script:fail++
        return
    }
    if ($StrictC99) {
        $cFile = "$File.c"
        $oFile = "$File.strict.o"
        & .\bin\uplc.exe build $File -t c -o $cFile | Out-Null
        & gcc -std=c99 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror -Icompiler/runtime -c $cFile -o $oFile
        $gccRc = $LASTEXITCODE
        Remove-Item $oFile -ErrorAction SilentlyContinue
        if ($gccRc -ne 0) {
            Write-Host "[FAIL] $Name strict C99 -Werror (gcc exit=$gccRc)" -ForegroundColor Red
            $script:fail++
            return
        }
    }
    Write-Host "[PASS] $Name" -ForegroundColor Green
    $script:pass++
}

# 1. Negative exit-code propagation guard (ensures uplc run never swallows failures)
$tmpFail = "tests\_tmp_strict_exit42.upl"
[System.IO.File]::WriteAllText((Join-Path $PWD $tmpFail), "funcion main() -> i32 { retornar 42; }`n", [System.Text.UTF8Encoding]::new($false))
Run-Test "exit-code propagation (42)" $tmpFail -ExpectedExit 42
Remove-Item $tmpFail, "$tmpFail.c", "$tmpFail.exe" -ErrorAction SilentlyContinue

# 2. Core v3.4.0 & retrocompat suite
Run-Test "std.arena basic"               "tests\test_std_arena.upl"          -StrictC99
Run-Test "std.arena stress (10k + 64B)"  "tests\test_std_arena_stress.upl"   -StrictC99
Run-Test "std.result (zero exceptions)"  "tests\test_std_result.upl"         -StrictC99
Run-Test "extern C FFI"                  "tests\test_extern_c.upl"
Run-Test "polyglot prog-langs (Py/Go/JS)" "tests\test_polyglot_prog_langs.upl" -StrictC99
Run-Test "coexistence (ES+EN+FR+C99)"    "examples\coexistence_polyglot.upl" -StrictC99
Run-Test "streaming terrain 400MB bench" "examples\terrain_stream_400mb.upl"
Run-Test "use-after-move negative check" "tests\test_sema_move.upl"          -ExpectedExit 1 -CheckOnly

Write-Host "========================================"
Write-Host "STRICT SUITE SUMMARY: PASS=$pass | FAIL=$fail"
Write-Host "========================================"
if ($fail -gt 0) { exit 1 }
exit 0

