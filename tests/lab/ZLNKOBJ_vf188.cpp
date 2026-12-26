// Differential test: ZLNKOBJ_vf188 (0x0047BD30) against the original code.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf188.cpp"

LAB_TEST(0x0047BD30, 23, ZLNKOBJ_vf188) {
    typedef void*(__thiscall * Fn)(void*, void*, uint32_t, uint32_t);   // EAX = out (arg1)
    const Fn original = (Fn)0x0047BD30;
    alignas(16) uint8_t self[0x20] = {}, out[0x20];
    lab::Scene sc;
    sc.add(out, sizeof out);
    for (int i = 0; i < 2000; ++i) {
        lab::fill(c.rng, out, sizeof out);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        sc.save();
        void* const ro = lab::Orig(c, [&] { return original(self, out, a, b); });
        sc.keepOrig();
        void* const rm = h2::impl::ZLNKOBJ_vf188(self, nullptr, out, a, b);
        c.eq32((uint32_t)((uint8_t*)ro - out), (uint32_t)((uint8_t*)rm - out), "returns its out argument (offset into out)");
        sc.compare(c, "post-state");
    }
}
