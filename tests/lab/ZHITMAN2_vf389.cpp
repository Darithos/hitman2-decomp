// Differential test: ZHITMAN2_vf389 (0x0051A900) against the original code.
#include "lab.h"
#include "../../src/player/ZHITMAN2_vf389.cpp"

LAB_TEST(0x0051A900, 29, ZHITMAN2_vf389) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0051A900;
    lab::Twin<0x1270> obj;
    lab::Twin<0x460> sub;
    for (int i = 0; i < 3000; ++i) {
        obj.fill(c.rng);
        sub.fill(c.rng);
        if (c.rng.below(4) == 0) obj.set32(0x1256, 0); else obj.link(0x1256, sub);
        if (c.rng.coin()) sub.set32(0x450, 0);
        const uint32_t o = lab::Orig(c, [&] { return original(obj.a); });
        const uint32_t m = h2::impl::ZHITMAN2_vf389(obj.b, nullptr);
        c.eq32(o, m, "return");                            // the original sets all of EAX (0 or 1)
        obj.set32(0x1256, 0);                                        // the link differs by design (points into sub.a / sub.b); compare the rest
        c.same(obj, "object");
        c.same(sub, "sub");
    }
}
