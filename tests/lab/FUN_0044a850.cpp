// Differential test: FUN_0044a850 (0x0044A850) against the original code. __stdcall free function (code), RET 4; no calls, no globals. The jump table (0x0044A8F0, six entries) is driven for every
// move 0..5, the default (6, 7: `cmp ecx,5 ; ja`) too. The codes are generated three ways: random 32-bit values, random-walk sequences that stay inside the 3x3x3 grid for all ten moves (so the loop
// runs to its count of ten), and sequences that leave the grid at a random step through each of the six bounds. EAX (the cell mask) is compared in full.
// cov_waiver: the `or eax,-1` at 0x0044A8E8 is unreachable (the first move from the centre always stays in the grid, so the mask has a bit before the loop can exit).
#include "lab.h"
#include "../../src/engine/FUN_0044a850.cpp"

LAB_TEST(0x0044A850, 159, FUN_0044a850) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x0044A850;
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 6000; ++i) {
        uint32_t code = 0;
        switch (c.rng.below(3)) {
            case 0: code = c.rng.u32(); break;
            case 1: {                                                 // a walk that stays inside the grid
                int p[3] = {1, 1, 1};
                for (int n = 0; n < 10; ++n) {
                    uint32_t m;
                    for (;;) {
                        m = c.rng.below(8);
                        int q[3] = {p[0], p[1], p[2]};
                        if (m < 6) q[m / 2] += (m & 1) ? -1 : 1;
                        if (q[0] >= 0 && q[0] <= 2 && q[1] >= 0 && q[1] <= 2 && q[2] >= 0 && q[2] <= 2) { p[0] = q[0]; p[1] = q[1]; p[2] = q[2]; break; }
                    }
                    code |= m << (3 * n);
                }
                break;
            }
            default: {                                                // a walk that leaves the grid at step `k`
                const uint32_t k = c.rng.below(10);
                int p[3] = {1, 1, 1};
                for (uint32_t n = 0; n < 10; ++n) {
                    uint32_t m = c.rng.below(8);
                    if (n == k) {                                     // force an exit through a random bound if the walker is on an edge
                        for (int tries = 0; tries < 20; ++tries) {
                            m = c.rng.below(6);
                            int q = p[m / 2] + ((m & 1) ? -1 : 1);
                            if (q < 0 || q > 2) break;
                        }
                    }
                    int q[3] = {p[0], p[1], p[2]};
                    if (m < 6) q[m / 2] += (m & 1) ? -1 : 1;
                    if (q[0] >= 0 && q[0] <= 2 && q[1] >= 0 && q[1] <= 2 && q[2] >= 0 && q[2] <= 2) { p[0] = q[0]; p[1] = q[1]; p[2] = q[2]; }
                    code |= m << (3 * n);
                }
                break;
            }
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(code); }, [&] { return h2::impl::FUN_0044a850(nullptr, nullptr, code); });
    }
}
