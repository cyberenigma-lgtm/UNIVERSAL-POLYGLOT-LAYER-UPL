"""
UPL+ v3.4.0 — 5-Minute Drop-In Example for Existing Python Projects
====================================================================
Loads `bin/upl_rt.dll` directly via standard-library `ctypes` (zero pip
packages) and compares 200,000 Python bytearray allocations vs. UPL+
64-byte hardware-aligned linear arena + O(1) reset.

Run from repo root:
    python examples/dropin_python/demo_dropin.py
"""
import ctypes
import os
import time

DLL_PATH = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "bin", "upl_rt.dll"))
lib = ctypes.CDLL(DLL_PATH)

lib.upl_rt_abi_version.restype = ctypes.c_uint32
lib.upl_rt_arena_create.argtypes = [ctypes.c_uint64]
lib.upl_rt_arena_create.restype = ctypes.c_void_p
lib.upl_rt_arena_alloc.argtypes = [ctypes.c_void_p, ctypes.c_uint64, ctypes.c_uint64]
lib.upl_rt_arena_alloc.restype = ctypes.c_void_p
lib.upl_rt_arena_reset.argtypes = [ctypes.c_void_p]
lib.upl_rt_arena_reset.restype = ctypes.c_bool
lib.upl_rt_arena_destroy.argtypes = [ctypes.c_void_p]
lib.upl_rt_arena_destroy.restype = ctypes.c_bool

ITERS = 200_000
BLOCK = 64

assert lib.upl_rt_abi_version() == 1, "Unexpected UPL+ runtime ABI version"

# 1. Pure Python repeated allocation (triggers heap + GC churn)
t0 = time.perf_counter()
acc_py = 0
for _ in range(ITERS):
    buf = bytearray(BLOCK)
    acc_py += len(buf)
ms_py = (time.perf_counter() - t0) * 1000.0

# 2. Drop-in UPL+ 64-byte hardware-aligned arena (zero heap churn)
arena = lib.upl_rt_arena_create(256)
assert arena
t1 = time.perf_counter()
acc_upl = 0
for _ in range(ITERS):
    ptr = lib.upl_rt_arena_alloc(arena, BLOCK, 64)
    acc_upl += ptr & 0x3F  # verify 64-byte alignment (always 0)
    lib.upl_rt_arena_reset(arena)
ms_upl = (time.perf_counter() - t1) * 1000.0
lib.upl_rt_arena_destroy(arena)

assert acc_upl == 0, "Expected strict 64-byte hardware alignment"
ratio = ms_py / ms_upl if ms_upl > 0 else 0.0

print("============================================================")
print("UPL+ v3.4.0 DROP-IN PYTHON DEMO (ctypes -> bin/upl_rt.dll)")
print("============================================================")
print(f"Iterations             : {ITERS:,} x {BLOCK} B blocks")
print(f"Python bytearray()     : {ms_py:7.2f} ms")
print(f"UPL+ arena(64B)+reset  : {ms_upl:7.2f} ms  -> {ratio:.2f}x FASTER (0 GC churn)")
print(f"64-byte alignment check: PASS (sum(ptr % 64) = {acc_upl})")
print("============================================================")

