// Differential test: FUN_005eb1e0 (0x005EB1E0) against the original code (__thiscall, one argument, RET 4): 0 when this->0x4B70 is zero, else the dword at this + 0x4B64 + a1*4 (unchecked index).
// The block is random; the count is zero about a third of the time; the index covers negative values, the count field itself (a1 = 3) and a spread of positive ones. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005eb1e0.cpp"

LAB_TEST(0x005EB1E0, 29, FUN_005eb1e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005EB1E0;
    alignas(16) static uint8_t self[0x4E00];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) lab::put32(self, 0x4B70, 0u);
        const uint32_t a1 = (uint32_t)((int)c.rng.below(140) - 20);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005eb1e0(self, nullptr, a1); });
    }
}
