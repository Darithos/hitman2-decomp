// Differential test: ZTreeGroup_InitGlobalBounds (0x00456F30) against the original code: no calls, no globals. The five unaligned dwords at this+0x5D..0x70 are zeroed, the bytes around them
// stay; EAX = this + 0x5D is compared in full.
#include "lab.h"
#include "../../src/engine/ZTreeGroup_InitGlobalBounds.cpp"

LAB_TEST(0x00456F30, 20, ZTreeGroup_InitGlobalBounds) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00456F30;
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTreeGroup_InitGlobalBounds(self, nullptr); });
    }
}
