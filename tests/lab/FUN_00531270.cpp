// Differential test: FUN_00531270 (0x00531270, ECX = a signed value, plain RET, no stack argument) against the original code. g_pSysInterface (0x006A8C64) is the lab::SysIf fixture; the
// pointer stored at [sys + 0x1708] is the table: 16-byte entries (dword 0 = base, dword 3 = length, the others random), 1 to 6 entries, the last one a catch-all so the walk always ends
// (the original has no bound: it would run off the table). Values and bases are drawn from a small signed range so every branch is hit: base > value (skip), base <= value but base+len <=
// value (continue), match at entry 0 / a later entry. The null-table path (return -1) is driven in 1/8 of the cases. The wrap-to-0 exit of the walk (`add edx,0x10 ; jnz` falling through)
// cannot be driven: not tested. The full EAX is compared.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_00531270.cpp"

LAB_TEST(0x00531270, 59, FUN_00531270) {
    typedef uint32_t(__fastcall * Fn)(int32_t);
    const Fn original = (Fn)0x00531270;
    lab::SysIf sys;
    alignas(16) uint8_t tbl[16 * 8];
    lab::Scene sc;
    sc.add(tbl, sizeof tbl);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, tbl, sizeof tbl);
        const uint32_t n = 1 + c.rng.below(6);
        for (uint32_t e = 0; e < n; ++e) {
            const int32_t base = (int32_t)c.rng.below(100) - 50;
            const uint32_t len = c.rng.below(30);
            lab::put32(tbl, e * 16 + 0, (uint32_t)base);
            lab::put32(tbl, e * 16 + 12, len);
        }
        lab::put32(tbl, (n - 1) * 16 + 0, 0x80000000u);          // the last entry catches every value (base INT_MIN, end = INT_MAX)
        lab::put32(tbl, (n - 1) * 16 + 12, 0xFFFFFFFFu);
        if (c.rng.below(8) == 0) lab::putp(sys.blk, 0x1708, nullptr);
        else lab::putp(sys.blk, 0x1708, tbl);
        const int32_t value = (int32_t)c.rng.below(130) - 65;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(value); }, [&] { return h2::impl::FUN_00531270(value, nullptr); });
    }
}
