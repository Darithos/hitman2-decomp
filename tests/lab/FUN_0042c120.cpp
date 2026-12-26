// Differential test: FUN_0042c120 (0x0042C120) against the original code: a TRUE REGISTER function (ECX = object, EDX = argument, no stack argument, plain RET).
// Null ECX returns 0 without calling; otherwise 0x00472250 (__thiscall, one stack argument, RET 4) is mocked at its call site 0x0042C125 (logs ECX and the argument, returns a random EAX).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0042c120.cpp"

LAB_TEST(0x0042C120, 14, FUN_0042c120) {
    typedef uint32_t(__fastcall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042C120;
    lab::CallMocks cm;
    cm.mock(0x00472250, (void*)&lab::MockU32<0x00472250, uint32_t>::fn);
    cm.sites({0x0042C125});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const s = (c.rng.below(4) == 0) ? nullptr : (void*)self;
        const uint32_t edx = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(s, edx); }, [&] { return h2::impl::FUN_0042c120(s, edx); });
    }
}
