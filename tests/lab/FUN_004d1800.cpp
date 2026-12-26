// Differential test: FUN_004d1800 (0x004D1800, `mov eax,[ecx-4] ; ret`) against the original code: `this` is an interior pointer (block + 0x20) so that this-4 lies in the block; EAX is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_004d1800.cpp"

LAB_TEST(0x004D1800, 4, FUN_004d1800) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004D1800;
    alignas(16) uint8_t blk[0x40];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        void* const self = blk + 0x20 + (c.rng.u32() & 3);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004d1800(self, nullptr); });
    }
}
