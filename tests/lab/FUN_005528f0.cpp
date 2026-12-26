// Differential test: FUN_005528f0 (0x005528F0, `lea eax,[ecx+8] ; ret`) against the original code: EAX = this + 8 compared in full, for random `this` values (the function touches no memory,
// so `this` need not point at a block; the post-state of a scratch block must stay unchanged).
#include "lab.h"
#include "../../src/engine/FUN_005528f0.cpp"

LAB_TEST(0x005528F0, 4, FUN_005528f0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005528F0;
    alignas(16) uint8_t blk[0x20];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        void* self = (i & 1) ? (void*)blk : (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005528f0(self, nullptr); });
    }
}
