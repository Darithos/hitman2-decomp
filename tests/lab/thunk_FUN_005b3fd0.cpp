// Differential test: thunk_FUN_005b3fd0 (0x005B4070) against the original code: `jmp 0x005B3FD0` (tail call, E9 site 0x005B4070).
//   0x005B3FD0 is mocked (the E9 site is rewritten to the mock) as a __thiscall callee with NO stack argument (plain RET); the mock logs ECX; its scripted result is the result of
//   thunk_FUN_005b3fd0 (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/thunk_FUN_005b3fd0.cpp"

LAB_TEST(0x005B4070, 5, thunk_FUN_005b3fd0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005B4070;
    lab::CallMocks cm;
    cm.mock(0x005B3FD0, (void*)&lab::MockU32<0x005B3FD0>::fn);
    cm.sites({0x005B4070});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::thunk_FUN_005b3fd0(self, nullptr); });
    }
}
