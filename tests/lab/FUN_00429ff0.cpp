// Differential test: FUN_00429ff0 (0x00429FF0) against the original code. __thiscall, no stack argument, plain RET; EAX = [this+0x29] + [this+0x21] + [this+0x19] (unaligned dwords, wrapping) in full.
#include "lab.h"
#include "../../src/engine/FUN_00429ff0.cpp"

LAB_TEST(0x00429FF0, 12, FUN_00429ff0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00429FF0;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        switch (c.rng.below(5)) {
            case 0: lab::put32(self, 0x19, 0xFFFFFFFFu); lab::put32(self, 0x21, 1); break;      // carry out
            case 1: lab::put32(self, 0x29, 0x80000000u); lab::put32(self, 0x21, 0x80000000u); break;
            case 2: lab::put32(self, 0x19, 0); lab::put32(self, 0x21, 0); lab::put32(self, 0x29, 0); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00429ff0(self, nullptr); });
    }
}
