// Differential test: FUN_00598890 (0x00598890, two stack arguments, RET 8) against the original code: this[0x24] = a1 ; this[0x28] = a2 ; EAX = a1 (the full dword).
#include "lab.h"
#include "../../src/engine/FUN_00598890.cpp"

LAB_TEST(0x00598890, 17, FUN_00598890) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00598890;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00598890(self, nullptr, a1, a2); });
    }
}
