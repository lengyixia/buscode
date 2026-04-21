import ctypes
import time
import os
import sys
 
print("=" * 70)
print("Ford Seed-Key DLL Performance Diagnostic")
print("=" * 70)
print(f"Python version: {sys.version}")
print(f"Architecture: {'64-bit' if sys.maxsize > 2**32 else '32-bit'}")
print(f"Processor: {os.environ.get('PROCESSOR_IDENTIFIER', 'N/A')}")
print(f"Working directory: {os.getcwd()}")
print()
 
dll_path = r"D:\pythoncode\calldll\FordSeedKeyHarman2505191.dll"
print(f"Loading DLL: {dll_path}")
print(f"File exists: {os.path.exists(dll_path)}")
print(f"File size: {os.path.getsize(dll_path) if os.path.exists(dll_path) else 'N/A'} bytes")
print()
 
# Measure DLL loading time
t_load_start = time.time()
dll = ctypes.CDLL(dll_path)
t_load_end = time.time()
print(f"DLL loading time: {(t_load_end - t_load_start) * 1000:.2f} ms")
print()
 
f = dll.GenerateKeyExOpt
 
f.restype = ctypes.c_uint
f.argtypes = [
    ctypes.POINTER(ctypes.c_uint8),
    ctypes.c_uint,
    ctypes.c_uint,
    ctypes.c_char_p,
    ctypes.c_char_p,
    ctypes.POINTER(ctypes.c_uint8),
    ctypes.c_uint,
    ctypes.POINTER(ctypes.c_uint)
]
 
seed = (ctypes.c_uint8 * 16)(0x8C,0x6B,0xA6,0x22,0xF1,0x30,0xFB,0x18,0x4E,0xDF,0xCD,0x33,0x67,0x82,0xF6,0x3A)
key = (ctypes.c_uint8 * 128)()
size = ctypes.c_uint(0)
 
# Warmup call to initialize DLL internals
print("Performing warmup call to initialize DLL...")
t_warmup_start = time.time()
ret = f(seed, 16, 2, b"", b"363338353964346532303335343632613635336263646463", key, 128, ctypes.byref(size))
t_warmup_end = time.time()
warmup_time = (t_warmup_end - t_warmup_start) * 1000
print(f"Warmup call completed: ret={ret} time={warmup_time:.2f} ms")
print(f"This initializes DLL internals for faster subsequent calls\n")
 
print("Running 10 benchmark iterations (after warmup)...")
print("-" * 70)
 
times = []
for i in range(10):
    t0 = time.time()
    ret = f(seed, 16, 2, b"", b"363338353964346532303335343632613635336263646463", key, 128, ctypes.byref(size))
    elapsed_ms = (time.time()-t0) * 1000
    times.append(elapsed_ms)
    print(f"Iteration {i+1:2d}: ret={ret} size={size.value:3d} time={elapsed_ms:7.2f} ms")
 
print("-" * 70)
print(f"\nPerformance Summary (After Warmup):")
print(f"  Average time: {sum(times)/len(times):.2f} ms")
print(f"  Min time:     {min(times):.2f} ms")
print(f"  Max time:     {max(times):.2f} ms")
print(f"  Std dev:      {(sum((x - sum(times)/len(times))**2 for x in times) / len(times))**0.5:.2f} ms")
print(f"\nGenerated key: {bytes(key[:size.value]).hex().upper()}")
print(f"\nNote: First call took {warmup_time:.2f} ms (includes DLL initialization)")
print(f"Subsequent calls average {sum(times)/len(times):.2f} ms (steady state)")
 
 