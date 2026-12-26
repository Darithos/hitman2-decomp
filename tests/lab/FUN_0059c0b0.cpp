// Differential test: FUN_0059c0b0 (0x0059C0B0) against the original code. True register convention: the value is in ECX, plain RET, EAX = bit count (full EAX).
// Negative values are never driven (SAR never reaches 0: the original would hang).
#include "lab.h"
#include "../../src/engine/FUN_0059c0b0.cpp"

LAB_TEST(0x0059C0B0, 14, FUN_0059c0b0) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t);
    const Fn original = (Fn)0x0059C0B0;
    lab::Scene sc;
    for (int i = 0; i < 4000; ++i) {
        uint32_t v = c.rng.u32() & 0x7FFFFFFFu;
        switch (c.rng.below(6)) {
            case 0: v = 0; break;
            case 1: v = 1u << c.rng.below(31); break;
            case 2: v = (1u << c.rng.below(31)) - 1u; break;
            case 3: v &= 0xFFu; break;
            default: v >>= c.rng.below(31); break;
        }
        const uint32_t edx = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(v, edx); }, [&] { return h2::impl::FUN_0059c0b0(v, reinterpret_cast<void*>(static_cast<uintptr_t>(edx))); });
    }
}
