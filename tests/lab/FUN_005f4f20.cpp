// Differential test: FUN_005f4f20 (0x005F4F20) against the original code (__thiscall, no argument, plain RET): `mov eax,[ecx+0xa274] ; ret`. EAX = the whole dword, compared in all 32 bits;
// nothing may be written.
#include "lab.h"
#include "../../src/engine/FUN_005f4f20.cpp"

LAB_TEST(0x005F4F20, 7, FUN_005f4f20) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F4F20;
    static uint8_t self[0xA290];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005f4f20(self, nullptr); });
    }
}
