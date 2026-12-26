// Differential test: FUN_0057cb50 (0x0057CB50, 25 bytes, __thiscall + one unread stack argument, RET 4): [this+4]=1, [this+8]=0, [this]=0x0065D8D0, EAX = this (full).
// Two different `this` blocks so that EAX must follow the pointer; the block (including the three written dwords) is compared after both runs.
#include "lab.h"
#include "../../src/engine/FUN_0057cb50.cpp"

LAB_TEST(0x0057CB50, 25, FUN_0057cb50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0057CB50;
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0057cb50(self, nullptr, a); });
    }
}
