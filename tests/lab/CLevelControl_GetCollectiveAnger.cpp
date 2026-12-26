// Differential test: CLevelControl_GetCollectiveAnger (0x00507B90) against the original code. The signed dword at the odd offset +0x24D is driven through 0, 1, 2, -1, INT_MIN, INT_MAX
// and random values: the decay `v > 0 ? v - 1` and the re-read result are compared (EAX in full) together with the stored value (post-state).
#include "lab.h"
#include "../../src/engine/CLevelControl_GetCollectiveAnger.cpp"

LAB_TEST(0x00507B90, 24, CLevelControl_GetCollectiveAnger) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00507B90;
    alignas(16) uint8_t self[0x280];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t k[] = {0u, 1u, 2u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0x80000001u, 100u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(4) != 0) lab::put32(self, 0x24D, k[c.rng.below(sizeof k / sizeof k[0])]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CLevelControl_GetCollectiveAnger(self, nullptr); });
    }
}
