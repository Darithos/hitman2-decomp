// Differential test: FUN_0040fd80 (0x0040FD80) against the original code: `eax = lo | hi ; neg ; sbb eax,eax ; inc eax ; ret 8` = ((lo|hi) == 0). Both stack dwords are driven to zero / non-zero in every
// combination (zero/zero, one of them zero, high bits, single bits); the full EAX (0 or 1) is compared. ECX is not read.
#include "lab.h"
#include "../../src/engine/FUN_0040fd80.cpp"

LAB_TEST(0x0040FD80, 16, FUN_0040fd80) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0040FD80;
    alignas(16) uint8_t self[0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        uint32_t lo = c.rng.u32(), hi = c.rng.u32();
        switch (i % 8) {
            case 0: lo = 0; hi = 0; break;
            case 1: lo = 0; break;
            case 2: hi = 0; break;
            case 3: lo = 0; hi = 1u << (c.rng.u32() & 31); break;
            case 4: hi = 0; lo = 1u << (c.rng.u32() & 31); break;
            case 5: lo = 0x80000000u; hi = 0; break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, lo, hi); }, [&] { return h2::impl::FUN_0040fd80(self, nullptr, lo, hi); });
    }
}
