// Differential test: FUN_00556c60 (0x00556C60) against the original code (__cdecl, two pointers to 64-bit values, plain RET). No calls, no globals.
// The two 8-byte values are driven over: random, equal, equal high dwords (low dword above / below / equal), high dwords differing by one, and the signed
// overflow corners (0x7FFFFFFF.. against 0x80000000.., both orders) so that every flag outcome of `sub ; sbb ; js ; jg ; jbe ; jg ; jl` is reached.
// Size 49 checked against the exe bytes with capstone: the last instruction is `ret` at 0x00556C90 (1 byte); 0x00556C91.. is nop padding.
#include "lab.h"
#include "../../src/engine/FUN_00556c60.cpp"

LAB_TEST(0x00556C60, 49, FUN_00556c60) {
    typedef uint32_t(__cdecl * Fn)(const void*, const void*);
    const Fn original = (Fn)0x00556C60;
    alignas(16) uint8_t a[8], b[8];
    lab::Scene sc;
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    static const uint32_t his[] = {0u, 1u, 0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u, 0x7FFFFFFEu};
    static const uint32_t los[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u};
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        switch (c.rng.below(6)) {
            case 0: break;
            case 1: memcpy(b, a, 8); break;
            case 2: lab::put32(b, 4, lab::get32(a, 4)); break;
            case 3: lab::put32(b, 4, lab::get32(a, 4) + (c.rng.below(2) ? 1u : 0xFFFFFFFFu)); break;
            case 4:
                lab::put32(a, 4, his[c.rng.below(7)]); lab::put32(b, 4, his[c.rng.below(7)]);
                lab::put32(a, 0, los[c.rng.below(4)]); lab::put32(b, 0, los[c.rng.below(4)]);
                break;
            default: lab::put32(b, 4, lab::get32(a, 4)); lab::put32(b, 0, lab::get32(a, 0)); lab::put32(a, 0, lab::get32(a, 0) + c.rng.below(3) - 1u); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b); }, [&] { return h2::impl::FUN_00556c60(a, b); });
    }
}
