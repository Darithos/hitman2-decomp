// Differential test: FUN_005f97b0 (0x005F97B0, `mov [ecx],0x66219C ; ret`) against the original code (__thiscall, no argument, plain RET). EAX is never written: the original is entered through
// lab::EaxThunk with a random EAX that is also passed as `entryEax`; all 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f97b0.cpp"

LAB_TEST(0x005F97B0, 7, FUN_005f97b0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005F97B0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f97b0(self, k); });
    }
}
