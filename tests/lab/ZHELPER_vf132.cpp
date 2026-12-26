// Differential test: ZHELPER_vf132 (0x00441DB0) against the original code.
#include "lab.h"
#include "../../src/engine/ZHELPER_vf132.cpp"

LAB_TEST(0x00441DB0, 29, ZHELPER_vf132) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                // EAX = the new flags dword
    const Fn original = (Fn)0x00441DB0;
    static const uint32_t argEdge[] = {0, 1, 0x100, 0x80000000, 0xFFFFFFFF, 0x01000000};
    lab::Twin<0x20> t;
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        const uint32_t arg = c.rng.coin() ? argEdge[c.rng.below(6)] : c.rng.u32();
        const uint32_t ro = lab::Orig(c, [&] { return original(t.a, arg); });
        const uint32_t rm = h2::impl::ZHELPER_vf132(t.b, nullptr, arg);
        c.eq32(ro, rm, "returns the new flags dword in EAX");
        c.same(t, "post-state");
    }
}
