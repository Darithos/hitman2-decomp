// Differential test: FUN_005675b0 (0x005675B0): [0x006B5884] = 0 (declared global, randomised before each run), EAX untouched (EaxThunk + entryEax).
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005675b0.cpp"

LAB_TEST(0x005675B0, 11, FUN_005675b0) {
    typedef uint32_t(__cdecl * Fn)();
    lab::EaxThunk th(0x005675B0);
    const Fn original = th.as<Fn>();
    lab::Scene sc;
    sc.global(0x006B5884, 4);
    for (int i = 0; i < 3000; ++i) {
        sc.randomizeGlobals(c.rng);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_005675b0(nullptr, k); });
    }
}
