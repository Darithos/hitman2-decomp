// Differential test: FUN_0040bd40 (0x0040BD40) against the original code. __fastcall(ECX, EDX), no stack arguments. Globals 0x006A589C and 0x006A5890 are written.
// EAX is the caller's (never written by the original, not reproducible with EDX as an input): void, only the globals are compared.
#include "lab.h"
#include "../../src/engine/FUN_0040bd40.cpp"

LAB_TEST(0x0040BD40, 13, FUN_0040bd40) {
    typedef void(__fastcall * Fn)(uint32_t, uint32_t);
    const Fn original = (Fn)0x0040BD40;
    lab::Scene sc;
    sc.global(0x006A589C, 4);
    sc.global(0x006A5890, 4);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        const uint32_t a = c.rng.u32(), b = lab::specialF32(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { original(a, b); }, [&] { h2::impl::FUN_0040bd40(a, b); });
    }
}
