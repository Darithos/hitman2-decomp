// Differential test: thunk_FUN_005c8f30 (0x005C8DA0) against the original code: `jmp 0x005C8F30` (tail call, E9 site 0x005C8DA0).
//   0x005C8F30 is mocked (the E9 site is rewritten to the mock) as a __thiscall callee with 3 stack argument(s); the mock logs ECX and every stack argument, so the test sees the `this`
//   and the arguments that reach the callee; its scripted result is the result of thunk_FUN_005c8f30 (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/thunk_FUN_005c8f30.cpp"

LAB_TEST(0x005C8DA0, 5, thunk_FUN_005c8f30) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005C8DA0;
    lab::CallMocks cm;
    cm.mock(0x005C8F30, (void*)&lab::MockU32<0x005C8F30, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005C8DA0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        const uint32_t a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::thunk_FUN_005c8f30(self, nullptr, a1, a2, a3); });
    }
}
