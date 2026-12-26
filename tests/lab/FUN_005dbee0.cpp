// Differential test: FUN_005dbee0 (0x005DBEE0, __thiscall, five stack arguments, RET 0x14) against the original code. Four dwords at +0/+4/+8/+0xC and the LOW WORD of a5 at +0x10 are stored
// (the high word of a5 is random and must not matter); bytes beyond +0x11 stay as they were; EAX = this.
#include "lab.h"
#include "../../src/engine/FUN_005dbee0.cpp"

LAB_TEST(0x005DBEE0, 41, FUN_005dbee0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005DBEE0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32(), a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::FUN_005dbee0(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
