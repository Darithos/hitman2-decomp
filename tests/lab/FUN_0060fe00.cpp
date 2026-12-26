// Differential test: FUN_0060FE00 (0x0060FE00) against the original code. __stdcall, four stack arguments (RET 0x10: table a, source b, type, idx), no calls, no globals. The whole EAX is compared (the last value the path
// loads into EAX, or type - 2 on the default path). Every type that selects a case (2 / 4 / 16 / 32), the default entries around them (0, 1, 3, 5, 15, 17, 31, 33, huge) and the table counts 0 / 1 / 2 / 3 (3 = record 0 reused,
// no increment) are driven; the record region, the table count and the source are compared in the post-state.
#include "lab.h"
#include "../../src/engine/FUN_0060fe00.cpp"

LAB_TEST(0x0060FE00, 263, FUN_0060fe00) {
    typedef uint32_t(__stdcall * Fn)(void*, void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0060FE00;
    alignas(16) uint8_t a[0x10 + 0x48 * 3 + 0x10];
    alignas(16) uint8_t b[0x100];
    lab::Scene sc;
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    static const uint32_t kTypes[] = {2, 4, 16, 32, 0, 1, 3, 5, 15, 17, 31, 33, 0xFFFFFFFFu, 0x100, 6, 18, 30};
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, a, sizeof a);
        lab::fill(c.rng, b, sizeof b);
        lab::put32(a, 0, c.rng.below(4));
        const uint32_t type = c.rng.below(5) == 0 ? c.rng.u32() : kTypes[c.rng.below(sizeof kTypes / sizeof kTypes[0])];
        const uint32_t idx = c.rng.below(6);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b, type, idx); }, [&] { return h2::impl::FUN_0060fe00(nullptr, nullptr, a, b, type, idx); });
    }
}
