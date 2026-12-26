// Differential test: FUN_005df550 (0x005DF550, __thiscall, no argument, plain RET) against the original code. It stores the vtable 0x00661210 at [this] and clears the global 0x006C6EA4
// (declared as a scene global: random before each run, compared afterwards). EAX is never written, so the original is called through lab::EaxThunk with a random entry EAX (also passed as
// `entryEax`) and all 32 bits are compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005df550.cpp"

LAB_TEST(0x005DF550, 17, FUN_005df550) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005DF550);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    sc.global(0x006C6EA4, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        sc.randomizeGlobals(c.rng);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005df550(self, k); });
    }
}
