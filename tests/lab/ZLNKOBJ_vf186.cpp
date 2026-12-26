// Differential test: ZLNKOBJ_vf186 (0x005F13D0) against the original code: `xor eax,eax; ret 4`.
// The original is called with a random EAX at entry (EaxThunk) and a random ECX/argument: the full EAX must be 0 on both sides, the object untouched.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZLNKOBJ_vf186.cpp"

LAB_TEST(0x005F13D0, 5, ZLNKOBJ_vf186) {
    lab::EaxThunk th(0x005F13D0);
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        th.set(c.rng.u32());
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZLNKOBJ_vf186(self, nullptr, a1); });
    }
}
