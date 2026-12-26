// Differential test: FUN_0040be90 (0x0040BE90) against the original code. __fastcall(ECX, EDX) + one stack argument (RET 4); three globals written; EAX = the stack argument.
#include "lab.h"
#include "../../src/engine/FUN_0040be90.cpp"

LAB_TEST(0x0040BE90, 24, FUN_0040be90) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0040BE90;
    lab::Scene sc;
    sc.global(0x006A5A9C, 4);
    sc.global(0x006A5AA0, 4);
    sc.global(0x006A5AA4, 4);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b, cc); }, [&] { return h2::impl::FUN_0040be90(a, b, cc); });
    }
}
