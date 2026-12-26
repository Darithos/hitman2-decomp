// Differential test: FUN_005e6e30 (0x005E6E30) against the original code (__thiscall, one argument `base`, RET 4): EAX = the dword at base + [this] (32-bit address arithmetic). The offset has random
// high bits and the base is shifted to cancel them (the effective address stays inside the mock block). Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005e6e30.cpp"

LAB_TEST(0x005E6E30, 12, FUN_005e6e30) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005E6E30;
    alignas(16) uint8_t self[0x20], data[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(data, sizeof data);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, data, sizeof data);
        const uint32_t lo = c.rng.below(0xFC);
        const uint32_t hi = (c.rng.below(3) == 0) ? 0u : c.rng.u32() & 0xFFFFFF00u;
        lab::put32(self, 0, hi | lo);
        const void* base = (const void*)(uintptr_t)((uint32_t)(uintptr_t)data - hi);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, base); }, [&] { return h2::impl::FUN_005e6e30(self, nullptr, base); });
    }
}
