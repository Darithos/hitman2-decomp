// Differential test: FUN_005b02d0 (0x005B02D0, __thiscall, two stack arguments, RET 8): `rep movsd` of `count` dwords from `src` to the pointer stored at this+4. Count 0 (nothing moves) and 1..24
// are driven; source and destination are arena blocks that sometimes OVERLAP (forward copy by one dword at a time: the same result as the original's `rep movsd`). EAX = this is compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005b02d0.cpp"

LAB_TEST(0x005B02D0, 22, FUN_005b02d0) {
    typedef void*(__thiscall * Fn)(void*, const void*, uint32_t);
    const Fn original = (Fn)0x005B02D0;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t arena[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arena, sizeof arena);
        const uint32_t count = c.rng.below(4) == 0 ? 0u : 1u + c.rng.below(24);
        uint8_t* const dst = arena + 0x80 + c.rng.below(0x20);
        const uint8_t* src;
        const uint32_t k = c.rng.below(4);
        if (k == 0) src = arena + c.rng.below(0x60);                             // disjoint, below
        else if (k == 1) src = dst + 4 * (c.rng.below(7) + 1) - 0x20 + 0x20;      // overlaps ahead of the destination (read after write)
        else if (k == 2) src = dst - 4 * (c.rng.below(7) + 1);                    // overlaps behind
        else src = arena + 0x120 + c.rng.below(0x40);                             // disjoint, above
        lab::putp(self, 4, dst);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src, count); }, [&] { return h2::impl::FUN_005b02d0(self, nullptr, src, count); });
    }
}
