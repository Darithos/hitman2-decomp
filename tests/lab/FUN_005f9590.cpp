// Differential test: FUN_005f9590 (0x005F9590, handle pool initialiser) against the original code (__thiscall, no argument, plain RET; EAX = 0x7FF). A 0x4010-byte pool is filled with random bytes
// first, so every one of the 0x7FE entries written, the two header dwords and the terminating entry are compared byte for byte, and the bytes the function must NOT touch stay equal.
// The original is single-stepped (about 12,000 instructions per run), so the iteration count is lower than the usual 3000.
#include "lab.h"
#include "../../src/engine/FUN_005f9590.cpp"

LAB_TEST(0x005F9590, 49, FUN_005f9590) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005F9590;
    static uint8_t pool[0x4010];
    lab::Scene sc;
    sc.add(pool, sizeof pool);
    for (int i = 0; i < 300; ++i) {
        lab::fill(c.rng, pool, sizeof pool);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(pool); }, [&] { return h2::impl::FUN_005f9590(pool, nullptr); });
    }
}
