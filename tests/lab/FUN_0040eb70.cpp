// Differential test: FUN_0040eb70 (0x0040EB70) against the original code: `mov eax,1 ; ret` (a __thiscall method that ignores `this`). The full EAX (exactly 1) is compared and the object stays untouched.
#include "lab.h"
#include "../../src/engine/FUN_0040eb70.cpp"

LAB_TEST(0x0040EB70, 6, FUN_0040eb70) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0040EB70;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0040eb70(self, nullptr); });
    }
}
