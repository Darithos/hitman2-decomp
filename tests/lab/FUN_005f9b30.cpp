// Differential test: FUN_005f9b30 (0x005F9B30) against the original code (__thiscall, one stack argument, RET 4; EAX = [this+0x8031] + offset, or 0 when either is 0). Both zero tests are driven
// explicitly; the unaligned dword at +0x8031 is random otherwise. No calls, no writes.
#include "lab.h"
#include "../../src/engine/FUN_005f9b30.cpp"

LAB_TEST(0x005F9B30, 31, FUN_005f9b30) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F9B30;
    static uint8_t self[0x8040];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self + 0x8000, 0x40);
        if (c.rng.below(4) == 0) lab::put32(self, 0x8031, 0);
        uint32_t off = c.rng.u32();
        switch (c.rng.below(4)) {
            case 0: off = 0; break;
            case 1: off = c.rng.below(16); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, off); }, [&] { return h2::impl::FUN_005f9b30(self, nullptr, off); });
    }
}
