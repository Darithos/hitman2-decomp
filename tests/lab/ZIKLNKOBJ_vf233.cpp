// Differential test: ZIKLNKOBJ_vf233 (0x00470530) against the original code.
#include "lab.h"
#include "../../src/engine/ZIKLNKOBJ_vf233.cpp"

LAB_TEST(0x00470530, 52, ZIKLNKOBJ_vf233) {
    typedef uint32_t(__stdcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t);                 // `this` is not used: no ECX needed
    const Fn original = (Fn)0x00470530;
    for (int i = 0; i < 6000; ++i) {
        uint32_t a[4] = {0x00472230u, 0, 0, 0};
        switch (c.rng.below(8)) {
            case 0: a[0] = 0; break;                               // a1 == 0 (the dead branch in the original)
            case 1: a[0] = c.rng.u32(); break;
            case 2: a[1] = c.rng.u32(); break;
            case 3: a[2] = c.rng.u32(); break;
            case 4: a[3] = c.rng.u32(); break;
            case 5: a[0] = 0x00472231u; break;
            default: break;                                        // the all-matching case
        }
        const uint32_t o = lab::Orig(c, [&] { return original(a[0], a[1], a[2], a[3]); });
        const uint32_t m = h2::impl::ZIKLNKOBJ_vf233(nullptr, nullptr, a[0], a[1], a[2], a[3]);
        c.eq32(o, m, "return");
    }
}
