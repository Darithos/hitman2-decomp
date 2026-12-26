// Differential test: FUN_005f3b50 (0x005F3B50) against the original code: `mov eax,0x006CD270 ; ret` -- returns the ADDRESS of a global (no access, nothing to declare). EAX compared in full.
#include "lab.h"
#include "../../src/engine/FUN_005f3b50.cpp"

LAB_TEST(0x005F3B50, 6, FUN_005f3b50) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F3B50;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f3b50(self, nullptr); });
    }
}
