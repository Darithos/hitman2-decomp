// Differential test: FUN_005f1cd0 (0x005F1CD0, `mov al,1 ; ret 4`) against the original code. Only AL is written: EAX = (entry EAX & 0xFFFFFF00) | 1, so the original is called through
// lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits are compared. One stack argument (popped, never read), ECX never read.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005f1cd0.cpp"

LAB_TEST(0x005F1CD0, 5, FUN_005f1cd0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005F1CD0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        const uint32_t a = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005f1cd0(self, k, a); });
    }
}
