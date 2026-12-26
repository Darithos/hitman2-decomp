// Differential test: FUN_005d5270 (0x005D5270) against the original code: `r = 0x005DC730(this->[0xC]->[4], a1, a2, 0, 0) ; if (a3 && r) r->[0x1A] = a3 ; return r`.
//  * 0x005DC730 (a thunk into loadProcess 0x005D73D0: reads ECX, FOUR stack arguments, `RET 0x10`) is mocked at its call site 0x005D5284 by a __thiscall mock with four stack arguments that
//    logs ECX (the re-targeted object) and all four arguments, and returns a pointer to one of two result blocks or NULL (the real callee writes the full EAX on its only path).
//  * a3 is zero a quarter of the time. The result blocks are Scene regions, so the store of a3 at result+0x1A (an unaligned dword) is compared in the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005d5270.cpp"

LAB_TEST(0x005D5270, 43, FUN_005d5270) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005D5270;
    lab::CallMocks cm;
    cm.mock(0x005DC730, (void*)&lab::MockPtr<0x005DC730, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005D5284});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t mid[0x40];
    alignas(16) uint8_t inner[0x40];
    alignas(16) uint8_t resA[0x40];
    alignas(16) uint8_t resB[0x40];
    lab::g_retPtrs = {resA, resB, nullptr};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(mid, sizeof mid);
    sc.add(inner, sizeof inner);
    sc.add(resA, sizeof resA);
    sc.add(resB, sizeof resB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, mid, sizeof mid);
        lab::fill(c.rng, inner, sizeof inner);
        lab::fill(c.rng, resA, sizeof resA);
        lab::fill(c.rng, resB, sizeof resB);
        lab::putp(self, 0xC, mid);
        lab::putp(mid, 4, inner);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        const uint32_t a3 = c.rng.below(4) == 0 ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_005d5270(self, nullptr, a1, a2, a3); });
    }
    lab::g_retPtrs.clear();
}
