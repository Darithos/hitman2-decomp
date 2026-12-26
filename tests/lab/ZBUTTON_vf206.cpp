// Differential test: ZBUTTON_vf206 (0x004BEDB0) against the original code. Dword setter at this+0xA4; EAX (= the argument, full 32 bits) and the whole object
// (neighbouring bytes must stay untouched: the field is unaligned) are compared.
#include "lab.h"
#include "../../src/ui/ZBUTTON_vf206.cpp"

LAB_TEST(0x004BEDB0, 13, ZBUTTON_vf206) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BEDB0;
    alignas(16) uint8_t self[0xE0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t v;
        switch (c.rng.below(4)) {                                   // random / zero / all ones / float special
            case 0: v = c.rng.u32(); break;
            case 1: v = 0u; break;
            case 2: v = 0xFFFFFFFFu; break;
            default: v = lab::specialF32(c.rng); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZBUTTON_vf206(self, nullptr, v); });
    }
}
