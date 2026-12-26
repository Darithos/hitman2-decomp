// Differential test: ZWINDOWS_vf198 (0x004BD100) against the original code. EAX is compared fully: the caller's EAX on entry (lab::EaxThunk) supplies the upper
// 24 bits when the first flag read is 0, S supplies them otherwise, AL is the argument byte / the second flag read.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/ui/ZWINDOWS_vf198.cpp"

LAB_TEST(0x004BD100, 76, ZWINDOWS_vf198) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004BD100);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x640], sub[0x60];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(sub, sizeof sub);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, sub, sizeof sub);
        uint8_t* s = sub;
        if (c.rng.below(5) == 0) s = self + 0x5C9;                 // sub-object overlapping this: its +0x2C store lands on the +0x5F5 flag byte
        lab::putp(self, 0x68, s);
        if (c.rng.coin()) self[0x5F5] = 0;
        uint32_t arg = c.rng.u32();
        switch (c.rng.below(4)) {                                  // only the low byte matters; the upper bytes are junk
            case 0: arg &= ~0xFFu; break;
            case 1: arg = (arg & ~0xFFu) | 1; break;
            default: break;
        }
        const uint32_t k = c.rng.u32();                            // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::ZWINDOWS_vf198(self, k, arg); });
    }
}
