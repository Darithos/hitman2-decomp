// Differential test: FUN_0051b2c0 (0x0051B2C0) against the original code (__thiscall, no argument, plain RET). Never writes EAX: the entry EAX (EaxThunk, random K) must come back whole.
// The flags dword at +0x440 is random (bit 17 both ways); +0x1174 / +0x1167 start random and are compared after.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0051b2c0.cpp"

LAB_TEST(0x0051B2C0, 25, FUN_0051b2c0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x0051B2C0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x1200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0051b2c0(self, k); });
    }
}
