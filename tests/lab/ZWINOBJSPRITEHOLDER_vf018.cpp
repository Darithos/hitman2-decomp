// Differential test: ZWINOBJSPRITEHOLDER_vf018 (0x005AE270) against the original code.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf018.cpp"

LAB_TEST(0x005AE270, 33, ZWINOBJSPRITEHOLDER_vf018) {
    typedef void*(__thiscall * Fn)(void*, void*);                  // EAX = rec
    const Fn original = (Fn)0x005AE270;
    alignas(16) uint8_t self[0x40], rec[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, rec, sizeof rec);
        uint8_t* out = rec;
        switch (c.rng.below(8)) {                                  // record overlapping the object: ordering of the stores and the +0x04 read matters
            case 0: out = self; break;
            case 1: out = self + 0x4; break;
            case 2: out = self + 0x8; break;
            case 3: out = self + 0xC; break;
            case 4: out = self + 0x2; break;
            default: break;
        }
        // snapshot-based run on the same objects for both, so the returned pointer (= `out`) is compared by value, together with the post-state
        lab::Both(c, sc, 0, [&] { return original(self, out); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_vf018(self, nullptr, out); });
    }
}
