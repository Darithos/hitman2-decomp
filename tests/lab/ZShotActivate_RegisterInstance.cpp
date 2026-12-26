// Differential test: ZShotActivate::RegisterInstance (0x004B7900) against the original code. Global fixtures: 0x006A8348 and 0x006A834C (written when the argument is 0; random start
// values so a missing store shows up). EAX = 0.
#include "lab.h"
#include "../../src/engine/ZShotActivate_RegisterInstance.cpp"

LAB_TEST(0x004B7900, 23, ZShotActivate_RegisterInstance) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x004B7900;
    lab::Scene sc;
    sc.global(0x006A8348, 8);
    for (int i = 0; i < 3000; ++i) {
        sc.randomizeGlobals(c.rng);
        const uint32_t a = (c.rng.below(3) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a); }, [&] { return h2::impl::ZShotActivate_RegisterInstance(nullptr, nullptr, a); });
    }
}
