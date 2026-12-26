// Differential test: FUN_00410d40 (0x00410D40, __thiscall(a), RET 4): input-record constructor. Pure memory writes into one 0xA0-byte block (random bytes before), no calls, no globals.
// Full EAX (= this) is compared, the post-state of the block is compared by the Scene; the argument is random per case.
#include "lab.h"
#include "../../src/engine/FUN_00410d40.cpp"

LAB_TEST(0x00410D40, 78, FUN_00410d40) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00410D40;
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00410d40(self, nullptr, a); });
    }
}
