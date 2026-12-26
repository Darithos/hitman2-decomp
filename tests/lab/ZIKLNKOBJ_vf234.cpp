// Differential test: ZIKLNKOBJ_vf234 (0x00470570) against the original code.
#include "lab.h"
#include "../../src/engine/ZIKLNKOBJ_vf234.cpp"

LAB_TEST(0x00470570, 68, ZIKLNKOBJ_vf234) {
    typedef void*(__stdcall * Fn)(void*, int32_t);                 // `this` is not used: no ECX needed; EAX = rec
    const Fn original = (Fn)0x00470570;
    lab::Twin<0x20> t;
    for (int i = 0; i < 4000; ++i) {
        t.fill(c.rng);
        const int32_t kind = (c.rng.below(3) == 0) ? 2 : (c.rng.coin() ? (int32_t)c.rng.below(5) : (int32_t)c.rng.u32());
        void* ro = nullptr;
        lab::Orig(c, [&] { ro = original(t.a, kind); });
        void* const rm = h2::impl::ZIKLNKOBJ_vf234(nullptr, nullptr, t.b, kind);
        c.eq32((uint32_t)((uint8_t*)ro - (uint8_t*)t.a), (uint32_t)((uint8_t*)rm - (uint8_t*)t.b), "returns its rec argument");
        c.same(t, "post-state");
    }
}
