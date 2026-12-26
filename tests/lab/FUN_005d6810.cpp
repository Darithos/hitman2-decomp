// Differential test: FUN_005d6810 (0x005D6810) against the original code. True register convention: ECX = first, EDX = last, THREE stack dwords (only the first, dest, is read), RET 0x0C.
// A forward byte copy of [first, last) to dest; EAX = dest + n (dest when n <= 0, the signed test `jle`). Cases: disjoint ranges, dest inside the source range, dest below the source range,
// n == 0, last < first (small and huge signed distance). The two unused stack dwords are random. The whole arena is compared afterwards.
#include "lab.h"
#include "../../src/engine/FUN_005d6810.cpp"

LAB_TEST(0x005D6810, 29, FUN_005d6810) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005D6810;
    alignas(16) uint8_t arena[0x300];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    const uint32_t base = (uint32_t)(uintptr_t)arena;
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint32_t first, last, dest;
        switch (c.rng.below(7)) {
            case 0:
                first = base + c.rng.below(0x80); last = first + 1 + c.rng.below(0x70); dest = base + 0x100 + c.rng.below(0x80); break;
            case 1:
                first = base + 0x40 + c.rng.below(0x40); last = first + 2 + c.rng.below(0x60); dest = first + 1 + c.rng.below(8); break;
            case 2:
                first = base + 0x80 + c.rng.below(0x40); last = first + 2 + c.rng.below(0x60); dest = first - 1 - c.rng.below(8); break;
            case 3:
                first = base + c.rng.below(0x100); last = first; dest = base + c.rng.below(0x200); break;
            case 4:
                first = base + 0x20 + c.rng.below(0x100); last = first - 1 - c.rng.below(8); dest = base + c.rng.below(0x200); break;
            case 5:
                first = c.rng.u32(); last = first - 1 - (c.rng.u32() & 0x7FFFFFFFu); dest = c.rng.u32(); break;
            default:
                first = base + c.rng.below(0x100); last = first + 1; dest = base + c.rng.below(0x200); break;
        }
        const uint32_t u1 = c.rng.u32(), u2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(first, last, dest, u1, u2); }, [&] { return h2::impl::FUN_005d6810(first, last, dest, u1, u2); });
    }
}
