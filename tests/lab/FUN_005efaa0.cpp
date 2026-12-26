// Differential test: FUN_005efaa0 (0x005EFAA0, __thiscall(this, a), RET 4): `[this+0x49F4] = a; return a`. Random object block and argument; the full EAX and the whole block are compared.
#include "lab.h"
#include "../../src/engine/FUN_005efaa0.cpp"

LAB_TEST(0x005EFAA0, 13, FUN_005efaa0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EFAA0;
    alignas(16) uint8_t self[0x4A10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005efaa0(self, nullptr, a); });
    }
}
