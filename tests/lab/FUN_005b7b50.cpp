// Differential test: FUN_005b7b50 (0x005B7B50, __thiscall, one stack argument = direction flag (low byte), RET 4) against the original code. No calls, no globals. History ring of 20 string
// pointers at this+0xFB7 (index at this+0x10D7, 0..19; a mix of null and non-null entries, entry 0 sometimes null = early return), four string blocks (lengths 0..0x60, one may be empty;
// the byte this+0x1007 in front of the copy target is NUL or non-NUL, so the length scan starting there counts 0 or len+1), forward (wraps 19 -> 0) and backward (wraps 0 -> 19)
// walks, and flags whose low byte is 0 while other bits are set (0x100). EAX compared in full (0 everywhere). The object is compared after the call (line buffer, length, index).
#include "lab.h"
#include "../../src/engine/FUN_005b7b50.cpp"

LAB_TEST(0x005B7B50, 190, FUN_005b7b50) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005B7B50;
    alignas(16) uint8_t self[0x1120];
    alignas(16) uint8_t str[4][0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int s = 0; s < 4; ++s) sc.add(str[s], 0x80);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (int s = 0; s < 4; ++s) {
            lab::fill(c.rng, str[s], 0x80);
            for (int b = 0; b < 0x80; ++b) if (str[s][b] == 0) str[s][b] = 'x';
            str[s][c.rng.below(0x60)] = 0;
            str[s][0x7F] = 0;
        }
        if (c.rng.below(5) == 0) str[0][0] = 0;                              // empty string
        const uint32_t nptr = 1 + c.rng.below(5);                           // number of non-null entries
        for (uint32_t e = 0; e < 20; ++e) lab::put32(self, 0xFB7 + e * 4, 0);
        for (uint32_t q = 0; q < nptr; ++q) lab::putp(self, 0xFB7 + 4 * c.rng.below(20), str[c.rng.below(4)]);
        if (c.rng.below(8) == 0) lab::put32(self, 0xFB7, 0);                  // early return
        else lab::putp(self, 0xFB7, str[c.rng.below(4)]);
        lab::put32(self, 0x10D7, c.rng.below(20));
        if (c.rng.below(6) == 0) lab::put32(self, 0x10D7, c.rng.coin() ? 19 : 0);
        self[0x1007] = c.rng.coin() ? (uint8_t)0 : (uint8_t)'q';
        uint32_t flag;
        switch (c.rng.below(5)) {
            case 0: flag = 0; break;
            case 1: flag = 1; break;
            case 2: flag = 0x100; break;
            case 3: flag = 0xFFFFFF00u | 1; break;
            default: flag = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::FUN_005b7b50(self, nullptr, flag); });
    }
}
