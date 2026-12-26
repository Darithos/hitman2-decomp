// Differential test: FUN_00412fa0 (0x00412FA0) against the original: `lea eax,[ecx+0x42] ; ret` (a __thiscall getter, plain RET). EAX = this + 0x42 is compared in full;
// the object is random and must be untouched.
#include "lab.h"
#include "../../src/engine/FUN_00412fa0.cpp"

LAB_TEST(0x00412FA0, 4, FUN_00412fa0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00412FA0;
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00412fa0(self, nullptr); });
    }
}
