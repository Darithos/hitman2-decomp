// Differential test: FUN_005df520 (0x005DF520, __thiscall, no argument) against the original code: [this] = 0x00661210, global 0x006C6EA4 = this, EAX = this. The global is declared (output:
// compared after the call, randomised before). Two different `this` objects, so the stored pointer and EAX must follow the argument.
#include "lab.h"
#include "../../src/engine/FUN_005df520.cpp"

LAB_TEST(0x005DF520, 14, FUN_005df520) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005DF520;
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005df520(self, nullptr); });
    }
}
