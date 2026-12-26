// Differential test: ZActor_vf361 (0x0046A030) against the original code.
#include "lab.h"
#include "../../src/player/ZActor_vf361.cpp"

LAB_TEST(0x0046A030, 27, ZActor_vf361) {
    typedef float(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046A030;
    lab::Twin<0x680> obj;
    lab::Twin<0x10> target;
    for (int i = 0; i < 6000; ++i) {
        obj.fill(c.rng);
        target.fill(c.rng);
        if (c.rng.below(4) == 0) obj.set32(0x5AD, 0); else obj.link(0x5AD, target);
        switch (c.rng.below(3)) {
            case 0: break;
            case 1: obj.setF(0x66B, c.rng.f(-100.0f, 100.0f)); target.setF(0x04, c.rng.f(-100.0f, 100.0f)); break;
            default: { const uint32_t x = lab::specialF32(c.rng), y = lab::specialF32(c.rng); obj.set32(0x66B, x); target.set32(0x04, y); break; }
        }
        const float o = lab::Orig(c, [&] { return original(obj.a); });
        const float m = h2::impl::ZActor_vf361(obj.b, nullptr);
        c.eqF(o, m, "return");
    }
}
