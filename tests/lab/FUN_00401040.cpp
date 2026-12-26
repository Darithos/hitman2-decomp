// Differential test: FUN_00401040 (0x00401040) against the original code: `xor eax,eax ; inc eax ; ret` (no argument, ECX/EDX not read). The full EAX (exactly 1) is compared; ECX/EDX are
// garbage on purpose and the mock block must stay untouched.
#include "lab.h"
#include "../../src/engine/FUN_00401040.cpp"

LAB_TEST(0x00401040, 4, FUN_00401040) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x00401040;
    alignas(16) uint8_t dummy[0x10];
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, dummy, sizeof dummy);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_00401040(); });
    }
}
