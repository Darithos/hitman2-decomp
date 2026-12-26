// Differential test: FUN_00574a20 (0x00574A20): `**a < **b` for two pointers to pointers to int; __stdcall, RET 8. EAX = (*b & 0xFFFFFF00) | (**a < **b): compared in full.
// *b is a pointer into the arena (its low byte is random, bits 8..31 must come back). The two ints are driven equal / adjacent / signed-extreme.
#include "lab.h"
#include "../../src/engine/FUN_00574a20.cpp"

LAB_TEST(0x00574A20, 30, FUN_00574a20) {
    typedef uint32_t(__stdcall * Fn)(const void*, const void*);
    const Fn original = (Fn)0x00574A20;
    alignas(16) uint8_t arena[0x100];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        // layout: a at +0 (holds pointer to +0x20), b at +8 (holds pointer to +0x31, odd address), ints at +0x20 and +0x31
        uint32_t pa = (uint32_t)(uintptr_t)(arena + 0x20 + 4 * c.rng.below(4));
        uint32_t pb = (uint32_t)(uintptr_t)(arena + 0x31 + c.rng.below(4));
        if ((i & 7) == 0) pb = pa;                                       // same int: equal
        memcpy(arena + 0x00, &pa, 4);
        memcpy(arena + 0x08, &pb, 4);
        const uint32_t va = (i & 3) == 0 ? 0x80000000u : (i & 3) == 1 ? 0x7FFFFFFFu : c.rng.u32();
        uint32_t vb = (i & 5) == 0 ? va : (i & 5) == 1 ? va + 1 : (i & 5) == 4 ? va - 1 : c.rng.u32();
        memcpy((void*)(uintptr_t)pa, &va, 4);
        if (pb != pa) memcpy((void*)(uintptr_t)pb, &vb, 4);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(arena + 0x00, arena + 0x08); },
                  [&] { return h2::impl::FUN_00574a20(nullptr, nullptr, arena + 0x00, arena + 0x08); });
    }
}
