// Differential test: FUN_005de070 (0x005DE070): ECX = range A {begin,end}, EDX = range B (true register convention, plain RET). memcmp 0x006191A0 (site 0x005DE09D) is a __cdecl
// 3-argument mock returning 0 one time in three, else a random value; lengths are chosen equal, shorter, longer and negative (end < begin) so every branch is driven.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005de070.cpp"

namespace {
uint32_t __cdecl T5DE070Cmp(uint32_t a, uint32_t b, uint32_t n) {
    lab::rec(0x006191A0, nullptr, a, b, n);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? 0u : r;
}
} // namespace

LAB_TEST(0x005DE070, 103, FUN_005de070) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x005DE070;
    lab::CallMocks cm;
    cm.mock(0x006191A0, (void*)&T5DE070Cmp);
    cm.sites({0x005DE09D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t a[8];
    alignas(16) uint8_t b[8];
    lab::Scene sc;
    sc.add(a, sizeof a);
    sc.add(b, sizeof b);
    for (int i = 0; i < 4000; ++i) {
        const uint32_t pa = c.rng.u32(), pb = c.rng.u32();
        uint32_t la, lb;
        switch (c.rng.below(5)) {
            case 0: la = lb = c.rng.below(20); break;
            case 1: la = c.rng.below(20); lb = la + 1 + c.rng.below(5); break;
            case 2: lb = c.rng.below(20); la = lb + 1 + c.rng.below(5); break;
            case 3: la = c.rng.u32(); lb = c.rng.u32(); break;
            default: la = (uint32_t)-(int32_t)c.rng.below(5); lb = c.rng.below(5); break;
        }
        h2::wr<uint32_t>(a, 0, pa); h2::wr<uint32_t>(a, 4, pa + la);
        h2::wr<uint32_t>(b, 0, pb); h2::wr<uint32_t>(b, 4, pb + lb);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b); }, [&] { return h2::impl::FUN_005de070(a, b); });
    }
}
