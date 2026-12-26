// Differential test: ZWINOBJSPRITEHOLDER_vf019 (0x005AE2A0) against the original code.
#include "lab.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_vf019.cpp"

LAB_TEST(0x005AE2A0, 39, ZWINOBJSPRITEHOLDER_vf019) {
    typedef void*(__thiscall * Fn)(void*, void*);                  // EAX = rec (the first argument)
    const Fn original = (Fn)0x005AE2A0;
    alignas(16) uint8_t self[0x40], other[0x20], rec[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    sc.add(rec, sizeof rec);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, other, sizeof other);
        lab::fill(c.rng, rec, sizeof rec);
        if (c.rng.below(4) == 0) lab::put32(self, 0x8, 0); else lab::putp(self, 0x8, other);   // null: rec[1] stays as it was
        uint8_t* out = rec;
        switch (c.rng.below(8)) {                                  // record overlapping the object (never at +0: its slot 2 would hit this->+0x08)
            case 0: out = self + 0x8; break;
            case 1: out = self + 0x4; break;
            case 2: out = self + 0x10; break;
            default: break;
        }
        sc.save();
        void* const ro = lab::Orig(c, [&] { return original(self, out); });
        sc.keepOrig();
        void* const rm = h2::impl::ZWINOBJSPRITEHOLDER_vf019(self, nullptr, out);
        c.eq32((uint32_t)(uintptr_t)ro, (uint32_t)(uintptr_t)rm, "returns its rec argument");     // both run on the same buffer: the pointer itself is comparable
        sc.compare(c, "post-state");
    }
}
