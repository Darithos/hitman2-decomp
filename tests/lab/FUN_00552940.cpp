// Differential test: FUN_00552940 (0x00552940, __thiscall, source pointer + byte count, RET 8) against the original code. No calls, no globals. The object is one 0x4900 byte block (cursor at +0,
// high-water mark at +4, data at +8). Driven: fits (cursor chosen below the limit), the exact fit (cursor+n == 0x4800, `jbe` equal), one past it (returns 0, nothing written), n = 0, every n&3
// remainder, the high-water mark below / equal / above the new cursor, and a source that lies INSIDE the object just behind / ahead of the destination (overlapping forward copy). A cursor that
// wraps cursor+n below the limit would make the original write to a wild address: not driven. EAX is compared in full (0 or 1); the block, the source block and the return are compared.
#include "lab.h"
#include "../../src/engine/FUN_00552940.cpp"

LAB_TEST(0x00552940, 81, FUN_00552940) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*, uint32_t);
    const Fn original = (Fn)0x00552940;
    alignas(16) static uint8_t self[0x4900];
    alignas(16) uint8_t srcb[0x400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(srcb, sizeof srcb);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, srcb, sizeof srcb);
        const uint32_t n = (i % 7 == 0) ? 0u : c.rng.below(0x300);
        uint32_t cur;
        switch (c.rng.below(5)) {
            case 0: cur = 0x4800u - n; break;                              // exact fit
            case 1: cur = 0x4801u - n; break;                              // one too many (for n >= 1)
            case 2: cur = c.rng.below(16); break;                          // near the start
            default: cur = c.rng.below(0x4800u - n + 1u); break;           // anywhere that fits
        }
        if (n == 0 && cur > 0x4800u) cur = 0x4800u;
        lab::put32(self, 0, cur);
        switch (c.rng.below(4)) {
            case 0: lab::put32(self, 4, cur + n - 1u); break;
            case 1: lab::put32(self, 4, cur + n); break;
            case 2: lab::put32(self, 4, cur + n + 1u); break;
            default: break;                                                // random from fill
        }
        const void* src = srcb;
        if (c.rng.below(4) == 0 && cur + n <= 0x4800u) {                   // source inside the object, near the destination
            const uint32_t dst = 8u + cur;
            const uint32_t d = c.rng.below(9);
            src = (c.rng.below(2) == 0 && dst >= d) ? (const void*)(self + dst - d) : (const void*)(self + dst + d);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src, n); }, [&] { return h2::impl::FUN_00552940(self, nullptr, src, n); });
    }
}
