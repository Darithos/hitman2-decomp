// Differential test: ZLNKOBJ_vf179 (0x0047C690) against the original code.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf179.cpp"

LAB_TEST(0x0047C690, 17, ZLNKOBJ_vf179) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);   // EAX = b (2nd stack argument)
    const Fn original = (Fn)0x0047C690;
    alignas(16) uint8_t obj[0x80];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        sc.save();
        const uint32_t ro = lab::Orig(c, [&] { return original(obj, a, b); });
        sc.keepOrig();
        const uint32_t rm = h2::impl::ZLNKOBJ_vf179(obj, nullptr, a, b);
        c.eq32(ro, rm, "returns b (EAX)");
        sc.compare(c, "post-state");
    }
}
