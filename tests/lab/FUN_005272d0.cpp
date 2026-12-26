// Differential test: FUN_005272d0 (0x005272D0, constructor) against the original code. The parent constructor 0x00527EC0 is mocked (__thiscall, RET 0x4: the mock logs
// ECX and its 1 argument); the stored fields and the vtable are compared as post-state of the object block, EAX = this in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005272d0.cpp"

LAB_TEST(0x005272D0, 25, FUN_005272d0) {
    typedef void*(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005272D0;
    lab::CallMocks cm;
    cm.mock(0x00527EC0, (void*)&lab::MockU32<0x00527EC0, uint32_t>::fn);
    cm.sites({0x005272D8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_005272d0(self, nullptr, a1); });
    }
}
