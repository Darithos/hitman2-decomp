// Differential test: FUN_0059c1f0 (0x0059C1F0) against the original code. The direct call 0x0059C210 (__thiscall, RET 4) is mocked at its site 0x0059C1F8; EAX = this.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0059c1f0.cpp"

LAB_TEST(0x0059C1F0, 19, FUN_0059c1f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0059C1F0;
    lab::CallMocks cm;
    cm.mock(0x0059C210, (void*)&lab::MockU32<0x0059C210, uint32_t>::fn);
    cm.sites({0x0059C1F8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0059c1f0(self, nullptr, a); });
    }
}
