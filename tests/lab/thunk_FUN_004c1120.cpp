// Differential test: thunk_FUN_004c1120 (0x004C1110) against the original code: `jmp 0x004C1120` (tail call, E9 site 0x004C1110).
//   0x004C1120 is mocked (the E9 site is rewritten to the mock) as a __thiscall callee with 0 stack argument(s); the mock logs ECX and every stack argument, so the test sees the `this`
//   and the arguments that reach the callee; its scripted result is the result of thunk_FUN_004c1120 (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/thunk_FUN_004c1120.cpp"

LAB_TEST(0x004C1110, 5, thunk_FUN_004c1120) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004C1110;
    lab::CallMocks cm;
    cm.mock(0x004C1120, (void*)&lab::MockU32<0x004C1120>::fn);
    cm.sites({0x004C1110});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::thunk_FUN_004c1120(self, nullptr); });
    }
}
