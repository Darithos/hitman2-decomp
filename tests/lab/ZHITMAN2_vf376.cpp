// Differential test: ZHITMAN2_vf376 (0x005132D0) against the original code. EAX = the `out` argument: compared as an offset into the buffer.
#include "lab.h"
#include "../../src/player/ZHITMAN2_vf376.cpp"

LAB_TEST(0x005132D0, 27, ZHITMAN2_vf376) {
    typedef void*(__thiscall * Fn)(void*, void*);                  // EAX = out
    const Fn original = (Fn)0x005132D0;
    lab::Twin<16> out;
    for (int i = 0; i < 3000; ++i) {
        out.fill(c.rng);
        void* ro = nullptr;
        lab::Orig(c, [&] { ro = original(nullptr, out.a); });
        void* const rm = h2::impl::ZHITMAN2_vf376(nullptr, nullptr, out.b);
        c.eq32((uint32_t)((uint8_t*)ro - (uint8_t*)out.a), (uint32_t)((uint8_t*)rm - (uint8_t*)out.b), "returns its out argument");
        c.same(out, "out");
    }
}
