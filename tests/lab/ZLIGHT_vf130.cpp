// Differential test: ZLIGHT_vf130 (0x00424C70) against the original code: `mov eax,[ecx+0x18]; ret`.
// Full EAX compared; the post-state of the object (nothing may be written) is compared as well.
#include "lab.h"
#include "../../src/engine/ZLIGHT_vf130.cpp"

LAB_TEST(0x00424C70, 4, ZLIGHT_vf130) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00424C70;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if ((i & 7) == 0) lab::put32(self, 0x18, 0);
        if ((i & 7) == 1) lab::put32(self, 0x18, 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLIGHT_vf130(self, nullptr); });
    }
}
