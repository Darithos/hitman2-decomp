// Differential test: FUN_005b24f0 (0x005B24F0) against the original code (MYSTR::operator==). __thiscall, one stack argument (the other MYSTR*), RET 4; no calls, no globals. Two string buffers, each
// reached through a MYSTR (a block whose dword 0 is the string pointer): equal strings of length 0..12 (the unrolled loop's odd / even exits), first byte differing, a later byte differing, one a prefix
// of the other, and bytes >= 0x80 (the compare is unsigned). EAX compared in full (1 / 0xFFFFFF00 / 0).
#include "lab.h"
#include "../../src/engine/FUN_005b24f0.cpp"

LAB_TEST(0x005B24F0, 87, FUN_005b24f0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005B24F0;
    alignas(16) uint8_t selfStr[0x20];
    alignas(16) uint8_t otherStr[0x20];
    alignas(16) uint8_t self[0x10];
    alignas(16) uint8_t other[0x10];
    lab::Scene sc;
    sc.add(selfStr, sizeof selfStr);
    sc.add(otherStr, sizeof otherStr);
    sc.add(self, sizeof self);
    sc.add(other, sizeof other);
    for (int i = 0; i < 5000; ++i) {
        std::memset(selfStr, 0, sizeof selfStr);
        std::memset(otherStr, 0, sizeof otherStr);
        const uint32_t len = c.rng.below(13);
        const uint32_t alpha = c.rng.below(3) == 0 ? 256u : 3u;
        for (uint32_t k = 0; k < len; ++k) {
            const uint8_t ch = (uint8_t)(1 + (alpha == 256u ? c.rng.below(255) : c.rng.below(3)));
            selfStr[k] = ch;
            otherStr[k] = ch;
        }
        switch (c.rng.below(6)) {
            case 0: break;                                                            // equal
            case 1: if (len) otherStr[c.rng.below(len)] = (uint8_t)(1 + c.rng.below(255)); break;     // one byte replaced (may stay equal)
            case 2: otherStr[len] = (uint8_t)(1 + c.rng.below(255)); break;            // other is longer
            case 3: selfStr[len] = (uint8_t)(1 + c.rng.below(255)); break;             // self is longer
            case 4: if (len) { const uint32_t p = c.rng.below(len); selfStr[p] = (uint8_t)(0x80 + c.rng.below(0x80)); otherStr[p] = (uint8_t)(1 + c.rng.below(0x7F)); } break;   // high byte vs low byte
            default: if (len) { const uint32_t p = c.rng.below(len); otherStr[p] = (uint8_t)(0x80 + c.rng.below(0x80)); selfStr[p] = (uint8_t)(1 + c.rng.below(0x7F)); } break;
        }
        lab::putp(self, 0, selfStr);
        lab::putp(other, 0, otherStr);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::FUN_005b24f0(self, nullptr, other); });
    }
}
