// Differential test: thunk_FUN_005c0330 (0x005C0250) against the original code: `jmp 0x005C0330` (tail call, E9 site 0x005C0250).
//   0x005C0330 is mocked (the E9 site is rewritten to the mock) as a __thiscall callee with 2 stack argument(s) (RET 8); the mock logs ECX and both arguments; its scripted result is the
//   result of thunk_FUN_005c0330 (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/thunk_FUN_005c0330.cpp"

LAB_TEST(0x005C0250, 5, thunk_FUN_005c0330) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005C0250;
    lab::CallMocks cm;
    cm.mock(0x005C0330, (void*)&lab::MockU32<0x005C0330, uint32_t, uint32_t>::fn);
    cm.sites({0x005C0250});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::thunk_FUN_005c0330(self, nullptr, a1, a2); });
    }
}
