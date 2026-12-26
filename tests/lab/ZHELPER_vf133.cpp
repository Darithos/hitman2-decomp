// Differential test: ZHELPER_vf133 (0x00441D30) against the original code.
#include "lab.h"
#include "../../src/engine/ZHELPER_vf133.cpp"

LAB_TEST(0x00441D30, 33, ZHELPER_vf133) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                // EAX = the flags dword (unchanged, or as stored)
    const Fn original = (Fn)0x00441D30;
    static const uint32_t argEdge[] = {0, 1, 0x100, 0x80000000, 0xFFFFFFFF, 0x01000000};
    lab::Twin<0x20> t;
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        if (c.rng.coin()) t.set32(0x18, (lab::get32(t.a, 0x18) & ~0xAu) | (c.rng.coin() ? 0u : (c.rng.below(3) + 1) << 1 & 0xA));   // bits 1/3 mostly clear or one of them set
        const uint32_t arg = c.rng.coin() ? argEdge[c.rng.below(6)] : c.rng.u32();
        const uint32_t ro = lab::Orig(c, [&] { return original(t.a, arg); });
        const uint32_t rm = h2::impl::ZHELPER_vf133(t.b, nullptr, arg);
        c.eq32(ro, rm, "returns the flags dword in EAX");
        c.same(t, "post-state");
    }
}
