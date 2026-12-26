// Differential test: FUN_004121e0 (0x004121E0, __thiscall, two stack arguments (name pointer, value), RET 8) against the original code. No calls. The name is compared with nine .rdata strings
// (repe cmpsb); the test builds names that equal each table string (n bytes), names that differ at every possible position (first / middle / last byte of the compared range) and random names.
// EAX is compared in full (value, name pointer or 0 depending on the entry, see the source header); the record `this` (random bytes) must change only at the matching field.
#include "lab.h"
#include "../../src/engine/FUN_004121e0.cpp"

LAB_TEST(0x004121E0, 288, FUN_004121e0) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t);
    const Fn original = (Fn)0x004121E0;
    static const uint32_t kStr[9] = {0x0068113C, 0x0068111C, 0x00681104, 0x006810DC, 0x006810B4, 0x0068108C, 0x00681064, 0x0068103C, 0x0068101C};
    static const uint32_t kLen[9] = {13, 13, 10, 17, 17, 17, 17, 17, 13};
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t name[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(name, sizeof name);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, name, sizeof name);
        const unsigned which = c.rng.below(11);                                  // 0..8: equals entry `which`; 9: random; 10: equals entry then one byte changed
        if (which < 9) {
            memcpy(name, (const void*)(uintptr_t)kStr[which], kLen[which]);
        } else if (which == 10) {
            const unsigned e = c.rng.below(9);
            memcpy(name, (const void*)(uintptr_t)kStr[e], kLen[e]);
            name[c.rng.below(kLen[e])] ^= (uint8_t)(1u + c.rng.below(255));
        }
        const uint32_t value = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name, value); }, [&] { return h2::impl::FUN_004121e0(self, nullptr, name, value); });
    }
}
