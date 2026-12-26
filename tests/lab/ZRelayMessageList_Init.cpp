// Differential test: ZRelayMessageList_Init (0x004A1740) against the original code. The callee 0x004A16B0 (__thiscall, one stack argument = the SECOND argument of the function, RET 4) is mocked at its
// call site 0x004A1745 with a random full EAX; EAX = that result, logged `this` and the stream argument must match.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZRelayMessageList_Init.cpp"

LAB_TEST(0x004A1740, 13, ZRelayMessageList_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004A1740;
    lab::CallMocks cm;
    cm.mock(0x004A16B0, (void*)&lab::MockU32<0x004A16B0, uint32_t>::fn);
    cm.sites({0x004A1745});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZRelayMessageList_Init(self, nullptr, a, b); });
    }
}
