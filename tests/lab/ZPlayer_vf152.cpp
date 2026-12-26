// Differential test: ZPlayer_vf152 (0x0045D7A0) against the original code.
#include "lab.h"
#include "../../src/player/ZPlayer_vf152.cpp"

LAB_TEST(0x0045D7A0, 67, ZPlayer_vf152) {
    typedef float(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0045D7A0;
    alignas(16) uint8_t obj[0xB30], buf[0x20];
    static const uint32_t edge[] = {0x39000000, 0x38FFFFFF, 0x39000001, 0, 0x80000000, 0x7FC00000, 0xFFC00000, 0x7F800000, 0xFF800000, 0x3F800000,
                                    0xBF800000, 0x00000001, 0x7FA00000};
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, buf, sizeof buf);
        if (c.rng.below(4) != 0) lab::put32(obj, 0xB1E, edge[c.rng.below(13)]);
        uint8_t* out = buf;
        switch (c.rng.below(8)) {                                   // output overlapping the object: copies read what earlier copies wrote
            case 0: out = obj + 0xB16; break;
            case 1: out = obj + 0xB12; break;
            case 2: out = obj + 0xB0E; break;
            case 3: out = obj + 0xB1A; break;
            default: break;
        }
        sc.save();
        const float o = lab::Orig(c, [&] { return original(obj, out); });
        sc.keepOrig();
        const float m = h2::impl::ZPlayer_vf152(obj, nullptr, out);
        c.eqF(o, m, "return");
        sc.compare(c, "post-state");
    }
}
