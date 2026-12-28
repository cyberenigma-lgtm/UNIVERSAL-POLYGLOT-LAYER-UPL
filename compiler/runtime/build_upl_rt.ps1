# ============================================================================
# Build UPL+ Runtime Static Library (libupl_rt.a) & Shared DLL (upl_rt.dll)
# Stripped, hidden symbols, strict C99 (-Werror)
# ============================================================================
$ErrorActionPreference = "Stop"

# 1. Static object + archive (maximum speed / inlining / zero DLL deps)
gcc -std=c99 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror -c compiler/runtime/upl_rt.c -o bin/upl_rt.o
ar rcs bin/libupl_rt.a bin/upl_rt.o
Remove-Item bin/upl_rt.o -ErrorAction SilentlyContinue

# 2. Shared DLL (black-box ABI for external languages & plugins)
gcc -std=c99 -O2 -Wall -Wextra -Wpedantic -Wshadow -Werror -fvisibility=hidden -DUPL_RT_BUILD_DLL -shared -s compiler/runtime/upl_rt.c -o bin/upl_rt.dll

Write-Host "[OK] Built bin/libupl_rt.a ($((Get-Item bin/libupl_rt.a).Length) B) and bin/upl_rt.dll ($((Get-Item bin/upl_rt.dll).Length) B)"

