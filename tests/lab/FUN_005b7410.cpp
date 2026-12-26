// Differential test: FUN_005b7410 (0x005B7410, 63 bytes, __thiscall, no argument, plain RET) against the original code. this+0x11 (unaligned) points at a
// header P at the start of a 0x400-byte arena: [P+4] = flags drawn >= 0 (sign clear) / < 0 with bit 30 set / clear, [P+0xC] = count 0..5, [P+0x10] = index
// 0..3. For each record step the test writes [q+4] = (random top two bits) | step, step 8..0x40, so the walk stays inside the arena (the top two bits must be
// masked off: `and edx,0x3FFFFFFF`). EAX compared in full; the arena is compared afterwards (read only).
// cov_waiver +0x2B..+0x2C (0x005B743B `xor eax,eax`): dead, its only branch (`jns` at 0x005B7423) re-tests the ECX that the `jns` at 0x005B7418 already
// proved negative (no write to ECX in between). pad 0x005B743F (1 byte `nop`, executed): not reproduced by the C++ version.
// Size 63 checked against the exe bytes with capstone: the plain RET at 0x005B744E (the jns / je / loop exit target) is the last byte.
#include "lab.h"
#include "../../src/engine/FUN_005b7410.cpp"

LAB_TEST(0x005B7410, 63, FUN_005b7410) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B7410;
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t arena[0x400];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arena, sizeof arena);
        uint8_t* const p = arena;
        const uint32_t pv = (uint32_t)(uintptr_t)p;
        std::memcpy(self + 0x11, &pv, 4);
        uint32_t f = lab::get32(p, 4);
        switch (c.rng.below(4)) {
            case 0: f &= 0x7FFFFFFFu; break;                                  // >= 0: returns P
            case 1: f = (f | 0x80000000u) | 0x40000000u; break;
            default: f = (f | 0x80000000u) & ~0x40000000u; break;
        }
        lab::put32(p, 4, f);
        const uint32_t n = (c.rng.below(5) == 0) ? 0u : 1u + c.rng.below(5);
        lab::put32(p, 0xC, n);
        const uint32_t idx = c.rng.below(4);
        lab::put32(p, 0x10, idx);
        uint32_t q = (f & 0x40000000u) ? 0x14 + 4 * idx : 0x10;
        if ((int32_t)f < 0) {
            for (uint32_t k = 0; k < n; ++k) {
                const uint32_t step = 8 + c.rng.below(0x39);
                lab::put32(p, q + 4, (c.rng.u32() & 0xC0000000u) | step);
                q += step;
            }
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); },
                  [&] { return h2::impl::FUN_005b7410(self, nullptr); });
    }
}
