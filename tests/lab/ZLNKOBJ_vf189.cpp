// Differential test: ZLNKOBJ_vf189 (0x0047BD50) against the original code.
#include "lab.h"
#include "../../src/engine/ZLNKOBJ_vf189.cpp"

LAB_TEST(0x0047BD50, 58, ZLNKOBJ_vf189) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);        // EAX = the third dword read for outB (target2->+0x48)
    const Fn original = (Fn)0x0047BD50;
    alignas(16) uint8_t obj[0x40], target[0x60], other[0x60], a[16], b[16];
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(target, sizeof target);
    sc.add(other, sizeof other);
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, target, sizeof target);
        lab::fill(c.rng, other, sizeof other);
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        lab::putp(obj, 0x08, target);
        void* outA = a;
        void* outB = b;
        switch (c.rng.below(6)) {
            case 0:                                            // outA covers this->+0x08: the second read sees the new target
                outA = obj + 0x04;
                lab::putp(target, 0x34, other);                // copied into this->+0x08 by the first vector
                break;
            case 1: outB = target + 0x40; break;               // outB overlaps its own source
            default: break;
        }
        sc.save();
        const uint32_t ro = lab::Orig(c, [&] { return original(obj, outA, outB); });
        sc.keepOrig();
        const uint32_t rm = h2::impl::ZLNKOBJ_vf189(obj, nullptr, outA, outB);
        c.eq32(ro, rm, "returns the third dword read for outB");
        sc.compare(c, "post-state");
    }
}
