// Differential test: FUN_005dc080 (0x005DC080, __thiscall getter, plain RET) against the original code: EAX = the byte at this+4 zero-extended (all of EAX compared).
#include "lab.h"
#include "../../src/engine/FUN_005dc080.cpp"

LAB_TEST(0x005DC080, 5, FUN_005dc080) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DC080;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005dc080(self, nullptr); });
    }
}
