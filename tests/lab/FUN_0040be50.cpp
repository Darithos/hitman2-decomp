// Differential test: FUN_0040be50 (0x0040BE50) against the original code. __fastcall(ECX, EDX) + four stack arguments (RET 0x10); six globals written; EAX = the last stack argument.
#include "lab.h"
#include "../../src/engine/FUN_0040be50.cpp"

LAB_TEST(0x0040BE50, 53, FUN_0040be50) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0040BE50;
    lab::Scene sc;
    sc.global(0x006A5A90, 4);
    sc.global(0x00683458, 4);
    sc.global(0x006A5A94, 4);
    sc.global(0x0068345C, 4);
    sc.global(0x006A5A98, 4);
    sc.global(0x00683460, 4);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), cc = c.rng.u32(), d = lab::specialF32(c.rng), e = c.rng.u32(), f = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b, cc, d, e, f); }, [&] { return h2::impl::FUN_0040be50(a, b, cc, d, e, f); });
    }
}
