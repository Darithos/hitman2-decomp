// Differential test: ZItem_vf173 (0x00474340) against the original code.
#include "lab.h"
#include "../../src/items/ZItem_vf173.cpp"

LAB_TEST(0x00474340, 13, ZItem_vf173) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00474340;
    alignas(16) uint8_t obj[0x80];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t v = c.rng.u32();
        sc.save();
        const uint32_t o = lab::Orig(c, [&] { return original(obj, v); });
        sc.keepOrig();
        const uint32_t m = h2::impl::ZItem_vf173(obj, nullptr, v);
        c.eq32(o, m, "return (previous value)");
        sc.compare(c, "post-state");
    }
}
