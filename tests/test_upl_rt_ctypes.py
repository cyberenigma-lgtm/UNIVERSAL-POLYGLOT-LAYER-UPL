import ctypes
import os
import sys

dll_path = os.path.abspath("bin/upl_rt.dll")
lib = ctypes.CDLL(dll_path)

assert lib.upl_rt_abi_version() == 1

lib.upl_rt_arena_create.restype = ctypes.c_void_p
lib.upl_rt_arena_create.argtypes = [ctypes.c_uint64]
lib.upl_rt_arena_alloc.restype = ctypes.c_void_p
lib.upl_rt_arena_alloc.argtypes = [ctypes.c_void_p, ctypes.c_uint64, ctypes.c_uint64]
lib.upl_rt_arena_destroy.argtypes = [ctypes.c_void_p]
lib.upl_rt_arena_destroy.restype = ctypes.c_bool

arena = lib.upl_rt_arena_create(1024)
assert arena is not None
ptr = lib.upl_rt_arena_alloc(arena, 128, 64)
assert ptr and (ptr % 64 == 0), f"Unaligned pointer: {ptr}"
assert lib.upl_rt_arena_destroy(arena)


class UplRtKeyTriad(ctypes.Structure):
    _fields_ = [
        ("slot_t2", ctypes.c_uint32),
        ("slot_t6", ctypes.c_uint32),
        ("slot_t8", ctypes.c_uint32),
        ("verify_tag", ctypes.c_uint32),
    ]


lib.upl_rt_key_split3.argtypes = [
    ctypes.c_uint32,
    ctypes.c_uint32,
    ctypes.c_uint32,
    ctypes.POINTER(UplRtKeyTriad),
]
lib.upl_rt_key_split3.restype = ctypes.c_bool
lib.upl_rt_key_join3_verified.argtypes = [
    ctypes.POINTER(UplRtKeyTriad),
    ctypes.POINTER(ctypes.c_uint32),
]
lib.upl_rt_key_join3_verified.restype = ctypes.c_bool

tr = UplRtKeyTriad()
out = ctypes.c_uint32(0)
demo_key = 0x13579BDF

assert lib.upl_rt_key_split3(demo_key, 0xA1B2C3D4, 0x55667788, ctypes.byref(tr))
assert lib.upl_rt_key_join3_verified(ctypes.byref(tr), ctypes.byref(out))
assert out.value == demo_key

# Tamper slot_t6 -> must fail closed (False, out == 0)
tr.slot_t6 ^= 1
assert not lib.upl_rt_key_join3_verified(ctypes.byref(tr), ctypes.byref(out))
assert out.value == 0

print("[PASS] upl_rt.dll called from Python ctypes OK | ABI=v1 | 64B aligned | 3-way tamper rejected")
sys.exit(0)

