// Differential test: FUN_00422460 (0x00422460) against the original code: __fastcall-like register convention (ECX = dst, EDX = a, one stack argument b, RET 4), *dst = *a + *b, EAX = dst.
// dst / a / b point into one arena; the cases include dst == a, dst == b, a == b and partial overlaps (the reads must come before the store).
#include "lab.h"
#include "../../src/engine/FUN_00422460.cpp"

LAB_TEST(0x00422460, 15, FUN_00422460) {
    typedef void*(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00422460;
    alignas(16) uint8_t arena[0x80];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        if (c.rng.below(4) == 0) lab::put32(arena, 0x10, 0xFFFFFFFFu);
        if (c.rng.below(4) == 0) lab::put32(arena, 0x20, 0x00000001u);
        uint8_t* const d = arena + 4 * c.rng.below(8);
        uint8_t* a = arena + 4 * c.rng.below(8);
        uint8_t* b = arena + 4 * c.rng.below(8);
        switch (c.rng.below(6)) {
            case 0: a = d; break;
            case 1: b = d; break;
            case 2: a = b; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(d, a, b); }, [&] { return h2::impl::FUN_00422460(d, a, b); });
    }
}
