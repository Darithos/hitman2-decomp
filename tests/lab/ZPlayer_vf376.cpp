// Differential test: ZPlayer_vf376 (0x0045C6E0) against the original code.
#include "lab.h"
#include "../../src/player/ZPlayer_vf376.cpp"

LAB_TEST(0x0045C6E0, 33, ZPlayer_vf376) {
    typedef void*(__thiscall * Fn)(void*, void*);                 // EAX = out (arg1)
    const Fn original = (Fn)0x0045C6E0;
    lab::Twin<0x5A0> obj;
    lab::Twin<16> out;
    for (int i = 0; i < 3000; ++i) {
        obj.fill(c.rng);
        out.fill(c.rng);
        void* ro = nullptr;
        lab::Orig(c, [&] { ro = original(obj.a, out.a); });
        void* const rm = h2::impl::ZPlayer_vf376(obj.b, nullptr, out.b);
        c.eq32((uint32_t)((uint8_t*)ro - (uint8_t*)out.a), (uint32_t)((uint8_t*)rm - (uint8_t*)out.b), "returns its out argument");
        c.same(out, "out");
        c.same(obj, "object");
    }
}
