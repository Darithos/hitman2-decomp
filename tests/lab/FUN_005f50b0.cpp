// Differential test: FUN_005f50b0 (0x005F50B0) against the original code (__thiscall, two stack arguments, RET 8): `[this+4]=a1 ; [this+8]=a2 ; EAX = a1`. EAX compared in full, both dwords
// compared in the post-state (random contents around them, so a store at the wrong offset or width shows).
#include "lab.h"
#include "../../src/engine/FUN_005f50b0.cpp"

LAB_TEST(0x005F50B0, 17, FUN_005f50b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005F50B0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_005f50b0(self, nullptr, a1, a2); });
    }
}
