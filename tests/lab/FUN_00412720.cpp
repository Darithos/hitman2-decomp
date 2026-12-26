// Differential test: FUN_00412720 (0x00412720) against the original: `lea eax,[ecx+0x16] ; ret` (a __thiscall getter, plain RET). EAX = this + 0x16 is compared in full;
// the object is random and must be untouched.
#include "lab.h"
#include "../../src/engine/FUN_00412720.cpp"

LAB_TEST(0x00412720, 4, FUN_00412720) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00412720;
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00412720(self, nullptr); });
    }
}
