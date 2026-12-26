// Differential test: ZSNDOBJ_vf129 (0x00454790) against the original code.
#include "lab.h"
#include "../../src/engine/ZSNDOBJ_vf129.cpp"

LAB_TEST(0x00454790, 25, ZSNDOBJ_vf129) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);                  // EAX = o (this->+0x18); original and ours run on the same blocks, so the pointers compare by value
    const Fn original = (Fn)0x00454790;
    alignas(16) uint8_t self[0x80], other[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::putp(self, 0x18, c.rng.below(5) == 0 ? self : other);   // the object may be this object itself
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, 0, [&] { return original(self, v); }, [&] { return h2::impl::ZSNDOBJ_vf129(self, nullptr, v); });
    }
}
