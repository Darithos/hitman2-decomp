// Differential test: FUN_005fa2d0 (0x005FA2D0) against the original code: __thiscall, one stack argument (RET 4); stores the argument, clears flags, sets the vtable and zeroes 0x100A dwords at this+0x6B
// with `rep stosd`. The 16 KiB body is random once, the header is re-randomised per case; the whole block is compared in the post-state. EAX = this.
#include "lab.h"
#include "../../src/engine/FUN_005fa2d0.cpp"

LAB_TEST(0x005FA2D0, 92, FUN_005fa2d0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005FA2D0;
    alignas(16) static uint8_t self[0x4100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    lab::fill(c.rng, self, sizeof self);
    for (int i = 0; i < 2000; ++i) {
        lab::fill(c.rng, self, 0x90);
        if ((i & 63) == 0) lab::fill(c.rng, self + 0x90, sizeof self - 0x90);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005fa2d0(self, nullptr, a1); });
    }
}
