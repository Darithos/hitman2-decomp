// Differential test: FUN_004c4330 (0x004C4330), true register convention (ECX = a, EDX = b, stack n, RET 4): XOR-swap of n bytes (n/4 dwords, then n%4 bytes). EAX = a + n (full EAX).
// One arena block holds both buffers so that the interesting aliasing cases happen: distinct, identical (a == b), and overlapping at small odd/even distances in both directions; n covers
// 0..63 (every n%4, n/4 == 0 and > 0) with a few larger values. The original is called as __fastcall (ECX, EDX, then the stack argument popped by the callee with RET 4), the very shape of its
// register convention, and so is our version. Post-state of the arena is compared byte for byte.
#include "lab.h"
#include "../../src/engine/FUN_004c4330.cpp"

LAB_TEST(0x004C4330, 97, FUN_004c4330) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x004C4330;
    alignas(16) uint8_t arena[0x200];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint32_t n = (c.rng.below(8) == 0) ? c.rng.below(130) : c.rng.below(20);
        uint32_t oa = c.rng.below(0x40), ob;
        switch (c.rng.below(4)) {
            case 0: ob = oa; break;                                              // identical buffers
            case 1: ob = oa + 1 + c.rng.below(9); break;                         // b after a, overlapping
            case 2: ob = (oa >= 9) ? oa - 1 - c.rng.below(9) : oa + 100; break; // b before a, overlapping
            default: ob = 0x100 + c.rng.below(0x40); break;                      // distinct
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(arena + oa, arena + ob, n); }, [&] { return h2::impl::FUN_004c4330(arena + oa, arena + ob, n); });
    }
}
