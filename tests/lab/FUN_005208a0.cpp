// Differential test: FUN_005208a0 (0x005208A0, plain RET) against the original code. The five dwords at +0x11F0.. are each set to 1 with probability 1/3 (else random, never 1), so the hit
// position 0..4 and the miss path are all driven; EAX (0 or 1) is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005208a0.cpp"

LAB_TEST(0x005208A0, 28, FUN_005208a0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005208A0;
    alignas(16) uint8_t self[0x1300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const bool sparse = (c.rng.u32() & 1) != 0;
        for (int k = 0; k < 5; ++k) {
            uint32_t v = c.rng.u32();
            if (v == 1u) v = 2u;
            if (!sparse || c.rng.below(3) == 0) { if (c.rng.below(3) == 0) v = 1u; }
            lab::put32(self, 0x11F0 + 4 * k, v);
        }
        if (c.rng.below(5) == 0) for (int k = 0; k < 5; ++k) lab::put32(self, 0x11F0 + 4 * k, c.rng.below(3));   // small values: 0, 1, 2
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005208a0(self, nullptr); });
    }
}
