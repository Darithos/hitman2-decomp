// Differential test: FUN_005b9410 (0x005B9410): is x inside one of the n (start, end) ranges at this+0x10 (12-byte entries, count at this+0x88)?
// n is 0..8 (0 about one case in five: EAX is then the caller's EAX untouched), the entries are random with boundary values driven explicitly: x == start, x == start-1, x == end, x == end-1,
// start > end (empty range). The original is entered with a chosen EAX (lab::EaxThunk) and the full EAX is compared: the original leaves EAX = this+0x14+12*i with only AL replaced.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005b9410.cpp"

LAB_TEST(0x005B9410, 49, FUN_005b9410) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x005B9410);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t n = c.rng.below(9);
        if (c.rng.below(5) == 0) n = 0;
        lab::put32(self, 0x88, n);
        // small values so that the compares are decisive often
        for (uint32_t e = 0; e < 8; ++e) {
            uint32_t s = c.rng.below(40), t = c.rng.below(40);
            if (c.rng.below(8) == 0) s = c.rng.u32();
            if (c.rng.below(8) == 0) t = c.rng.u32();
            lab::put32(self, 0x10 + 12 * e, s);
            lab::put32(self, 0x14 + 12 * e, t);
        }
        uint32_t x = c.rng.below(42);
        if (n != 0) {
            const uint32_t e = c.rng.below(n);
            const uint32_t s = lab::get32(self, 0x10 + 12 * e), t = lab::get32(self, 0x14 + 12 * e);
            switch (c.rng.below(7)) {
                case 0: x = s; break;
                case 1: x = s - 1; break;
                case 2: x = t; break;
                case 3: x = t - 1; break;
                case 4: x = s + (t - s) / 2; break;
                case 5: x = 0; break;
                default: break;
            }
        }
        if (c.rng.below(30) == 0) x = 0xFFFFFFFFu;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, x); }, [&] { return h2::impl::FUN_005b9410(self, k, x); });
    }
}
