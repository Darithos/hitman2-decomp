// Differential test: FUN_00424c50 (0x00424C50), __stdcall(a, b), RET 8: EAX = (*a == *b) ? 1 : 0 in full. The two pointers point into one block; the dword
// at b is made equal to the dword at a in a third of the cases, differs in one bit / is random otherwise, and a == b (the same dword) in some cases.
// ECX / EDX of the call are junk (the original reads neither). Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_00424c50.cpp"

LAB_TEST(0x00424C50, 20, FUN_00424c50) {
    typedef uint32_t(__stdcall * Fn)(const uint32_t*, const uint32_t*);
    const Fn original = (Fn)0x00424C50;
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        const uint32_t ia = c.rng.below(8), ib = c.rng.below(8);
        const uint32_t* a = (const uint32_t*)(blk + 4 * ia);
        const uint32_t* b = (const uint32_t*)(blk + 0x20 + 4 * ib);
        if (c.rng.below(6) == 0) b = a;
        switch (c.rng.below(3)) {
            case 0: lab::put32(blk, 0x20 + 4 * ib, lab::get32(blk, 4 * ia)); break;
            case 1: lab::put32(blk, 0x20 + 4 * ib, lab::get32(blk, 4 * ia) ^ (1u << c.rng.below(32))); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b); }, [&] { return h2::impl::FUN_00424c50(nullptr, nullptr, a, b); });
    }
}
