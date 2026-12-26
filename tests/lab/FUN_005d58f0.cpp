// Differential test: FUN_005d58f0 (0x005D58F0) against the original code: four stores into this ([4] = 0, [0x10] = a, [0xC] = 0, [8] = 0) and EAX = 0 (`xor eax,eax`, the full EAX, compared as a
// uint32_t). The post-state of the whole object compares every byte (including that the neighbours stay untouched).
#include "lab.h"
#include "../../src/engine/FUN_005d58f0.cpp"

LAB_TEST(0x005D58F0, 21, FUN_005d58f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005D58F0;
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005d58f0(self, nullptr, a); });
    }
}
