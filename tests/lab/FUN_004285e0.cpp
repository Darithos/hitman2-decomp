// Differential test: FUN_004285e0 (0x004285E0) against the original code. __thiscall, one stack argument (RET 4); EAX = a - [this+4] in full (not [this+4] - a). Includes wrap-around values.
#include "lab.h"
#include "../../src/engine/FUN_004285e0.cpp"

LAB_TEST(0x004285E0, 10, FUN_004285e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004285E0;
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a = c.rng.u32();
        switch (c.rng.below(6)) {
            case 0: a = 0; break;
            case 1: a = 0xFFFFFFFFu; break;
            case 2: a = lab::get32(self, 4); break;             // the difference is exactly 0
            case 3: a = lab::get32(self, 4) + 1u; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_004285e0(self, nullptr, a); });
    }
}
