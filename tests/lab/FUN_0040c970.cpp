// Differential test: FUN_0040c970 (0x0040C970) against the original code. thiscall getter of the dword at this+4; the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_0040c970.cpp"

LAB_TEST(0x0040C970, 4, FUN_0040c970) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0040C970;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040c970(self, nullptr); });
    }
}
