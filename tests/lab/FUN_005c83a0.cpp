// Differential test: FUN_005c83a0 (0x005C83A0, `mov eax,ecx ; [eax]=1.0f ; ret`) against the original code. __thiscall, no argument, EAX = this (compared in full), the first dword set to 0x3F800000.
#include "lab.h"
#include "../../src/engine/FUN_005c83a0.cpp"

LAB_TEST(0x005C83A0, 9, FUN_005c83a0) {
    typedef void*(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005C83A0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005c83a0(self, nullptr); });
    }
}
