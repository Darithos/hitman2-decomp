// Differential test: FUN_005eeb80 (0x005EEB80) against the original code: `if (a && (p=[this+0x4A04]) && [p+a]==1) al=1 else al=0` with the exact EAX bits of every path: a == 0 -> the
// caller's EAX (AL cleared), p == 0 -> 0, hit -> (p & ~0xFF)|1, miss -> p & ~0xFF. The original is called through lab::EaxThunk with a random entry EAX (also passed as
// `entryEax`) and all 32 bits are compared. The record block p points at is a Scene block; a is chosen so that [p+a] == 1 about a third of the time.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005eeb80.cpp"

LAB_TEST(0x005EEB80, 34, FUN_005eeb80) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005EEB80);
    const Fn original = th.as<Fn>();
    static alignas(16) uint8_t self[0x4A20];
    alignas(16) uint8_t rec[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self + 0x49F0, 0x30);
        lab::fill(c.rng, rec, sizeof rec);
        uint32_t a = 1 + c.rng.below(0xF0);
        const uint32_t sel = c.rng.below(8);
        if (sel == 0) a = 0;
        lab::putp(self, 0x4A04, rec);
        if (sel == 1) lab::put32(self, 0x4A04, 0);
        if (sel >= 2 && sel <= 4) lab::put32(rec, a, 1);                   // hit
        if (sel == 5) lab::put32(rec, a, 0);
        if (sel == 6) lab::put32(rec, a, 2);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005eeb80(self, k, a); });
    }
}
