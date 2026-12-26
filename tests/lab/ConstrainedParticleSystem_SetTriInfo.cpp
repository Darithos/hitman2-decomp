// Differential test: ConstrainedParticleSystem::SetTriInfo (0x004D8ED0) against the original code. EAX (= the first stack argument, `count`) is compared in full.
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_SetTriInfo.cpp"

LAB_TEST(0x004D8ED0, 17, ConstrainedParticleSystem_SetTriInfo) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004D8ED0;
    lab::Twin<0x60> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        const uint32_t x = c.rng.u32(), y = c.rng.u32();
        const uint32_t ro = lab::Orig(c, [&] { return original(t.a, x, y); });
        const uint32_t rm = h2::impl::ConstrainedParticleSystem_SetTriInfo(t.b, nullptr, x, y);
        c.eq32(ro, rm, "EAX (count)");
        c.same(t, "post-state");
    }
}
