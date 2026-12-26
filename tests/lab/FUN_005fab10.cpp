// Differential test: FUN_005fab10 (0x005FAB10) against the original code: __thiscall, no stack argument. Copies two dwords, clears several fields and zeroes a counted array whose bound
// [this+0x2B] is re-read each pass (the zero stores reach the counter itself after ~5 passes). EAX = the end pointer of the loop (loop ran) or the counter value read (loop skipped).
// The counter is driven through: negative, 0, 1..9, large positive (original loop self-terminates), random.
#include "lab.h"
#include "../../src/engine/FUN_005fab10.cpp"

LAB_TEST(0x005FAB10, 77, FUN_005fab10) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005FAB10;
    alignas(16) static uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t n;
        switch (c.rng.below(6)) {
            case 0: n = 0; break;
            case 1: n = 1 + c.rng.below(9); break;
            case 2: n = 0x7FFFFFFFu; break;
            case 3: n = 0x80000000u | c.rng.u32(); break;
            case 4: n = 0xFFFFFFFFu; break;
            default: n = c.rng.u32() & 0x7FFFFFFFu; break;
        }
        lab::put32(self, 0x2B, n);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005fab10(self, nullptr); });
    }
}
