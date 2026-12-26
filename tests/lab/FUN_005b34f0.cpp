// Differential test: FUN_005b34f0 (0x005B34F0, `lea eax,[ecx+4]; ret`) against the original code. EAX = this+4, compared in full; the block is untouched.
#include "lab.h"
#include "../../src/engine/FUN_005b34f0.cpp"

LAB_TEST(0x005B34F0, 4, FUN_005b34f0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B34F0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        // vary the receiver (also unaligned and near the top of the address space, where the lea wraps)
        uint8_t* p = self + (i & 7);
        if (i % 11 == 0) p = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(0xFFFFFFFCu));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(p); }, [&] { return h2::impl::FUN_005b34f0(p, nullptr); });
    }
}
