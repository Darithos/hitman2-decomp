// Differential test: ZShotActivate_Init (0x004B7920) against the original code. The callee 0x004B7930 (__thiscall, one stack argument = the SECOND argument of the function, RET 4) is mocked at its
// call site 0x004B7925 with a random full EAX; EAX = that result, logged `this` and the stream argument must match.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZShotActivate_Init.cpp"

LAB_TEST(0x004B7920, 13, ZShotActivate_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004B7920;
    lab::CallMocks cm;
    cm.mock(0x004B7930, (void*)&lab::MockU32<0x004B7930, uint32_t>::fn);
    cm.sites({0x004B7925});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZShotActivate_Init(self, nullptr, a, b); });
    }
}
