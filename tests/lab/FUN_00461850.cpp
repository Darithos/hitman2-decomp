// Differential test: FUN_00461850 (0x00461850, __thiscall, no argument, plain RET) against the original code. Predicate with a partly defined EAX: EAX = 0 when [this+0x24] == 0, else
// (s & 0xFFFFFF00) | (s > [g_pSysInterface+0x38] signed), s = [this+0x2C] + 0x7800. The test drives [this+0x24] = 0 / non-zero, the comparison at the boundary (s = limit, limit +- 1, signed
// wrap, negative limit) and random values; the full EAX is compared (the original returns uint32_t here, so junk in bits 8..31 would show). g_pSysInterface is the sysif.h fixture.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_00461850.cpp"

LAB_TEST(0x00461850, 34, FUN_00461850) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00461850;
    alignas(16) uint8_t self[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        if (c.rng.below(4) == 0) lab::put32(self, 0x24, 0);
        else if (lab::get32(self, 0x24) == 0) lab::put32(self, 0x24, 7);
        const uint32_t a = lab::get32(self, 0x2C);
        const uint32_t s = a + 0x7800u;
        const uint32_t limit = lab::get32(sys.blk, 0x38);
        switch (c.rng.below(8)) {
            case 0: lab::put32(sys.blk, 0x38, s); break;                 // equal: not greater
            case 1: lab::put32(sys.blk, 0x38, s - 1u); break;            // s > limit by one
            case 2: lab::put32(sys.blk, 0x38, s + 1u); break;            // s < limit by one
            case 3: lab::put32(self, 0x2C, 0x7FFF8800u); lab::put32(sys.blk, 0x38, 0u); break;    // s = 0x80000000 (negative as signed)
            case 4: lab::put32(self, 0x2C, 0xFFFF8800u); lab::put32(sys.blk, 0x38, 0xFFFFFFFFu); break;   // s = 0 > -1
            case 5: lab::put32(sys.blk, 0x38, 0x80000000u); break;       // most negative limit
            default: (void)limit; break;                                 // random
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_00461850(self, nullptr); });
    }
}
