// Differential test: thunk_FUN_00455700 (0x0044EE60) against the original code: `jmp 0x00455700` (tail call, E9 site 0x0044EE60).
//   0x00455700 is mocked (the E9 site is rewritten to the mock) as a __thiscall callee with 0 stack argument(s); the mock logs ECX and every stack argument, so the test sees the `this`
//   and the arguments that reach the callee; its scripted result is the result of thunk_FUN_00455700 (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/thunk_FUN_00455700.cpp"

LAB_TEST(0x0044EE60, 5, thunk_FUN_00455700) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044EE60;
    lab::CallMocks cm;
    cm.mock(0x00455700, (void*)&lab::MockU32<0x00455700>::fn);
    cm.sites({0x0044EE60});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::thunk_FUN_00455700(self, nullptr); });
    }
}
