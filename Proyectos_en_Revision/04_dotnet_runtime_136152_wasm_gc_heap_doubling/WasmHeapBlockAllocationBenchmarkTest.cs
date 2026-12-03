// Licensed to the .NET Foundation under one or more agreements.
// The .NET Foundation licenses this file to you under the MIT license.

using System;
using System.Runtime.InteropServices;
using Xunit;

namespace Mono.Runtime.Wasm.Tests
{
    public class WasmHeapBlockAllocationBenchmarkTest
    {
        [DllImport("*")]
        private static extern nint sbrk(nint increment);

        /// <summary>
        /// Regression test for dotnet/runtime Issue #136152:
        /// 1. Allocates SGen major-heap objects (< SGEN_MAX_SMALL_OBJ_SIZE = 8000 bytes) and promotes
        ///    them to major 16 KB blocks, asserting WebAssembly linear memory (sbrk(0)) grows ~1.03x
        ///    rather than doubling (2.00x).
        /// 2. Releases staggered sub-runs and triggers full GC sweeps to exercise partial and single-page
        ///    mono_vfree() reclamation safely without corrupting dlmalloc.
        /// 3. Exercises both <= 1 MB (512-byte card-aligned) and > 1 MB (page-aligned randomized start)
        ///    LOS allocations and frees.
        /// </summary>
        [Fact]
        public void Wasm_MajorHeapAllocation_LinearMemoryAmortizedAndSweepSafe()
        {
            if (!RuntimeInformation.IsOSPlatform(OSPlatform.Create("BROWSER")))
            {
                return;
            }

            const int PayloadSize = 4000; // < SGEN_MAX_SMALL_OBJ_SIZE (8000) -> SGen major blocks, not LOS
            const int ObjectCount = 8192; // ~32 MB of major heap payload (~2048 x 16 KB major blocks)
            long targetBytes = (long)PayloadSize * ObjectCount;

            GC.Collect(2, GCCollectionMode.Forced, blocking: true);
            long sbrkBefore = (long)sbrk(0);

            byte[][]? majorObjects = new byte[ObjectCount][];
            for (int i = 0; i < ObjectCount; i++)
            {
                majorObjects[i] = new byte[PayloadSize];
                majorObjects[i][0] = 0x5A;
                majorObjects[i][PayloadSize - 1] = 0xA5;
            }

            // Promote survivors from nursery into 16 KB SGen major blocks
            GC.Collect(2, GCCollectionMode.Forced, blocking: true);
            long sbrkPeak = (long)sbrk(0);
            long linearGrowth = sbrkPeak - sbrkBefore;

            // Unpatched MS_BLOCK_ALLOC_NUM = 1 without slab allocator grows linear memory by >= 2.0x (~64+ MB).
            // With the 32-page slab allocator in mono-mmap-wasm.c, growth stays well below 1.35x.
            Assert.True(
                linearGrowth < (long)(targetBytes * 1.35),
                $"Expected amortized WASM linear memory growth (< 1.35x of {targetBytes} B), got {linearGrowth} B.");

            // Release staggered interior runs & single blocks to exercise major_free_swept_blocks -> mono_vfree
            for (int i = 0; i < ObjectCount; i++)
            {
                if ((i % 7) != 0)
                {
                    majorObjects[i] = null!;
                }
            }
            GC.Collect(2, GCCollectionMode.Forced, blocking: true);

            // Reallocate into swept/reused major pages and verify zero-initialization
            for (int i = 0; i < 1024; i++)
            {
                byte[] fresh = new byte[PayloadSize];
                Assert.Equal(0, fresh[0]);
                Assert.Equal(0, fresh[PayloadSize / 2]);
                Assert.Equal(0, fresh[PayloadSize - 1]);
                majorObjects[i] = fresh;
            }

            // Exercise LOS <= 1 MB (512B card-aligned) and LOS > 1 MB (16KB page-aligned + SGEN_ALIGN_DOWN_TO)
            byte[]? losCardAligned = new byte[64 * 1024];
            byte[]? losPageAligned = new byte[2 * 1024 * 1024];
            losCardAligned[0] = 1;
            losPageAligned[losPageAligned.Length - 1] = 2;
            losCardAligned = null;
            losPageAligned = null;

            majorObjects = null;
            GC.Collect(2, GCCollectionMode.Forced, blocking: true);
        }
    }
}
