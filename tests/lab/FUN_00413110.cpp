// Differential test: FUN_00413110 (0x00413110) against the original (__thiscall, RET 4): this[0xBE] = a; this[0xC2] = K / (K - a) computed on the x87 (K = .rdata 0x0063B7E8);
// EAX = a (raw bits). The float argument is driven through special patterns (zeros, +-1, denormal, NaNs incl. signalling, infinities, K itself) and random bits, and the
// test runs at the live precision control (FNLAB_PC 24 / 53).
#include "lab.h"
#include "../../src/engine/FUN_00413110.cpp"

LAB_TEST(0x00413110, 35, FUN_00413110) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00413110;
    alignas(16) uint8_t self[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    const uint32_t kbits = lab::get32((const void*)0x0063B7E8, 0);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t a = lab::specialF32(c.rng);
        const uint32_t sel = c.rng.below(8);
        if (sel == 0) a = kbits;
        else if (sel == 1) a = kbits + 1;
        else if (sel == 2) a = kbits - 1;
        else if (sel == 3) a = 0x3E99999Au;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_00413110(self, nullptr, a); });
    }
}
