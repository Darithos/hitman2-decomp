// Differential test: FUN_0042a6f0 (0x0042A6F0) against the original code. __stdcall, one stack argument (a dword pointer, RET 4); stores 0x200 through it and returns the ADDRESS 0x006A8458 (the
// global itself is never read or written, so no fixture). The memory around the target dword is compared (a wider store would be caught).
#include "lab.h"
#include "../../src/engine/FUN_0042a6f0.cpp"

LAB_TEST(0x0042A6F0, 18, FUN_0042a6f0) {
    typedef void*(__stdcall * Fn)(void*);
    const Fn original = (Fn)0x0042A6F0;
    alignas(16) uint8_t blk[0x20];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        void* const p = blk + 4 * c.rng.below(6);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); }, [&] { return h2::impl::FUN_0042a6f0(nullptr, nullptr, p); });
    }
}
