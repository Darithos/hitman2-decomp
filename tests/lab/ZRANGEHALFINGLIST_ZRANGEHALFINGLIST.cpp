// Differential test: ZRANGEHALFINGLIST_ZRANGEHALFINGLIST (0x004A0C50, constructor, RET 12) against the original code. No calls, no globals: the object block is random on entry,
// the three arguments are random (including the same value twice); EAX = this is compared in full and every stored byte of the block (the fields 0x00-0x1B and the bytes beyond,
// which must stay untouched) is compared by the Scene.
#include "lab.h"
#include "../../src/engine/ZRANGEHALFINGLIST_ZRANGEHALFINGLIST.cpp"

LAB_TEST(0x004A0C50, 39, ZRANGEHALFINGLIST_ZRANGEHALFINGLIST) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004A0C50;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        if (i % 5 == 1) a2 = a1;
        if (i % 5 == 2) a3 = a1;
        if (i % 7 == 3) a1 = a2 = a3 = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZRANGEHALFINGLIST_ZRANGEHALFINGLIST(self, nullptr, a1, a2, a3); });
    }
}
