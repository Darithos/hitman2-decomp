// Differential test: FUN_004d1810 (0x004D1810, `lea eax,[ecx-0x72] ; ret`) against the original code. `this` is also driven through small and huge values (the original makes no memory access, so a
// pointer need not be mapped); EAX is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_004d1810.cpp"

LAB_TEST(0x004D1810, 4, FUN_004d1810) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004D1810;
    alignas(16) uint8_t blk[0x20];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint32_t v = c.rng.u32();
        switch (i & 3) {
            case 0: v = c.rng.u32() & 0x7F; break;                // below 0x72: the subtraction wraps
            case 1: v = 0x72; break;
            case 2: v = 0xFFFFFFFFu; break;
            default: break;
        }
        void* const self = (void*)(uintptr_t)v;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004d1810(self, nullptr); });
    }
}
