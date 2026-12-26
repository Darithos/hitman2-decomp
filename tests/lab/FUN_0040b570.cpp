// Differential test: FUN_0040b570 (0x0040B570, RET 4, a free __stdcall function) against the original. It reads the global table of 16-byte records at 0x006820C8 (declared: 6 records = 0x60 bytes):
// per iteration the record pointers (+0) of the first L records point at element blocks (L = 0..5, the rest 0: the loop ends at the first null pointer), the counts (+4) are small values incl. 0, and
// the index is driven around the cumulative counts (negative, at a boundary, past the end). The element blocks are filled with random bytes and the original reads [ptr + 12*(index - skipped)].
// EAX = the dword read, or 0. Run at FNLAB_PC 24 / 53.
#include "lab.h"
#include "../../src/engine/FUN_0040b570.cpp"

LAB_TEST(0x0040B570, 86, FUN_0040b570) {
    typedef uint32_t(__stdcall * Fn)(int);
    const Fn original = (Fn)0x0040B570;
    alignas(16) uint8_t seg[5][0x800];
    lab::Scene sc;
    for (int k = 0; k < 5; ++k) sc.add(seg[k], sizeof seg[k]);
    sc.global(0x006820C8, 0x60);
    for (int i = 0; i < 6000; ++i) {
        for (int k = 0; k < 5; ++k) lab::fill(c.rng, seg[k], sizeof seg[k]);
        sc.randomizeGlobals(c.rng);
        const int L = (int)c.rng.below(6);
        int total = 0;
        for (int k = 0; k < 6; ++k) {
            const uint32_t base = 0x006820C8 + 16u * (uint32_t)k;
            sc.setG<uint32_t>(base, k < L ? (uint32_t)(uintptr_t)(seg[k % 5] + 0x400) : 0u);
            const int cnt = (int)c.rng.below(5);
            sc.setG<int>(base + 4, cnt);
            if (k < L) total += cnt;
        }
        int index;
        switch (c.rng.below(4)) {
            case 0: index = -(int)c.rng.below(8); break;
            case 1: index = (int)c.rng.below(total + 3); break;
            case 2: index = total + (int)c.rng.below(4); break;
            default: index = (int)c.rng.below(14); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(index); }, [&] { return h2::impl::FUN_0040b570(nullptr, nullptr, index); });
    }
}
