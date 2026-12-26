// Differential test: FUN_00416fd0 (0x00416FD0) against the original code. __thiscall, one stack argument i, RET 4; EAX = i & 0xFFFFFF00 (only AL written), compared in full.
// The record byte at this + 5*i + 0x808 lies in a 64-byte arena: `this` is computed back from a random target offset and i (wrapping arithmetic, as the original's LEAs),
// so any 32-bit i is driven (random, small, near 0xFFFFFFFF). The flag byte is random with bit 3 forced on / off half of the time; the arena is compared afterwards.
#include "lab.h"
#include "../../src/engine/FUN_00416fd0.cpp"

LAB_TEST(0x00416FD0, 29, FUN_00416fd0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00416FD0;
    alignas(16) uint8_t arena[0x40];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int k = 0; k < 4000; ++k) {
        lab::fill(c.rng, arena, sizeof arena);
        uint32_t i;
        switch (k % 4) {
            case 0: i = c.rng.below(16); break;
            case 1: i = 0xFFFFFFF0u + c.rng.below(16); break;
            default: i = c.rng.u32(); break;
        }
        const uint32_t off = 8 + c.rng.below(0x30);
        void* const self = (void*)((uintptr_t)arena + off - 0x808u - i * 5u);
        if (c.rng.coin()) arena[off] |= 8u; else arena[off] &= (uint8_t)~8u;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, i); }, [&] { return h2::impl::FUN_00416fd0(self, nullptr, i); });
    }
}
