// Differential test: FUN_005efa80 (0x005EFA80, __thiscall(this), plain RET): `return [this+0x48A7]`. A random object block; the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005efa80.cpp"

LAB_TEST(0x005EFA80, 7, FUN_005efa80) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005EFA80;
    alignas(16) uint8_t self[0x4900];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005efa80(self, nullptr); });
    }
}
