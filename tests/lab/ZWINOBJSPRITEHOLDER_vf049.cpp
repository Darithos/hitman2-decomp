// Differential test: ZWINOBJSPRITEHOLDER_vf049 (0x005AF330) against the original code.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf049.cpp"

LAB_TEST(0x005AF330, 27, ZWINOBJSPRITEHOLDER_vf049) {
    typedef void*(__thiscall * Fn)(void*, void*);                  // EAX = rec
    const Fn original = (Fn)0x005AF330;
    alignas(16) uint8_t self[0x40], rec[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        uint8_t* out = rec;
        switch (c.rng.below(6)) {                                  // record overlapping the object: the store order matters
            case 0: out = self + 0xC; break;
            case 1: out = self + 0x8; break;
            case 2: out = self + 0x4; break;
            default: break;
        }
        lab::Both(c, sc, 0, [&] { return original(self, out); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf049(self, nullptr, out); });
    }
}
