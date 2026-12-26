// Differential test: thunk_FUN_0044d140 (0x0044D130) against the original code: `jmp 0x0044D140` (tail call, E9 site 0x0044D130).
//   0x0044D140 is mocked (the E9 site is rewritten to the mock) as a __thiscall callee with 0 stack argument(s); the mock logs ECX and every stack argument, so the test sees the `this`
//   and the arguments that reach the callee; its scripted result is the result of thunk_FUN_0044d140 (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/thunk_FUN_0044d140.cpp"

LAB_TEST(0x0044D130, 5, thunk_FUN_0044d140) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044D130;
    lab::CallMocks cm;
    cm.mock(0x0044D140, (void*)&lab::MockU32<0x0044D140>::fn);
    cm.sites({0x0044D130});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::thunk_FUN_0044d140(self, nullptr); });
    }
}
