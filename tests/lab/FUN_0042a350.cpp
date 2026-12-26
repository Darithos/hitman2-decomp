// Differential test: FUN_0042a350 (0x0042A350) against the original code. __stdcall, one stack argument (RET 4), returned unchanged in full EAX; ECX is not read (random ECX on both sides).
#include "lab.h"
#include "../../src/engine/FUN_0042a350.cpp"

LAB_TEST(0x0042A350, 7, FUN_0042a350) {
    typedef uint32_t(__stdcall * Fn)(uint32_t);
    const Fn original = (Fn)0x0042A350;
    lab::Scene sc;
    for (int i = 0; i < 3000; ++i) {
        const uint32_t a = (c.rng.below(4) == 0) ? lab::specialF32(c.rng) : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a); }, [&] { return h2::impl::FUN_0042a350(nullptr, nullptr, a); });
    }
}
