// Differential test: FUN_00558370 (0x00558370, `or eax,-1 ; ret`) against the original code. The original is entered with a random EAX (lab::EaxThunk) to show that all of EAX is
// overwritten: the full EAX (0xFFFFFFFF) is compared. No memory, no call.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00558370.cpp"

LAB_TEST(0x00558370, 4, FUN_00558370) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x00558370);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        th.set(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00558370(self, nullptr); });
    }
}
