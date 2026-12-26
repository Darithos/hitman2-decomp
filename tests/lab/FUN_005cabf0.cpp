// Differential test: FUN_005cabf0 (0x005CABF0) against the original code (__thiscall, one stack argument, RET 4): [this+9] = a (unaligned dword store); EAX = a. The block after the store is
// compared (bytes around +9 must keep their neighbours), the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005cabf0.cpp"

LAB_TEST(0x005CABF0, 10, FUN_005cabf0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005CABF0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_005cabf0(self, nullptr, a); });
    }
}
