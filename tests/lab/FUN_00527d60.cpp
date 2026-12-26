// Differential test: FUN_00527d60 (0x00527D60, constructor) against the original code. The parent constructor 0x00527730 is mocked (__thiscall, RET 0x14: the mock logs
// ECX and its 5 arguments); the stored fields and the vtable are compared as post-state of the object block, EAX = this in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00527d60.cpp"

LAB_TEST(0x00527D60, 47, FUN_00527d60) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00527D60;
    lab::CallMocks cm;
    cm.mock(0x00527730, (void*)&lab::MockU32<0x00527730, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00527D7E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        const uint32_t a3 = c.rng.u32();
        const uint32_t a4 = c.rng.u32();
        const uint32_t a5 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4, a5); }, [&] { return h2::impl::FUN_00527d60(self, nullptr, a1, a2, a3, a4, a5); });
    }
}
