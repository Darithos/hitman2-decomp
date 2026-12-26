// Differential test: ZSHOTOBJ_vf128 (0x00486500) against the original code.
#include "lab.h"
#include "../../src/engine/ZSHOTOBJ_vf128.cpp"

LAB_TEST(0x00486500, 74, ZSHOTOBJ_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // EAX = the dword read from o->+0x2C
    const Fn original = (Fn)0x00486500;
    alignas(16) uint8_t self[0x60], owner[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        uint8_t* o = owner;
        switch (c.rng.below(5)) {                                  // owner overlapping this object: the owner's fields are read after the resets
            case 0: o = self; break;
            case 1: o = self + 0x10; break;
            default: break;
        }
        lab::putp(self, 0x08, o);
        lab::Both(c, sc, 0, [&] { return original(self); }, [&] { return h2::impl::ZSHOTOBJ_vf128(self, nullptr); });
    }
}
