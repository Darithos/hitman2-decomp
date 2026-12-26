// Differential test: FUN_005ca3c0 (0x005CA3C0) against the original code (__thiscall, one stack argument, RET 4): n = [a+0x4C]; n == 0 -> 0, else [this+0x24] + n - 1.
// n is driven through 0 (about 1 in 3), 1, 0xFFFFFFFF and random; the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005ca3c0.cpp"

LAB_TEST(0x005CA3C0, 24, FUN_005ca3c0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CA3C0;
    alignas(16) uint8_t self[0x40], arg[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        switch (c.rng.below(5)) {
            case 0: case 1: lab::put32(arg, 0x4C, 0u); break;
            case 2: lab::put32(arg, 0x4C, 1u); break;
            case 3: lab::put32(arg, 0x4C, 0xFFFFFFFFu); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005ca3c0(self, nullptr, arg); });
    }
}
