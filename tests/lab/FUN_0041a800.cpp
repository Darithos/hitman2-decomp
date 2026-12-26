// Differential test: FUN_0041a800 (0x0041A800) against the original code: `inc dword ptr [ecx+0x49] ; ret`. EAX is never written: the original returns the caller's EAX, supplied
// through lab::EaxThunk (random per case); the full 32 bits are compared. The counter takes the wrap-around boundary values as well.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0041a800.cpp"

LAB_TEST(0x0041A800, 4, FUN_0041a800) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0041A800);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if ((i & 7) == 0) lab::put32(self, 0x49, 0xFFFFFFFFu);
        if ((i & 7) == 1) lab::put32(self, 0x49, 0x7FFFFFFFu);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0041a800(self, k); });
    }
}
