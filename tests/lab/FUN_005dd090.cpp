// Differential test: FUN_005dd090 (0x005DD090, __thiscall, one stack argument, RET 4): EAX = [this] + ([this+8] - n)*8 - 8 (32-bit wrap-around), nothing is read through the result and nothing written.
// Random base / count / n (including n > count and n = 0 for the wrap-around), the full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_005dd090.cpp"

LAB_TEST(0x005DD090, 18, FUN_005dd090) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005DD090;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t count = c.rng.below(4) == 0 ? c.rng.u32() : c.rng.below(10);
        lab::put32(self, 8, count);
        uint32_t n;
        switch (c.rng.below(4)) {
            case 0: n = count; break;
            case 1: n = 0; break;
            case 2: n = c.rng.below(12); break;
            default: n = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, n); }, [&] { return h2::impl::FUN_005dd090(self, nullptr, n); });
    }
}
