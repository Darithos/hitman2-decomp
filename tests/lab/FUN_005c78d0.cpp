// Differential test: FUN_005c78d0 (0x005C78D0, `[this+0x1D] = value ; return value`) against the original code. __thiscall, one stack argument (RET 4); the dword at the odd offset 0x1D is written; EAX = value in full.
#include "lab.h"
#include "../../src/engine/FUN_005c78d0.cpp"

LAB_TEST(0x005C78D0, 10, FUN_005c78d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005C78D0;
    alignas(16) uint8_t self[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005c78d0(self, nullptr, v); });
    }
}
