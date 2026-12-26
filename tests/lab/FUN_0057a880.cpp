// Differential test: FUN_0057a880 (0x0057A880, __thiscall(this, args), RET 4) against the original code.
// args (0x10 bytes): +0 = a random dword, +4 -> q (0x10 bytes): +0 -> pp (whose +0 -> a 0x80-byte element array), +4 = index 0..15, +8 = count
// (0 in 1 of 3 cases, else random non-zero). self: 0x80 random bytes (+0x79 written). The null-handler global 0x006A8C88 (declared) always holds a plain
// `void __cdecl()` mock that logs its call on the count == 0 path: the null case (INT3 at +0x3C, after which the original runs off its own end) is not driven.
// The full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_0057a880.cpp"

namespace {
void __cdecl k7a880_Handler() { lab::rec(0x006A8C88u, nullptr); }
alignas(16) uint8_t k7a880_self[0x80];
alignas(16) uint8_t k7a880_args[0x10];
alignas(16) uint8_t k7a880_q[0x10];
alignas(16) uint8_t k7a880_pp[0x10];
alignas(16) uint8_t k7a880_arr[0x80];
} // namespace

LAB_TEST(0x0057A880, 61, FUN_0057a880) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0057A880;
    lab::Scene sc;
    sc.add(k7a880_self, sizeof k7a880_self);
    sc.add(k7a880_args, sizeof k7a880_args);
    sc.add(k7a880_q, sizeof k7a880_q);
    sc.add(k7a880_pp, sizeof k7a880_pp);
    sc.add(k7a880_arr, sizeof k7a880_arr);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, k7a880_self, sizeof k7a880_self);
        lab::fill(c.rng, k7a880_args, sizeof k7a880_args);
        lab::fill(c.rng, k7a880_q, sizeof k7a880_q);
        lab::fill(c.rng, k7a880_pp, sizeof k7a880_pp);
        lab::fill(c.rng, k7a880_arr, sizeof k7a880_arr);
        lab::putp(k7a880_args, 4, k7a880_q);
        lab::putp(k7a880_q, 0, k7a880_pp);
        lab::putp(k7a880_pp, 0, k7a880_arr);
        lab::put32(k7a880_q, 4, c.rng.below(16));
        lab::put32(k7a880_q, 8, (c.rng.below(3) == 0) ? 0u : (c.rng.u32() | 1u));
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, (uint32_t)(uintptr_t)&k7a880_Handler);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(k7a880_self, k7a880_args); },
                  [&] { return h2::impl::FUN_0057a880(k7a880_self, nullptr, k7a880_args); });
    }
}
