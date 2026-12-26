// Differential test: FUN_005f5cd0 (0x005F5CD0) against the original code (__thiscall, one stack argument, RET 4): EAX = [this+0x1205] + a1*4 (32-bit wrap-around, an unaligned dword read).
// Random values plus boundary arguments (0, 1, 0x40000000, 0x3FFFFFFF, 0xFFFFFFFF) so the wrap of `lea eax,[eax+ecx*4]` is driven; nothing may be written.
#include "lab.h"
#include "../../src/engine/FUN_005f5cd0.cpp"

LAB_TEST(0x005F5CD0, 16, FUN_005f5cd0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005F5CD0;
    alignas(16) uint8_t self[0x1220];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t edge[] = {0u, 1u, 0x40000000u, 0x3FFFFFFFu, 0xFFFFFFFFu, 0x80000000u};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a1 = c.rng.u32();
        if (c.rng.below(3) == 0) a1 = edge[c.rng.below(6)];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005f5cd0(self, nullptr, a1); });
    }
}
