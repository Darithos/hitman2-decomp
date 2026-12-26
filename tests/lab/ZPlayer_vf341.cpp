// Differential test: ZPlayer_vf341 (0x0045C170) against the original code.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/player/ZPlayer_vf341.cpp"

LAB_TEST(0x0045C170, 16, ZPlayer_vf341) {
    typedef uint32_t(__thiscall * Fn)(void*);                       // EAX: the caller's EAX at entry, on every path (the original never writes EAX)
    lab::EaxThunk th(0x0045C170);
    const Fn original = th.as<Fn>();
    static const uint32_t edge[] = {1, 0, 2, 0xFFFFFFFF, 0x80000000, 0x80000001, 3};
    lab::Twin<0xB30> t;
    for (int i = 0; i < 3000; ++i) {
        t.fill(c.rng);
        if (c.rng.below(4) != 0) t.set32(0xB22, edge[c.rng.below(7)]);
        if (c.rng.coin()) t.set8(0xB0F, 0);                          // flag clear / random, so setting it is visible
        const uint32_t k = c.rng.u32();                              // the caller's EAX at entry
        th.set(k);
        const uint32_t eo = lab::Orig(c, [&] { return original(t.a); });
        const uint32_t em = h2::impl::ZPlayer_vf341(t.b, k);
        c.eq32(eo, em, "EAX at return");
        c.same(t, "post-state");
    }
}
