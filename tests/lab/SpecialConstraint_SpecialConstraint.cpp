// Differential test: SpecialConstraint_SpecialConstraint (0x004DF140, __thiscall, no argument, plain RET) against the original code. EAX = this (compared in full); three dwords written.
#include "lab.h"
#include "../../src/engine/SpecialConstraint_SpecialConstraint.cpp"

LAB_TEST(0x004DF140, 23, SpecialConstraint_SpecialConstraint) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004DF140;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::SpecialConstraint_SpecialConstraint(self, nullptr); });
    }
}
