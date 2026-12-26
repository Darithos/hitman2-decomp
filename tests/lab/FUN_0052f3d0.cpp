// Differential test: FUN_0052f3d0 (0x0052F3D0, RET 4, no ECX). The string compare 0x00619100 (__cdecl, 3 arguments, plain RET; site 0x0052F3DD) is mocked: it logs its three arguments and returns
// 0 about half of the time (then the string is edited: drop of the 5th character), else a random non-zero value that must reach EAX. The string buffer is random bytes with a terminator placed at a
// random position (including positions < 4 so the s[-1] store is driven); the buffer is embedded in a larger block so s[-1] stays inside the Scene region. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0052f3d0.cpp"

namespace {
uint32_t __cdecl soi_f3d0_M(const char* a, const char* b, uint32_t n) {
    lab::rec(0x00619100, nullptr, (uint32_t)(uintptr_t)a, (uint32_t)(uintptr_t)b, n);
    const uint32_t r = lab::ret32();
    return (r & 1u) ? 0u : (r | 2u);
}
} // namespace

LAB_TEST(0x0052F3D0, 79, FUN_0052f3d0) {
    typedef uint32_t(__stdcall * Fn)(char*);
    const Fn original = (Fn)0x0052F3D0;
    lab::CallMocks cm;
    cm.mock(0x00619100, (void*)&soi_f3d0_M);
    cm.sites({0x0052F3DD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[96];
    char* const s = reinterpret_cast<char*>(blk + 16);
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        for (int k = 16; k < 80; ++k) if (blk[k] == 0) blk[k] = 0x41;          // no accidental terminators
        uint32_t len = c.rng.below(60);
        if (i % 7 == 0) len = c.rng.below(8);                                  // short strings (including length < 4)
        if (i % 11 == 0) len = 0;
        blk[80] = 0;
        blk[16 + len] = 0;
        const uint32_t pad = c.rng.below(4);
        if (pad == 0 && len + 1 < 60) blk[16 + len + 1] = 0;                   // a second zero right behind the terminator
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s); }, [&] { return h2::impl::FUN_0052f3d0(nullptr, nullptr, s); });
    }
}
