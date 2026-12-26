// Differential test: FUN_005e6e20 (0x005E6E20) against the original code (__thiscall, one argument `base`, RET 4): EAX = ([this] & 0xFFFF0000) | (uint16)[base + [this]] (`mov ax,..` keeps the
// high word of the offset). The offset is a random small value (so the read stays inside the mock block) with random high bits that are cancelled by wrap-around: the address is
// base + off in 32-bit arithmetic, so the test uses a base that is moved by -(off & 0xFFFF0000) to keep the effective address inside the block. Full EAX compared.
#include "lab.h"
#include "../../src/engine/FUN_005e6e20.cpp"

LAB_TEST(0x005E6E20, 13, FUN_005e6e20) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);
    const Fn original = (Fn)0x005E6E20;
    alignas(16) uint8_t self[0x20], data[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(data, sizeof data);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, data, sizeof data);
        const uint32_t lo = c.rng.below(0xFE);
        const uint32_t hi = (c.rng.below(3) == 0) ? 0u : (c.rng.u32() & 0xFFFF0000u);
        const uint32_t off = hi | lo;
        lab::put32(self, 0, off);
        const void* base = (const void*)(uintptr_t)((uint32_t)(uintptr_t)data - hi);     // base + off == data + lo
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, base); }, [&] { return h2::impl::FUN_005e6e20(self, nullptr, base); });
    }
}
