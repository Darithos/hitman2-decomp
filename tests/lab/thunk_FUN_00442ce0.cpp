// Differential test: thunk_FUN_00442ce0 (0x0043A2E0) against the original code: `jmp 0x00442CE0` (tail call, E9 site 0x0043A2E0).
//   0x00442CE0 is mocked (the E9 site is rewritten to the mock) as a __thiscall callee with 1 stack argument(s); the mock logs ECX and every stack argument, so the test sees the `this`
//   and the arguments that reach the callee; its scripted result is the result of thunk_FUN_00442ce0 (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/thunk_FUN_00442ce0.cpp"

LAB_TEST(0x0043A2E0, 5, thunk_FUN_00442ce0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0043A2E0;
    lab::CallMocks cm;
    cm.mock(0x00442CE0, (void*)&lab::MockU32<0x00442CE0, uint32_t>::fn);
    cm.sites({0x0043A2E0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::thunk_FUN_00442ce0(self, nullptr, a1); });
    }
}
