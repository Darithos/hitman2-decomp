// Differential test: ZPICOBJ_vf128 (0x0049D860) against the original code: `xor eax,eax; ret 8`. The full EAX is compared (the stub must clear ALL of it, whatever was in EAX before:
// the original is called through lab::EaxThunk with a random entry EAX), the object memory must stay untouched, and the RET 8 stack balance is checked by the calling convention.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/ZPICOBJ_vf128.cpp"

LAB_TEST(0x0049D860, 5, ZPICOBJ_vf128) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x0049D860);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        th.set(c.rng.u32());                                       // junk in EAX at entry: the stub has to overwrite all 32 bits
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZPICOBJ_vf128(self, nullptr, a1, a2); });
    }
}
