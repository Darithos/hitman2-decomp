// Differential test: ZWINOBJSPRITEHOLDER_vf051 (0x005AF350) against the original code.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf051.cpp"

LAB_TEST(0x005AF350, 47, ZWINOBJSPRITEHOLDER_vf051) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005AF350;
    alignas(16) uint8_t self[0x30], cursor[8], node[4][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cursor, sizeof cursor);
    sc.add(node, sizeof node);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cursor, sizeof cursor);
        lab::fill(c.rng, node, sizeof node);
        for (int n = 0; n < 4; ++n) lab::put32(node[n], 0x4, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)node[c.rng.below(4)]);
        lab::put32(self, 0x1C, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)node[c.rng.below(4)]);
        lab::put32(self, 0x18, c.rng.below(6));                    // element size in dwords (0 .. 5)
        lab::put32(cursor, 0, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)node[c.rng.below(4)]);
        lab::Both(c, sc, 0, [&] { return original(self, cursor); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZWINOBJSPRITEHOLDER_vf051(self, nullptr, cursor); });
    }
}
