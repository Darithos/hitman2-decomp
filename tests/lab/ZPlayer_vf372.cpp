// Differential test: ZPlayer_vf372 (0x0045B860) against the original code.
#include "lab.h"
#include "../../src/player/ZPlayer_vf372.cpp"

LAB_TEST(0x0045B860, 20, ZPlayer_vf372) {
    typedef void*(__thiscall * Fn)(void*, void*);                 // EAX = out (arg1)
    const Fn original = (Fn)0x0045B860;
    lab::Twin<16> out;
    for (int i = 0; i < 3000; ++i) {
        out.fill(c.rng);
        void* ro = nullptr;
        lab::Orig(c, [&] { ro = original(nullptr, out.a); });
        void* const rm = h2::impl::ZPlayer_vf372(nullptr, nullptr, out.b);
        c.eq32((uint32_t)((uint8_t*)ro - (uint8_t*)out.a), (uint32_t)((uint8_t*)rm - (uint8_t*)out.b), "returns its out argument");
        c.same(out, "out");
    }
}
