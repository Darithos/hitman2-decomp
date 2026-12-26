// Differential test: FUN_005dd8b0 (0x005DD8B0, __thiscall, one stack argument, RET 4): [this+6] = arg (a raw, unaligned dword store: the float bits are NOT loaded through the FPU) ; EAX = arg (all of EAX).
// The argument is driven through float special patterns including signalling NaNs (a FLD/FST round trip would quiet them); neighbouring bytes must be untouched.
#include "lab.h"
#include "../../src/engine/FUN_005dd8b0.cpp"

LAB_TEST(0x005DD8B0, 10, FUN_005dd8b0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005DD8B0;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = lab::specialF32(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005dd8b0(self, nullptr, a); });
    }
}
