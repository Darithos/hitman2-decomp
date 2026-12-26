// Differential test: FUN_005dd660 (0x005DD660, true register convention: ECX = the new node x, EDX = the root cell; plain RET) against the
// original code. Each case builds a random binary search tree of 1..14 packed 13-byte nodes (+0 colour, +1 parent, +5 left, +9 right) in one
// arena block by plain BST insertion of random keys, with random colours (root black, the precondition that makes the fix-up terminate on
// arbitrary colourings) and x = the last inserted node (a leaf); 1 node = the x == root path. Every recolour / rotation / root-update path is
// reached by the random shapes. The post-state (arena + root cell) is compared. EAX is NOT compared: the function is `void` (the x == root
// path leaves the caller's EAX, the others the root; none of the six callers reads EAX, see the source header): both lambdas return 0.
#include "lab.h"
#include "../../src/engine/FUN_005dd660.cpp"

namespace {
alignas(16) uint8_t kD660_Ar[14 * 13 + 3], kD660_Cell[8];
} // namespace

LAB_TEST(0x005DD660, 417, FUN_005dd660) {
    typedef void(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)(uintptr_t)0x005DD660;
    lab::Scene sc;
    sc.add(kD660_Ar, sizeof kD660_Ar);
    sc.add(kD660_Cell, sizeof kD660_Cell);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, kD660_Ar, sizeof kD660_Ar);
        lab::fill(c.rng, kD660_Cell, sizeof kD660_Cell);
        const int n = 1 + (int)c.rng.below(14);
        uint32_t key[14];
        uint8_t* node[14];
        for (int k = 0; k < n; ++k) {
            uint8_t* m = kD660_Ar + k * 13;
            node[k] = m;
            key[k] = c.rng.below(1000);
            m[0] = (uint8_t)(c.rng.below(2));
            lab::put32(m, 1, 0);
            lab::put32(m, 5, 0);
            lab::put32(m, 9, 0);
            if (k == 0) {
                m[0] = 1;
                continue;
            }
            uint8_t* cur = node[0];
            int ci = 0;
            for (;;) {
                const int off = key[k] < key[ci] ? 5 : 9;
                uint8_t* nx = (uint8_t*)(uintptr_t)lab::get32(cur, off);
                if (!nx) {
                    lab::putp(cur, off, m);
                    lab::putp(m, 1, cur);
                    break;
                }
                cur = nx;
                ci = (int)((nx - kD660_Ar) / 13);
            }
        }
        lab::putp(kD660_Cell, 0, node[0]);
        uint8_t* x = node[n - 1];
        lab::Both(c, sc, c.rng.u32(), [&] { original(x, kD660_Cell); return 0u; },
                  [&] { h2::impl::FUN_005dd660(x, kD660_Cell); return 0u; });
    }
}
