// Differential test: FUN_00528820 (0x00528820, base constructor of the control helpers, thiscall RET 4): six dword stores (+8, +0xC, +0x10 cleared, vtable, owner, 1.0f), EAX = this (full EAX).
#include "lab.h"
#include "../../src/engine/FUN_00528820.cpp"

LAB_TEST(0x00528820, 36, FUN_00528820) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00528820;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t owner = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, owner); }, [&] { return h2::impl::FUN_00528820(self, nullptr, owner); });
    }
}
