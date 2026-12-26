// Differential test: ZCHAROBJ_vf148 (0x004BB040) against the original code. Dword setter at this+0x120; EAX (= the argument, full 32 bits) and the whole object
// (neighbouring bytes must stay untouched: the field is unaligned) are compared.
#include "lab.h"
#include "../../src/engine/ZCHAROBJ_vf148.cpp"

LAB_TEST(0x004BB040, 13, ZCHAROBJ_vf148) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004BB040;
    alignas(16) uint8_t self[0x160];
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZCHAROBJ_vf148(self, nullptr, v); });
    }
}
