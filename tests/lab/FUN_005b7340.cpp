// Differential test: FUN_005b7340 (0x005B7340) against the original code: `xor eax,eax ; ret 0xC`. The original is entered with a random EAX (lab::EaxThunk) and three random
// stack arguments (thiscall, the callee pops them); the full EAX is compared; the object is random and must be untouched.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005b7340.cpp"

LAB_TEST(0x005B7340, 5, FUN_005b7340) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    lab::EaxThunk th(0x005B7340);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32();
        th.set(c.rng.u32());
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d); }, [&] { return h2::impl::FUN_005b7340(self, nullptr, a, b, d); });
    }
}
