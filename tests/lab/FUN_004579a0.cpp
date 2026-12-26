// Differential test: FUN_004579a0 (0x004579A0) against the original code (__thiscall, one stack arg, RET 4). No calls.
// Global: 0x006A8C64 (g_pSysInterface, sysif.h fixture; the function reads sys+0x38). `this` is either a block of its own (this lies 0x40 into it so that
// negative indexes -4..-1 stay inside) or sys.blk + 0x2C, the ALIAS case where this+0xC == sys+0x38 (the copy is skipped).
// idx and the current index this->4 are driven over -4..7 plus large negatives; the table dwords are zeroed at random to drive both outcomes of the test.
// Size 53 checked against the exe bytes with capstone: the last instruction is `ret 4` at 0x004579D2 (3 bytes); 0x004579D5.. is nop padding.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_004579a0.cpp"

LAB_TEST(0x004579A0, 53, FUN_004579a0) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x004579A0;
    alignas(16) uint8_t blk[0xC0];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        sys.fill(c.rng);
        const bool alias = c.rng.below(4) == 0;
        uint8_t* const self = alias ? sys.blk + 0x2C : blk + 0x40;
        for (int k = -4; k < 8; ++k)
            if (c.rng.below(3) == 0) lab::put32(self, 0x18 + k * 8, 0);
        const int32_t idx = (int32_t)c.rng.below(12) - 4;
        int32_t cur = (int32_t)c.rng.below(12) - 4;
        if (c.rng.below(8) == 0) cur = (int32_t)(c.rng.u32() | 0x80000000u);
        lab::put32(self, 4, (uint32_t)cur);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::FUN_004579a0(self, nullptr, idx); });
    }
}
