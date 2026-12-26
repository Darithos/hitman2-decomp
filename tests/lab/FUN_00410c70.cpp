// Differential test: FUN_00410c70 (0x00410C70, constructor: vtable 0x0063BBC8, arg at +4, self pointer at +0xC, flags cleared) against the original code. The object is a Scene
// block, so every written byte is compared; EAX = this compared in full.
#include "lab.h"
#include "../../src/engine/FUN_00410c70.cpp"

LAB_TEST(0x00410C70, 32, FUN_00410c70) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00410C70;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00410c70(self, nullptr, a); });
    }
}
