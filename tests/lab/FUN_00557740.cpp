// Differential test: FUN_00557740 (0x00557740, indexed getter: [[this+0x230] + index*4 - 8]) against the original code. No call is made. The table pointer at this+0x230 points at a
// test block of random dwords inside the Scene; the index is driven over the whole valid range (2 .. 33, i.e. the first to the last dword of the block). EAX = the loaded dword is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_00557740.cpp"

LAB_TEST(0x00557740, 17, FUN_00557740) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00557740;
    alignas(16) uint8_t self[0x240];
    alignas(16) uint8_t table[32 * 4];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(table, sizeof table);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, table, sizeof table);
        lab::putp(self, 0x230, table);
        const uint32_t index = 2u + c.rng.below(32);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index); }, [&] { return h2::impl::FUN_00557740(self, nullptr, index); });
    }
}
