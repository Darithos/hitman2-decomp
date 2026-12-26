// Differential test: FUN_00467360 (0x00467360, __thiscall(float x), RET 4, x87) against the original code. No calls, no globals. `this`: cursor (dword +0), count (+8), table base (+0xC);
// the table is a separate block of 16-byte entries (the float key is the first dword) placed at +0x80 inside the block so that negative cursors stay inside it. Keys are random floats, some
// equal to the argument, some NaN (quiet and signalling patterns through specialF32q), the argument is random / a table key / a special value, the cursor starts below, inside and above
// the table. EAX compared in full (the cursor). Run at FNLAB_PC=24 and 53. The x87 stack tag word is checked by Both (it must stay empty).
#include "lab.h"
#include "../../src/engine/FUN_00467360.cpp"

LAB_TEST(0x00467360, 101, FUN_00467360) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)(uintptr_t)0x00467360;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t tab[0x600];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        const int count = (int)c.rng.below(40);
        const int idx = (int)c.rng.below(count + 8) - 3;
        // keys: small integer-valued floats so that equal compares happen; sometimes a NaN
        for (int k = -8; k < 60; ++k) {
            float f = (float)((int)c.rng.below(9) - 4);
            uint32_t bits;
            memcpy(&bits, &f, 4);
            if (c.rng.below(40) == 0) bits = lab::specialF32q(c.rng);
            lab::put32(tab, (size_t)(0x80 + 16 * k), bits);              // key k at 0x80 + 16*k (k >= -8)
        }
        lab::put32(self, 0, (uint32_t)idx);
        lab::put32(self, 8, (uint32_t)count);
        lab::putp(self, 0xC, tab + 0x80);
        uint32_t xb;
        const uint32_t pick = c.rng.below(8);
        if (pick == 0) xb = lab::specialF32q(c.rng);
        else {
            const float f = (float)((int)c.rng.below(9) - 4);
            memcpy(&xb, &f, 4);
        }
        lab::Both(c, sc, c.rng.u32(),
                  [&] { return original(self, nullptr, xb); },
                  [&] { return h2::impl::FUN_00467360(self, nullptr, xb); });
    }
}
