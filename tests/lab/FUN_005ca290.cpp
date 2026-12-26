// Differential test: FUN_005ca290 (0x005CA290) against the original code (__thiscall, one stack argument, RET 4): EAX = the (unaligned) dword at [a+0x80] + [this+0xC]. `a` holds a pointer to a
// data block at +0x80, `this` an offset at +0xC; the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005ca290.cpp"

LAB_TEST(0x005CA290, 19, FUN_005ca290) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005CA290;
    alignas(16) uint8_t self[0x20], arg[0x100], data[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arg, sizeof arg);
    sc.add(data, sizeof data);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arg, sizeof arg);
        lab::fill(c.rng, data, sizeof data);
        lab::putp(arg, 0x80, data + c.rng.below(0x100));
        lab::put32(self, 0xC, c.rng.below(0x80));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_005ca290(self, nullptr, arg); });
    }
}
