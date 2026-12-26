// Differential test: FUN_004c3ed0 (0x004C3ED0) against the original code. True register convention: ECX = value, EDX = rotate count (only the low 5 bits count); EAX = the rotated value.
#include "lab.h"
#include "../../src/engine/FUN_004c3ed0.cpp"

LAB_TEST(0x004C3ED0, 10, FUN_004c3ed0) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t);
    const Fn original = (Fn)0x004C3ED0;
    lab::Scene sc;
    for (int i = 0; i < 4000; ++i) {
        uint32_t a = c.rng.u32(), b = c.rng.u32();
        switch (i & 7) {
            case 0: b = 0; break;
            case 1: b = 32; break;                 // 32 & 31 = 0
            case 2: b = 31; break;
            case 3: b = 0xFFFFFFE1u; break;        // high bits set, low 5 bits = 1
            case 4: a = 0x80000001u; b = (uint32_t)(i & 63); break;
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b); }, [&] { return h2::impl::FUN_004c3ed0(a, b); });
    }
}
