// Differential test: FUN_005c0060 (0x005C0060): byte b = *this; b == 0xFF -> EAX = (caller's EAX & 0xFFFFFF00) | 0xFF, else EAX = b & 0x3F. The original is entered with a chosen EAX
// (lab::EaxThunk) and the same value is passed as entryEax; the full EAX is compared. The byte is 0xFF a third of the time, otherwise all values (0xFE, 0x3F, 0x40, 0x80 ... included).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005c0060.cpp"

LAB_TEST(0x005C0060, 13, FUN_005c0060) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x005C0060);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        if (c.rng.below(3) == 0) self[0] = 0xFF;
        else if (c.rng.below(4) == 0) { static const uint8_t k8[] = {0x00, 0x3F, 0x40, 0x7F, 0x80, 0xFE, 0xC0, 0x01}; self[0] = k8[c.rng.below(8)]; }
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_005c0060(self, k); });
    }
}
