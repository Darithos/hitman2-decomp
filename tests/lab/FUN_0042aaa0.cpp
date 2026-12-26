// Differential test: FUN_0042aaa0 (0x0042AAA0) against the original code. __thiscall, one stack argument (RET 4); zeroes this+0..0xB and stores the argument at this+0xC; EAX = this (all of EAX).
#include "lab.h"
#include "../../src/engine/FUN_0042aaa0.cpp"

LAB_TEST(0x0042AAA0, 22, FUN_0042aaa0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042AAA0;
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0042aaa0(self, nullptr, a); });
    }
}
