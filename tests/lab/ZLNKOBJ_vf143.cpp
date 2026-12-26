// Differential test: ZLNKOBJ_vf143 (0x0047D530) against the original code.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf143.cpp"

LAB_TEST(0x0047D530, 31, ZLNKOBJ_vf143) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0047D530;
    alignas(16) uint8_t obj[0x80], target[0x270];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(target, sizeof target);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, target, sizeof target);
        lab::putp(obj, 0x6C, target);
        const uint32_t v = c.rng.below(3) == 0 ? lab::get32(target, 0x252) : c.rng.u32();      // sometimes the value that is already there
        sc.save();
        const uint32_t o = lab::Orig(c, [&] { return original(obj, v); });
        sc.keepOrig();
        const uint32_t m = h2::impl::ZLNKOBJ_vf143(obj, nullptr, v);
        c.eq32(o, m, "return (previous value)");
        sc.compare(c, "post-state");
    }
}
