// Differential test: ZEngineDataBase::ResourcesDisabled (0x004246B0) against the original code.
#include "lab.h"
#include "../../src/engine/ZEngineDataBase_ResourcesDisabled.cpp"

LAB_TEST(0x004246B0, 12, ZEngineDataBase_ResourcesDisabled) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004246B0;
    static const uint32_t edge[] = {0, 1, 0xFFFFFFFF, 0x80000000, 0x100, 0x01000000};
    lab::Twin<0x5D30> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        if (c.rng.coin()) t.set32(0x5D23, edge[c.rng.below(6)]);
        const uint32_t o = lab::Orig(c, [&] { return original(t.a); });
        const bool m = h2::impl::ZEngineDataBase_ResourcesDisabled(t.b, nullptr);
        c.eq32(o & 0xFF, m ? 1u : 0u, "return (AL)");                // only AL is defined for a bool
        c.same(t, "post-state");
    }
}
