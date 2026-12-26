// Differential test: FUN_005529c0 (0x005529C0, `mov [ecx],0 ; ret`) against the original code. The function never writes EAX: the original is entered through lab::EaxThunk with a random K
// and must hand K back; the reimplementation gets the same K as `entryEax`. The cleared dword is compared in the post-state.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005529c0.cpp"

LAB_TEST(0x005529C0, 7, FUN_005529c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005529C0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005529c0(self, k); });
    }
}
