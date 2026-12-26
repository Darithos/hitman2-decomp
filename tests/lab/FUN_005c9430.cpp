// Differential test: FUN_005c9430 (0x005C9430, `[this] = 0x0065F680 ; ret`) against the original code. __thiscall, no argument, plain RET; EAX is never written, so the original is called through
// lab::EaxThunk with a random entry EAX (also passed as `entryEax`) and all 32 bits of EAX are compared; the vtable dword is stored.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005c9430.cpp"

LAB_TEST(0x005C9430, 7, FUN_005c9430) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005C9430);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005c9430(self, k); });
    }
}
