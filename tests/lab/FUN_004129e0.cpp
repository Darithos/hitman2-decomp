// Differential test: FUN_004129e0 (0x004129E0) against the original: `lea eax,[ecx+0x3A] ; ret` (a __thiscall getter, plain RET). EAX = this + 0x3A is compared in full;
// the object is random and must be untouched.
#include "lab.h"
#include "../../src/engine/FUN_004129e0.cpp"

LAB_TEST(0x004129E0, 4, FUN_004129e0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004129E0;
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_004129e0(self, nullptr); });
    }
}
