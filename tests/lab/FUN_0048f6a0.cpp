// Differential test: FUN_0048f6a0 (0x0048F6A0, a bare `RET`: empty atexit wrapper) against the original code. The original is entered with a chosen EAX (lab::EaxThunk,
// plain cdecl call, no argument); the same value is passed as `entryEax`, our version gets a random ECX (not an input). Full EAX compared.
#include "lab.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_0048f6a0.cpp"

LAB_TEST(0x0048F6A0, 1, FUN_0048f6a0) {
    typedef uint32_t(__cdecl * Fn)();
    lab::EaxThunk th(0x0048F6A0);
    const Fn original = th.as<Fn>();
    alignas(16) uint8_t blk[0x20];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    static const uint32_t special[] = {0u, 1u, 0xFFFFFFFFu, 0x80000000u, 0x000000FFu};
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        const uint32_t k = (i % 5 == 0) ? special[(i / 5) % 5] : c.rng.u32();   // the caller's EAX on entry
        void* junkEcx = (void*)(uintptr_t)c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_0048f6a0(junkEcx, k); });
    }
}
