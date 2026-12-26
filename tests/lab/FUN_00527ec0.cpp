// Differential test: FUN_00527ec0 (0x00527EC0, constructor of ZHitmanBaseAction, thiscall RET 4): this->[4] = owner, this->[0] = vtable 0x00659600; EAX = this (full EAX).
#include "lab.h"
#include "../../src/engine/FUN_00527ec0.cpp"

LAB_TEST(0x00527EC0, 18, FUN_00527ec0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00527EC0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t owner = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, owner); }, [&] { return h2::impl::FUN_00527ec0(self, nullptr, owner); });
    }
}
