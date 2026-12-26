// Differential test: FUN_00520840 (0x00520840, PushControlMode, RET 4) against the original code. Random object with random mode stack at +0x11F0..+0x1200; the argument is random; EAX = the
// argument is compared in full and the 5 stack dwords through the post-state of the block.
#include "lab.h"
#include "../../src/engine/FUN_00520840.cpp"

LAB_TEST(0x00520840, 41, FUN_00520840) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00520840;
    alignas(16) uint8_t self[0x1300];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t mode = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, mode); }, [&] { return h2::impl::FUN_00520840(self, nullptr, mode); });
    }
}
