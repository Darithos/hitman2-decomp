// Differential test: ZCONTROL_vf178 (0x004BEEC0) against the original code. Byte setter at this+0x88 with a dword stack argument (only its low byte matters);
// EAX = (caller's EAX & 0xFFFFFF00) | low byte, compared in all 32 bits with a random entry EAX (lab::EaxThunk); neighbouring bytes must stay untouched.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZCONTROL_vf178.cpp"

LAB_TEST(0x004BEEC0, 13, ZCONTROL_vf178) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004BEEC0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0xC0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t v = c.rng.u32();                                   // random upper bytes: they must not matter
        if (c.rng.below(4) == 0) v &= 0xFFFFFF00u;
        if (c.rng.below(4) == 0) v |= 0xFFu;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::ZCONTROL_vf178(self, k, v); });
    }
}
