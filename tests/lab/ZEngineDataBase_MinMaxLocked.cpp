// Differential test: ZEngineDataBase::MinMaxLocked (0x0041CDC0) against the original code.
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_MinMaxLocked.cpp"

LAB_TEST(0x0041CDC0, 12, ZEngineDataBase_MinMaxLocked) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041CDC0;
    static const uint32_t edge[] = {0, 1, 2, 0xFFFFFFFF, 0x80000000, 0x7FFFFFFF, 0x80000001, 0x100};
    lab::Twin<0xBC0> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        if (c.rng.coin()) t.set32(0xBB3, edge[c.rng.below(8)]);
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const bool m = h2::impl::ZEngineDataBase_MinMaxLocked(t.b, nullptr);
        c.eq32(o & 0xFF, m ? 1u : 0u, "return (AL)");                // only AL is defined for a bool
        c.same(t, "post-state");
    }
}
