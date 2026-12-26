// Differential test: FUN_005c1a40 (0x005C1A40, `mov eax,ecx ; [eax]=0 ; [eax+4]=0 ; ret`) against the original code. __thiscall, no argument, EAX = this (compared in full), two dwords zeroed.
#include "lab.h"
#include "../../src/engine/FUN_005c1a40.cpp"

LAB_TEST(0x005C1A40, 16, FUN_005c1a40) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005C1A40;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005c1a40(self, nullptr); });
    }
}
