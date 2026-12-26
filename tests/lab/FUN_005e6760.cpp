// Differential test: FUN_005e6760 (0x005E6760) against the original code (__thiscall, no argument, plain RET). `mov ax,[this+0x9A]` writes only AX, then AL is set to 1 / 0:
// EAX = (entry EAX & 0xFFFF0000) | (w & 0xFF00) | ok. The original is called through lab::EaxThunk with a random entry EAX (also passed as `entryEax`), all 32 bits compared. The word w
// is driven through every bit combination that the three tests look at (0x2000, 0x8000, the low nibble) as well as random values.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005e6760.cpp"

LAB_TEST(0x005E6760, 26, FUN_005e6760) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005E6760);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0xA0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t w = c.rng.u32() & 0xFFFFu;
        switch (c.rng.below(6)) {
            case 0: w &= ~0x2000u; w &= ~0x8000u; break;                  // both bits clear: the low nibble decides
            case 1: w &= ~0x2000u; w &= ~0x8000u; w &= ~0xFu; break;       // ... and a zero nibble
            case 2: w |= 0x2000u; break;
            case 3: w |= 0x8000u; w &= ~0x2000u; break;
            default: break;
        }
        lab::put32(self, 0x98, c.rng.u32());
        self[0x9A] = (uint8_t)w;
        self[0x9B] = (uint8_t)(w >> 8);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005e6760(self, k); });
    }
}
