// Differential test: FUN_005216a0 (0x005216A0, RET 0xC) against the original code. The callee 0x005216D0 (__thiscall, plain RET) is mocked (logs ECX); the stores of the three arguments
// (note the a1 / a2 swap), the cleared dword +0xC and the cleared byte +0x10 go through the post-state; EAX = this is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005216a0.cpp"

LAB_TEST(0x005216A0, 44, FUN_005216a0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005216A0;
    lab::CallMocks cm;
    cm.mock(0x005216D0, (void*)&lab::MockU32<0x005216D0>::fn);
    cm.sites({0x005216C1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::FUN_005216a0(self, nullptr, a1, a2, a3); });
    }
}
