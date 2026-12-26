// Differential test: FUN_005b9b60 (0x005B9B60, __thiscall, pixel + alpha-invert byte, RET 8) against the original code. No calls, no globals. Pure shift/mask arithmetic over a 0x60-byte
// descriptor: masks (random / real-looking 0xFF patterns), shift counts both in range and >= 32 (x86 masks CL to 5 bits), the alpha flag 0, 1, 0x100 (low byte 0: not inverted), 0xFF and
// random (only the low byte is tested). EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b9b60.cpp"

LAB_TEST(0x005B9B60, 159, FUN_005b9b60) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B9B60;
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const bool real = (i & 1) != 0;
        for (uint32_t k = 0; k < 4; ++k) {
            lab::put32(self, 4 * k, real ? (0xFFu << (8 * k)) : c.rng.u32());
            for (uint32_t base : {0x10u, 0x20u, 0x40u, 0x50u}) {
                const uint32_t pick = c.rng.below(4);
                lab::put32(self, base + 4 * k, real ? (pick == 0 ? c.rng.below(40) : c.rng.below(9)) : (pick == 0 ? c.rng.u32() : c.rng.below(36)));
            }
        }
        const uint32_t pixel = c.rng.u32();
        uint32_t flag;
        switch (c.rng.below(5)) {
            case 0: flag = 0; break;
            case 1: flag = 1; break;
            case 2: flag = 0x100; break;
            case 3: flag = 0xFF; break;
            default: flag = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, pixel, flag); }, [&] { return h2::impl::FUN_005b9b60(self, nullptr, pixel, flag); });
    }
}
