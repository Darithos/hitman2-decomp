// Differential test: FUN_005dcef0 (0x005DCEF0, __thiscall, one stack argument, RET 4) against the original code: append the cell {payload = *a1 (raw dword), tag byte = 2} at [this] + 8*[this+8], bump
// the count FIRST, read *a1 AFTER that store; EAX = the cell address. `this` and the cell array live in ONE arena: in about a third of the cases the cell sits on top of this's own header (+0, +1, +4,
// +8, +9, +0xC), and a1 points at the count field, at the cell itself, at random arena bytes or at a separate argument block (float bit patterns included).
#include "lab.h"
#include "../../src/engine/FUN_005dcef0.cpp"

LAB_TEST(0x005DCEF0, 27, FUN_005dcef0) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005DCEF0;
    alignas(16) uint8_t arena[0x100];
    alignas(16) uint8_t arg[0x10];
    uint8_t* const self = arena + 0x40;
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.add(arg, sizeof arg);
    static const uint32_t over[] = {0, 1, 4, 8, 9, 0xC};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, arg, sizeof arg);
        lab::put32(arg, 0, lab::specialF32(c.rng));
        const uint32_t n = (c.rng.below(8) == 0) ? c.rng.u32() : c.rng.below(8);
        uint32_t cell;
        if (c.rng.below(3) == 0) cell = (uint32_t)(uintptr_t)self + over[c.rng.below(sizeof over / sizeof over[0])];
        else cell = (uint32_t)(uintptr_t)arena + 0x80 + 8u * c.rng.below(8);
        lab::put32(self, 0, cell - n * 8u);
        lab::put32(self, 8, n);
        const void* a1;
        switch (c.rng.below(5)) {
            case 0: a1 = self + 8; break;
            case 1: a1 = (const void*)(uintptr_t)cell; break;
            case 2: a1 = arena + c.rng.below(0xF0); break;
            default: a1 = arg; break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005dcef0(self, nullptr, (uint32_t)(uintptr_t)a1); });
    }
}
