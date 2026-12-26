// Differential test: ZLNKOBJ_vf152 (0x0047E2D0) against the original code.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf152.cpp"

LAB_TEST(0x0047E2D0, 23, ZLNKOBJ_vf152) {
    typedef float(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0047E2D0;
    lab::Twin<16> out;
    for (int i = 0; i < 3000; ++i) {
        out.fill(c.rng);
        const float o = lab::Orig(c, [&] { return original(nullptr, out.a); });
        const float m = h2::impl::ZLNKOBJ_vf152(nullptr, nullptr, out.b);
        c.eqF(o, m, "return");
        c.same(out, "out");
    }
}
