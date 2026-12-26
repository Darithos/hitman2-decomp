// Differential test: FUN_005afbb0 (0x005AFBB0, __thiscall, two stack arguments, RET 8). blockSize is driven through the signed boundary (<1, 0, 1, 2, INT_MIN, -1, large) and extra through
// the +1 wrap (0xFFFFFFFF -> 0, INT_MAX); the stored products are the low 32 bits of the signed IMUL. EAX = this is compared in full, the object is compared by the Scene.
#include "lab.h"
#include "../../src/engine/FUN_005afbb0.cpp"

LAB_TEST(0x005AFBB0, 63, FUN_005afbb0) {
    typedef void*(__thiscall * Fn)(void*, int32_t, int32_t);
    const Fn original = (Fn)0x005AFBB0;
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const int32_t sp[] = {0, 1, 2, -1, -2, 0x7FFFFFFF, (int32_t)0x80000000, 0x10000, 100, -100000, 3};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const int32_t a = c.rng.below(3) == 0 ? (int32_t)c.rng.u32() : sp[c.rng.below(sizeof sp / sizeof sp[0])];
        const int32_t b = c.rng.below(3) == 0 ? (int32_t)c.rng.u32() : sp[c.rng.below(sizeof sp / sizeof sp[0])];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::FUN_005afbb0(self, nullptr, a, b); });
    }
}
