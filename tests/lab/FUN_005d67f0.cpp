// Differential test: FUN_005d67f0 (0x005D67F0) against the original code. True register convention: ECX = first, EDX = last, one stack argument = dest, RET 4. A forward byte copy of
// [first, last) to dest; EAX = dest + n (dest when n <= 0, the signed test `jle`). Cases: disjoint ranges, dest inside the source range (the pattern repeats), dest below the source range
// (overlapping), n == 0, last < first by a few bytes and by a huge signed amount (nothing may be touched). The whole arena is compared afterwards.
#include "lab.h"
#include "../../src/engine/FUN_005d67f0.cpp"

LAB_TEST(0x005D67F0, 29, FUN_005d67f0) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005D67F0;
    alignas(16) uint8_t arena[0x300];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    const uint32_t base = (uint32_t)(uintptr_t)arena;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint32_t first, last, dest;
        switch (c.rng.below(7)) {
            case 0:                                                        // disjoint
                first = base + c.rng.below(0x80); last = first + 1 + c.rng.below(0x70); dest = base + 0x100 + c.rng.below(0x80); break;
            case 1:                                                        // dest inside the source range
                first = base + 0x40 + c.rng.below(0x40); last = first + 2 + c.rng.below(0x60); dest = first + 1 + c.rng.below(8); break;
            case 2:                                                        // dest below the source range
                first = base + 0x80 + c.rng.below(0x40); last = first + 2 + c.rng.below(0x60); dest = first - 1 - c.rng.below(8); break;
            case 3:                                                        // n == 0
                first = base + c.rng.below(0x100); last = first; dest = base + c.rng.below(0x200); break;
            case 4:                                                        // last a little below first
                first = base + 0x20 + c.rng.below(0x100); last = first - 1 - c.rng.below(8); dest = base + c.rng.below(0x200); break;
            case 5:                                                        // negative by a huge signed amount: nothing touched
                first = c.rng.u32(); last = first - 1 - (c.rng.u32() & 0x7FFFFFFFu); dest = c.rng.u32(); break;
            default:                                                       // exactly one byte
                first = base + c.rng.below(0x100); last = first + 1; dest = base + c.rng.below(0x200); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(first, last, dest); }, [&] { return h2::impl::FUN_005d67f0(first, last, dest); });
    }
}
