// Differential test: FUN_00495f20 (0x00495F20, __thiscall, RET 8, two unused stack arguments, x87 inside) against the original code. Global fixture g_pSysInterface points INTO one arena
// (the system-interface block at arena+0x400), so `this` can be placed with this+0x7A == sys+0x38 (the alias path that skips the copy) or elsewhere in the arena. The dword at sys+0x189C is
// zero about a third of the time (skips the x87 part). this+0x8E gets float patterns (zero, negative, +-inf, NaN, denormal, ordinary): the product with 0.0 and the stores are compared
// bit for bit. EAX = 0 compared in full.
#include "lab.h"
#include "../../src/engine/FUN_00495f20.cpp"

LAB_TEST(0x00495F20, 72, FUN_00495f20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00495F20;
    alignas(16) uint8_t arena[0x3000];
    uint8_t* const sysblk = arena + 0x400;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.globalPtr(0x006A8C64, sysblk, 0);
    static const uint32_t pats[] = {0x00000000u, 0x80000000u, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x00000001u, 0x3F800000u, 0xC2480000u, 0x7F7FFFFFu};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint8_t* const self = (c.rng.below(3) == 0) ? (sysblk + 0x38 - 0x7A) : (arena + 0x2600);
        if (c.rng.below(3) == 0) lab::put32(sysblk, 0x189C, 0);
        lab::put32(self, 0x8E, (c.rng.below(3) == 0) ? c.rng.u32() : pats[c.rng.below(9)]);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::FUN_00495f20(self, nullptr, a1, a2); });
    }
}
