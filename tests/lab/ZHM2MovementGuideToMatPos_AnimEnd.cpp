// Differential test: ZHM2MovementGuideToMatPos_AnimEnd (0x0052B9E0, plain RET) against the original code. The original never writes EAX: it is called through lab::EaxThunk with a random
// entry EAX (also passed as `entryEax`) and all 32 bits are compared. The (unaligned) pointer at this+0x5A is driven null / a separate block / this+0x20 itself (aliasing: the store of
// 0 at +0x20 must come before the store of 1 through the pointer).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZHM2MovementGuideToMatPos_AnimEnd.cpp"

LAB_TEST(0x0052B9E0, 15, ZHM2MovementGuideToMatPos_AnimEnd) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0052B9E0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t target[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(target, sizeof target);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, target, sizeof target);
        switch (c.rng.below(4)) {
            case 0: lab::putp(self, 0x5A, nullptr); break;
            case 1: lab::putp(self, 0x5A, self + 0x20); break;
            default: lab::putp(self, 0x5A, target + c.rng.below(16)); break;
        }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHM2MovementGuideToMatPos_AnimEnd(self, k); });
    }
}
