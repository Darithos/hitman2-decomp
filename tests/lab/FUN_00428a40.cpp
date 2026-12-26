// Differential test: FUN_00428a40 (0x00428A40, __stdcall(node, a1, a2), RET 0xC, bool in AL only) against the original code through lab::EaxThunk: the upper 24 bits of EAX are the caller's EAX,
// the byte read at +8, or the interval-array pointer, so all 32 bits are compared. Five 0x30-byte nodes; the chain links point only to higher-numbered nodes (no cycles); types 0..7;
// interval values are small so the `ja` / `jbe` tests, the match, the chain walk and the exhausted array are all reached. No calls, no globals.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_00428a40.cpp"

LAB_TEST(0x00428A40, 173, FUN_00428a40) {
    typedef uint32_t(__stdcall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x00428A40);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t nodes[5][0x30];
    lab::Scene sc;
    for (auto& n : nodes) sc.add(n, sizeof n);
    for (int i = 0; i < 10000; ++i) {
        for (uint32_t k = 0; k < 5; ++k) {
            uint8_t* n = nodes[k];
            lab::fill(c.rng, n, 0x30);
            const uint32_t t = c.rng.below(8);
            n[8] = (uint8_t)t;
            const bool hasNext = (t & 1u) != 0;
            for (uint32_t q = 0; q < 9; ++q) lab::put32(n, 0xC + q * 4, c.rng.below(48) | (c.rng.below(2) ? 0u : c.rng.below(8)));
            if (hasNext) lab::putp(n, 0xC, (k < 4 && c.rng.below(5) != 0) ? (void*)nodes[k + 1 + c.rng.below(4 - k)] : nullptr);
        }
        uint8_t* node = c.rng.below(12) == 0 ? nullptr : nodes[c.rng.below(5)];
        const uint32_t a1 = c.rng.below(64);
        const uint32_t a2 = c.rng.u32();
        const uint32_t kk = c.rng.u32();
        th.set(kk);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(node, a1, a2); }, [&] { return h2::impl::FUN_00428a40(nullptr, kk, (uint32_t)(uintptr_t)node, a1, a2); });
    }
}
