// Differential test: ZPICOBJ_vf130 (0x0044B5A0) against the original code.
#include "lab.h"
#include "../../src/engine/ZPICOBJ_vf130.cpp"

LAB_TEST(0x0044B5A0, 24, ZPICOBJ_vf130) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);        // EAX = the dword read from src+8
    const Fn original = (Fn)0x0044B5A0;
    alignas(16) uint8_t self[0x40], src[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        const uint8_t* s = src;
        switch (c.rng.below(6)) {                                  // source overlapping the destination dwords: later reads see earlier stores
            case 0: s = self + 0x1C; break;
            case 1: s = self + 0x14; break;
            case 2: s = self + 0x18; break;
            case 3: s = self + 0x1A; break;
            default: break;
        }
        lab::Both(c, sc, 0, [&] { return original(self, s); }, [&] { return h2::impl::ZPICOBJ_vf130(self, nullptr, s); });
    }
}
