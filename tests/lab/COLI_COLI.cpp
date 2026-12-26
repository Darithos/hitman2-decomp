// Differential test: COLI_COLI (0x005C5CC0, COLI::COLI()) against the original code (__thiscall, no argument, plain RET). Three stores (+0x34 float 1.0, +0x44 dword 0, +0x6C byte 1) into a
// randomly filled object; EAX = this is compared in full, and the object after the call (the byte at +0x6C must not touch +0x6D..) is compared by the Scene.
#include "lab.h"
#include "../../src/engine/COLI_COLI.cpp"

LAB_TEST(0x005C5CC0, 21, COLI_COLI) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005C5CC0;
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::COLI_COLI(self, nullptr); });
    }
}
