// Differential test: FUN_00409130 (0x00409130) against the original code. Global fixture: the 16-byte-stride action table 0x006820C0.. (10 entries declared = 0xA0 bytes): random fields, n non-zero keys
// (+8 of each entry) followed by a zero key, n = 0..8 (n = 0: the early exit, EAX = 0). EAX = the sum of the count fields (+0xC).
#include "lab.h"
#include "../../src/engine/FUN_00409130.cpp"

LAB_TEST(0x00409130, 31, FUN_00409130) {
    typedef uint32_t(__thiscall * Fn)();
    const Fn original = (Fn)0x00409130;
    lab::Scene sc;
    sc.global(0x006820C0, 0xA0);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        const uint32_t n = c.rng.below(9);
        for (uint32_t k = 0; k < 10; ++k) {
            const uint32_t key = c.rng.u32() | 1u;
            sc.setG<uint32_t>(0x006820C8 + 16 * k, k == n ? 0u : key);
            if (c.rng.below(3) == 0) sc.setG<uint32_t>(0x006820CC + 16 * k, c.rng.below(100));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00409130(nullptr, nullptr); });
    }
}
