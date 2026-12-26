// Differential test: FUN_00472250 (0x00472250, __thiscall, one stack argument, RET 4) against the original code: [this+0] = 0, [this+4] = a1, EAX = this. EAX is compared in full,
// the object after the call.
#include "lab.h"
#include "../../src/engine/FUN_00472250.cpp"

LAB_TEST(0x00472250, 18, FUN_00472250) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00472250;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_00472250(self, nullptr, a1); });
    }
}
