// Differential test: FUN_00565dd0 (0x00565DD0, __fastcall(ECX = first, EDX = last) + one stack argument, RET 4): forward dword copy [first,last) -> dest, EAX = dest + 4n. One arena block holds source and
// destination (overlapping both ways, unaligned too); n covers <= 0 (also last = first - 1 and a non-multiple of 4 byte distance), 1 and up to 40 dwords.
#include "lab.h"
#include "../../src/engine/FUN_00565dd0.cpp"

LAB_TEST(0x00565DD0, 31, FUN_00565dd0) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00565DD0;
    alignas(16) uint8_t arena[0x400];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    const uint32_t base = (uint32_t)(uintptr_t)arena;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        const uint32_t s0 = 0x100 + c.rng.below(0x80) * ((i & 4) ? 1 : 4);
        uint32_t d0 = 0x100 + c.rng.below(0x80) * ((i & 8) ? 1 : 4);
        if (i & 16) d0 = s0 + 4 * c.rng.below(8) - 16;
        uint32_t first = base + s0, last, dest = base + d0;
        switch (c.rng.below(6)) {
            case 0: last = first; break;
            case 1: last = first - 1 - c.rng.below(40); break;
            case 2: last = first + 4; break;
            case 3: last = first + 3; break;
            case 4: last = first + 4 * c.rng.below(40) + c.rng.below(4); break;
            default: last = first + 4 * (1 + c.rng.below(40)); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(first, last, dest); }, [&] { return h2::impl::FUN_00565dd0(first, last, dest); });
    }
}
