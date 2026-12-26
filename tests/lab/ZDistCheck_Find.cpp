// Differential test: ZDistCheck_Find (0x00488590) against the original code. __thiscall(this, value), RET 4, no calls, no globals. The table at this+4 is filled with random dwords;
// the count at this+0x620 is driven over small values (0, 1, up to 0x180), the wrap-around values (0xFFFFFFFF, 0xFFFFFFFE, 0x7FFFFFFF, 0x80000000) and the search value is taken from a random
// entry (first / middle / last, including the entry one past the count), or is absent, or a duplicate. EAX (the index or 0xFFFFFFFF) is compared in full.
#include "lab.h"
#include "../../src/engine/ZDistCheck_Find.cpp"

LAB_TEST(0x00488590, 40, ZDistCheck_Find) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00488590;
    alignas(16) uint8_t self[0x640];
    lab::Scene sc;
    sc.add(self, sizeof self);
    static const uint32_t kCount[] = {0xFFFFFFFFu, 0xFFFFFFFEu, 0x7FFFFFFFu, 0x80000000u, 0u, 1u, 2u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t count;
        if (c.rng.below(5) == 0) count = kCount[c.rng.below(sizeof kCount / sizeof kCount[0])];
        else count = c.rng.below(0x180);
        lab::put32(self, 0x620, count);
        const uint32_t span = (count < 0x180u) ? count + 1u : 4u;              // entries the original may read: 0..count
        uint32_t value;
        switch (c.rng.below(6)) {
            case 0: value = c.rng.u32(); break;                                       // absent
            case 1: value = lab::get32(self, 4 + 4 * (span - 1)); break;              // the last entry the scan reaches (index == count)
            case 2: value = lab::get32(self, 4); break;                               // the first entry
            case 3: {                                                                  // a duplicate later in the table
                const uint32_t a = c.rng.below(span), b = c.rng.below(span);
                lab::put32(self, 4 + 4 * b, lab::get32(self, 4 + 4 * a));
                value = lab::get32(self, 4 + 4 * a);
                break;
            }
            case 4: value = lab::get32(self, 4 + 4 * span); break;                    // the entry one PAST the scanned range (index count + 1): not found, unless a duplicate
            default: value = lab::get32(self, 4 + 4 * c.rng.below(span)); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, value); }, [&] { return h2::impl::ZDistCheck_Find(self, nullptr, value); });
    }
}
