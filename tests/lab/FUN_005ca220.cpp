// Differential test: FUN_005ca220 (0x005CA220) against the original code. thiscall, one stack argument (signed index), RET 4; EAX = element + this[0x0C] or 0. Pure memory function, no calls.
// Driven: both table placements (flag bit 30 clear / set), the signed compare, the three tagged-element kinds and the untagged kind, negative and too-large indices. NOT driven: the
// non-negative header flag (t = 0, a null dereference in the original; page 0 cannot be mapped).
#include "lab.h"
#include "../../src/engine/FUN_005ca220.cpp"

LAB_TEST(0x005CA220, 108, FUN_005ca220) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t);
    const Fn original = (Fn)0x005CA220;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t hdr[0x100];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(hdr, sizeof hdr);
    static const uint32_t kinds[] = {0u, 0x40000000u, 0x80000000u, 0xC0000000u};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, hdr, sizeof hdr);
        lab::putp(self, 4, hdr);
        const uint32_t n = c.rng.below(4);
        const bool bit30 = c.rng.coin();
        lab::put32(hdr, 4, 0x80000000u | (bit30 ? 0x40000000u : 0u) | (c.rng.u32() & 0x3FFFFFFFu & ~0x40000000u));
        lab::put32(hdr, 0x10, n);
        const uint32_t tOff = bit30 ? 0x14u + 4u * n : 0x10u;
        const uint32_t count = c.rng.below(5);
        lab::put32(hdr, tOff, count);
        lab::put32(hdr, tOff + 4, kinds[c.rng.below(4)] | (c.rng.u32() & 0x3FFFFFFFu));
        lab::put32(hdr, tOff + 8, 0x20u);
        const int32_t index = static_cast<int32_t>(c.rng.below(8)) - 2;           // -2 .. 5
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index); }, [&] { return h2::impl::FUN_005ca220(self, nullptr, index); });
    }
}
