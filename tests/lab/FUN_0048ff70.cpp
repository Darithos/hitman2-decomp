// Differential test: FUN_0048ff70 (0x0048FF70) against the original code: `mov eax,0x006885CC ; ret` (returns the ADDRESS of a global; nothing is read or written).
#include "lab.h"
#include "../../src/engine/FUN_0048ff70.cpp"

LAB_TEST(0x0048FF70, 6, FUN_0048ff70) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0048FF70;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0048ff70(self, nullptr); });
    }
}
