// Differential test: FUN_005dceb0 (0x005DCEB0, __thiscall, one stack argument, RET 4) against the original code: append the cell {payload = a1, tag byte = 3} at [this] + 8*[this+8] and bump the
// count; EAX = the cell address. `this` and the cell array live in ONE arena: in about a third of the cases the cell is placed on top of this's own header (+0, +1, +4, +8, +9, +0xC) so the order
// of the count store and the cell stores is observable.
#include "lab.h"
#include "../../src/engine/FUN_005dceb0.cpp"

LAB_TEST(0x005DCEB0, 25, FUN_005dceb0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005DCEB0;
    alignas(16) uint8_t arena[0x100];
    uint8_t* const self = arena + 0x40;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    static const uint32_t over[] = {0, 1, 4, 8, 9, 0xC};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        const uint32_t n = (c.rng.below(8) == 0) ? c.rng.u32() : c.rng.below(8);
        uint32_t cell;
        if (c.rng.below(3) == 0) cell = (uint32_t)(uintptr_t)self + over[c.rng.below(sizeof over / sizeof over[0])];
        else cell = (uint32_t)(uintptr_t)arena + 0x80 + 8u * c.rng.below(8);
        lab::put32(self, 0, cell - n * 8u);
        lab::put32(self, 8, n);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005dceb0(self, nullptr, a1); });
    }
}
