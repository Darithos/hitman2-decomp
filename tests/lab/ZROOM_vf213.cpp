// Differential test: ZROOM_vf213 (0x0044F0E0) against the original code.
#include "lab.h"
#include "../../src/engine/ZROOM_vf213.cpp"

LAB_TEST(0x0044F0E0, 27, ZROOM_vf213) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);   // EAX = the new flags, compared in full
    const Fn original = (Fn)0x0044F0E0;
    alignas(16) uint8_t obj[0xC0];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t set = c.rng.u32(), clear = c.rng.below(5) == 0 ? set : c.rng.u32();      // overlapping masks: set wins
        sc.save();
        const uint32_t eo = lab::Orig(c, [&] { return original(obj, set, clear); });
        sc.keepOrig();
        const uint32_t em = h2::impl::ZROOM_vf213(obj, nullptr, set, clear);
        c.eq32(eo, em, "return (EAX = new flags)");
        sc.compare(c, "post-state");
    }
}
