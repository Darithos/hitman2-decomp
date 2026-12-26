// Differential test: FUN_0048f680 (0x0048F680, Q10 fixed-point multiply) against the original code. A true register convention: ECX = out, EDX = pointer to the first factor, one
// stack argument = pointer to the second (RET 4); EAX = out. __allshr (0x005A2350) is a pure helper and runs for real in the original. The factors are random and boundary
// values (0, +-1, INT_MIN, INT_MAX, powers of two); out, a and b are placed in one block so that every aliasing case (a == b, out == a, out == b, all three) occurs.
#include "lab.h"
#include "../../src/engine/FUN_0048f680.cpp"

LAB_TEST(0x0048F680, 29, FUN_0048f680) {
    typedef void*(__fastcall * Fn)(void*, void*, void*);          // ECX, EDX, one stack argument popped by the callee (RET 4)
    const Fn original = (Fn)0x0048F680;
    alignas(16) uint8_t blk[0x30];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    static const uint32_t special[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x7FFFFFFFu, 0x400u, 0xFFFFFC00u, 0x10000u, 0xFFFF0000u, 0x3FFu, 0x20000000u, 0x00100000u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        const uint32_t va = c.rng.below(3) ? special[c.rng.below(12)] : c.rng.u32();
        const uint32_t vb = c.rng.below(3) ? special[c.rng.below(12)] : c.rng.u32();
        uint8_t *out = blk, *a = blk + 8, *b = blk + 16;
        switch (c.rng.below(6)) {
            case 1: b = a; break;                       // square
            case 2: out = a; break;                     // out aliases the first factor
            case 3: out = b; break;                     // out aliases the second factor
            case 4: out = a; b = a; break;              // all three the same dword
            default: break;
        }
        lab::put32(a, 0, va);
        lab::put32(b, 0, (b == a) ? va : vb);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(out, a, b); }, [&] { return h2::impl::FUN_0048f680(out, a, b); });
    }
}
