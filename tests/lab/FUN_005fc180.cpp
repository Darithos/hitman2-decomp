// Differential test: FUN_005fc180 (0x005FC180) against the original code: a __stdcall free function, three stack arguments (RET 0xC), no ECX read. ECX / EDX are garbage on purpose.
// Drives a == b, a above / below b, step below / equal / above the gap, negative values, steps, and 32-bit overflowing differences (signed wrap), plus random values.
#include "lab.h"
#include "../../src/engine/FUN_005fc180.cpp"

LAB_TEST(0x005FC180, 50, FUN_005fc180) {
    typedef uint32_t(__stdcall * Fn)(int32_t, int32_t, int32_t);
    const Fn original = (Fn)0x005FC180;
    lab::Scene sc;
    alignas(16) uint8_t dummy[16];
    sc.add(dummy, sizeof dummy);
    static const int32_t k[] = {0, 1, -1, 2, -2, 100, -100, 0x7FFFFFFF, (int32_t)0x80000000, 0x40000000, (int32_t)0xC0000000, 0x7FFFFFFE, (int32_t)0x80000001};
    const int nk = (int)(sizeof k / sizeof k[0]);
    for (int i = 0; i < 6000; ++i) {
        int32_t a, b, s;
        switch (i % 5) {
            case 0: a = k[c.rng.below(nk)]; b = k[c.rng.below(nk)]; s = k[c.rng.below(nk)]; break;
            case 1: a = (int32_t)c.rng.u32(); b = (int32_t)c.rng.u32(); s = (int32_t)c.rng.u32(); break;
            case 2: b = (int32_t)(c.rng.u32() % 2001) - 1000; a = b + (int32_t)(c.rng.u32() % 41) - 20; s = (int32_t)(c.rng.u32() % 41) - 20; break;   // near each other: the step equals / straddles the gap
            case 3: b = (int32_t)c.rng.u32(); a = b; s = (int32_t)c.rng.u32(); break;
            default: b = k[c.rng.below(nk)]; a = b + (int32_t)(c.rng.u32() % 5) - 2; s = (int32_t)(c.rng.u32() % 5) - 2; break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b, s); }, [&] { return h2::impl::FUN_005fc180(nullptr, nullptr, a, b, s); });
    }
}
