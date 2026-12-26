// Differential test: FUN_005b7280 (0x005B7280, __thiscall, one unused argument, RET 4) against the original code. EAX = ((int)[this+8] >= (int)[this+0xC]) as a full 0/1.
// The two fields are driven to equal, off by one in both directions, sign-boundary and random values.
#include "lab.h"
#include "../../src/engine/FUN_005b7280.cpp"

LAB_TEST(0x005B7280, 20, FUN_005b7280) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B7280;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t special[] = {0u, 1u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a = c.rng.u32(), b = c.rng.u32();
        switch (c.rng.below(6)) {
            case 0: b = a; break;
            case 1: b = a + 1; break;
            case 2: b = a - 1; break;
            case 3: a = special[c.rng.below(6)]; b = special[c.rng.below(6)]; break;
            case 4: a = special[c.rng.below(6)]; break;
            default: break;
        }
        lab::put32(self, 8, a);
        lab::put32(self, 0xC, b);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005b7280(self, nullptr, a1); });
    }
}
