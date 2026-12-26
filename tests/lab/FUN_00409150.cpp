// Differential test: FUN_00409150 (0x00409150) against the original code (__stdcall, RET 4, one key argument). Global fixture: the 16-byte-stride action table 0x006820C0.. (10 entries declared =
// 0xA0 bytes): n non-zero keys followed by a zero key, n = 0..8 (n = 0: early exit). The key is one of the table's keys (every position, duplicates included), 0, or random: EAX = 0x006820C0 + 16*i
// or 0.
#include "lab.h"
#include "../../src/engine/FUN_00409150.cpp"

LAB_TEST(0x00409150, 55, FUN_00409150) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x00409150;
    lab::Scene sc;
    sc.global(0x006820C0, 0xA0);
    for (int i = 0; i < 5000; ++i) {
        sc.randomizeGlobals(c.rng);
        const uint32_t n = c.rng.below(9);
        for (uint32_t k = 0; k < 10; ++k) {
            uint32_t key = c.rng.u32() | 1u;
            if (c.rng.below(6) == 0 && k > 0) key = sc.getG<uint32_t>(0x006820C8 + 16 * (k - 1));     // duplicate keys: the first match wins
            sc.setG<uint32_t>(0x006820C8 + 16 * k, k == n ? 0u : key);
        }
        uint32_t key;
        switch (c.rng.below(5)) {
            case 0: key = 0; break;
            case 1: key = c.rng.u32(); break;
            default: key = sc.getG<uint32_t>(0x006820C8 + 16 * c.rng.below(n + 1)); break;            // a key of the table (or the terminator = 0)
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(key); }, [&] { return h2::impl::FUN_00409150(nullptr, nullptr, key); });
    }
}
