// Differential test: CQuadtree_SetOrigin (0x005C78B0, __thiscall, one stack argument, RET 4) against the original code. The source vector and the object are both blocks of one arena so the
// OVERLAP cases (the vector inside the object's +0x21..+0x2D field: the stores change what the later loads see) are driven as well as the separate case; EAX = v[2] (loaded last) is compared in full.
#include "lab.h"
#include "../../src/engine/CQuadtree_SetOrigin.cpp"

LAB_TEST(0x005C78B0, 24, CQuadtree_SetOrigin) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005C78B0;
    alignas(16) uint8_t arena[0x100];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint8_t* const self = arena + 0x40;
        const uint32_t pick = c.rng.below(5);
        const uint8_t* v;
        if (pick == 0)      v = arena + 0x10;                                   // separate
        else if (pick == 1) v = self + 0x21 + (c.rng.below(13) - 6);            // overlaps the origin field, shifted by -6..+6 bytes
        else if (pick == 2) v = self + 0x21;                                    // exactly the field itself
        else if (pick == 3) v = self + 0x25 + (c.rng.below(9) - 4);
        else                v = arena + 0x80 + c.rng.below(0x40);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::CQuadtree_SetOrigin(self, nullptr, v); });
    }
}
