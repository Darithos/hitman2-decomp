// Differential test: FUN_0045b1d0 (0x0045B1D0) against the original code. A true register convention: ECX = destination, EDX = source (both inputs), no stack argument, plain RET; it copies
// three dwords in the order [0] [1] [2] and leaves the SECOND dword in EAX. Source and destination live in ONE block at random (unaligned, partly overlapping, identical) offsets so the
// interleaved read/write order is compared too (dst = src+4 makes the third read see the second store).
#include "lab.h"
#include "../../src/engine/FUN_0045b1d0.cpp"

LAB_TEST(0x0045B1D0, 17, FUN_0045b1d0) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x0045B1D0;
    alignas(16) uint8_t blk[0x60];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint32_t so = c.rng.below(0x20), dof = c.rng.below(0x20);
        switch (c.rng.below(6)) {
            case 0: dof = so; break;
            case 1: dof = so + 4; break;
            case 2: dof = so + 8; break;
            case 3: dof = so + 12; break;
            case 4: so = dof + 4; break;
            default: break;
        }
        void* dst = blk + dof;
        void* src = blk + so;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(dst, src); }, [&] { return h2::impl::FUN_0045b1d0(dst, src); });
    }
}
