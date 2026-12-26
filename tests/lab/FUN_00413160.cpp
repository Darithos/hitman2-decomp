// Differential test: FUN_00413160 (0x00413160) against the original (__thiscall, RET 8): a1 == 1 -> *out = this[0xBE], EAX = that dword; else *out = 0 and EAX is NEVER written
// (the caller's EAX: the original is entered through lab::EaxThunk with a random K and the reimplementation gets the same K as `entryEax`). One case in four lets `out` ALIAS
// this+0xBE (the original reads before it stores).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00413160.cpp"

LAB_TEST(0x00413160, 35, FUN_00413160) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    lab::EaxThunk th(0x00413160);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t outb[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outb, sizeof outb);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outb, sizeof outb);
        const uint32_t a1 = (c.rng.below(3) == 0) ? c.rng.u32() : (c.rng.coin() ? 1u : c.rng.below(4));
        void* out = (c.rng.below(4) == 0) ? (void*)(self + 0xBE) : (void*)(outb + 3);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, out); }, [&] { return h2::impl::FUN_00413160(self, k, a1, out); });
    }
}
