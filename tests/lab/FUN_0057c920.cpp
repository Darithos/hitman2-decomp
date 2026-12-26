// Differential test: FUN_0057c920 (0x0057C920, 8 bytes, __thiscall + one unread stack argument, RET 4): `call 0x0057C840 ; ret 4`. RemoveText (__thiscall, no stack argument, RET 0) is mocked with
// MockU32 (logs ECX = this, returns a scripted full EAX); the result of the call is EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0057c920.cpp"

LAB_TEST(0x0057C920, 8, FUN_0057c920) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0057C920;
    lab::CallMocks cm;
    cm.mock(0x0057C840, (void*)&lab::MockU32<0x0057C840>::fn);
    cm.sites({0x0057C920});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[2][0x20];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::FUN_0057c920(self, nullptr, a); });
    }
}
