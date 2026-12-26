// Differential test: ZPlayer_vf349 (0x0045F3D0) against the original code, including an output buffer that overlaps the source dwords.
#include "lab.h"
#include "../../src/player/ZPlayer_vf349.cpp"

LAB_TEST(0x0045F3D0, 57, ZPlayer_vf349) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, void*);   // EAX = out (the last stack argument)
    const Fn original = (Fn)0x0045F3D0;
    lab::MockVT vt;
    vt.set(348, (void*)&lab::MockVoid<348, uint32_t, uint32_t>::fn);
    alignas(16) uint8_t self[0x5C0], out[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        lab::putp(self, 0, vt.slot);
        uint8_t* o = out;                                          // a separate buffer, or one overlapping the source dwords (the copy is interleaved)
        if (c.rng.below(3) == 0) o = self + 0x585 + 4 * (int)c.rng.below(5) - 8;
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, o); }, [&] { return h2::impl::ZPlayer_vf349(self, nullptr, a1, a2, o); });
    }
}
