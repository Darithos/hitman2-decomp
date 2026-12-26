// Differential test: ZAllocMany_vf195 (0x00447C00) against the original code.
#include "lab.h"
#include "../../src/engine/ZAllocMany_vf195.cpp"

LAB_TEST(0x00447C00, 37, ZAllocMany_vf195) {
    typedef const void*(__thiscall * Fn)(void*, const void*, int32_t);   // EAX = src (arg1); both run on the same blocks, so the pointers compare by value
    const Fn original = (Fn)0x00447C00;
    alignas(16) uint8_t self[0x80], src[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        const uint8_t* s = src;
        if (c.rng.below(4) == 0) s = self + c.rng.below(0x30);     // source overlapping this: later reads see earlier stores
        const int32_t count = c.rng.coin() ? -1 : (int32_t)c.rng.u32();
        lab::Both(c, sc, 0, [&] { return original(self, s, count); }, [&] { return h2::impl::ZAllocMany_vf195(self, nullptr, s, count); });
    }
}
