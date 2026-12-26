// Differential test: FUN_005c1ba0 (0x005C1BA0, pool iterator "next") against the original code. __thiscall, no argument, plain RET; EAX = 0 (end reached: pos == end) or stride*table[pos] + base (32-bit wrap),
// compared in full; [+0x10] = pos+1 on the non-end path. The u16 index table is a real block; pos is kept inside it, `end` equals pos about a third of the time.
#include "lab.h"
#include "../../src/engine/FUN_005c1ba0.cpp"

LAB_TEST(0x005C1BA0, 31, FUN_005c1ba0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005C1BA0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t table[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(table, sizeof table);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, table, sizeof table);
        lab::putp(self, 0x04, table);
        const uint32_t pos = c.rng.below(0x40);
        lab::put32(self, 0x10, pos);
        if (c.rng.below(3) == 0) lab::put32(self, 0x08, pos);
        if (c.rng.below(5) == 0) lab::put32(self, 0x0C, c.rng.below(2) ? 0u : 0xFFFFFFFFu);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005c1ba0(self, nullptr); });
    }
}
