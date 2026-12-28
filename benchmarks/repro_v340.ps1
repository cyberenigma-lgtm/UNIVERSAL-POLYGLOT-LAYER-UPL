# ============================================================================
# UPL+ v3.4.0 — Open Reproducible Benchmark Runner
# ============================================================================
# Prints host hardware/toolchain specs and executes the verified v3.4.0
# silicon benchmarks so any engineer can reproduce the published numbers.
# Usage: pwsh benchmarks/repro_v340.ps1  (or powershell -File ...)
# ============================================================================
$ErrorActionPreference = "Stop"

Write-Host "============================================================"
Write-Host "UPL+ v3.4.0 REPRODUCIBLE BENCHMARK ENVIRONMENT"
Write-Host "============================================================"
$cpu = try { (Get-CimInstance Win32_Processor | Select-Object -First 1).Name.Trim() } catch { $env:PROCESSOR_IDENTIFIER }
$ramGB = try { [math]::Round((Get-CimInstance Win32_ComputerSystem).TotalPhysicalMemory / 1GB, 1) } catch { "N/A (sandbox)" }
$os = try { (Get-CimInstance Win32_OperatingSystem).Caption } catch { [System.Environment]::OSVersion.VersionString }
$gccVer = (gcc --version | Select-Object -First 1)
Write-Host "OS   : $os"
Write-Host "CPU  : $cpu"
Write-Host "RAM  : $ramGB GB"
Write-Host "GCC  : $gccVer"
Write-Host "DATE : $(Get-Date -Format 'yyyy-MM-dd HH:mm:ss')"
Write-Host "============================================================"

# 1. Build runtime static library + DLL strictly (-Werror)
& powershell -NoProfile -ExecutionPolicy Bypass -File compiler\runtime\build_upl_rt.ps1

# 2. Microbenchmark: calloc/free vs upl_rt_arena(64B)+reset vs triad_verify
$benchExe = Join-Path $env:TEMP "upl_bench_v340_repro.exe"
gcc -std=c99 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror tests\bench_v340_jump.c bin\libupl_rt.a -o $benchExe
if ($LASTEXITCODE -ne 0) { exit 1 }
& $benchExe
Remove-Item $benchExe -ErrorAction SilentlyContinue

# 3. Streaming 400 MB terrain benchmark (fixed 4 MB + 2 MB window)
.\bin\uplc.exe run examples\terrain_stream_400mb.upl
if ($LASTEXITCODE -ne 0) { exit 1 }

# 4. External Python ctypes drop-in benchmark
python examples\dropin_python\demo_dropin.py
exit $LASTEXITCODE
