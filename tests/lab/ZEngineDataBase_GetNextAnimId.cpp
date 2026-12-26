// Differential test: ZEngineDataBase::GetNextAnimId (0x00424350) against the original code.
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_GetNextAnimId.cpp"

LAB_TEST(0x00424350, 16, ZEngineDataBase_GetNextAnimId) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00424350;
    static const uint32_t edge[] = {0, 1, 0xFFFFFFFF, 0x7FFFFFFF, 0x80000000};
    lab::Twin<0x5D40> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        if (c.rng.coin()) t.set32(0x5D27, edge[c.rng.below(5)]);
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const uint32_t m = h2::impl::ZEngineDataBase_GetNextAnimId(t.b, nullptr);
        c.eq32(o, m, "return");
        c.same(t, "post-state");
    }
}
