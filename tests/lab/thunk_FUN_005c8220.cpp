// Differential test: thunk_FUN_005c8220 (0x005C82D0) against the original code: `jmp 0x005C8220` (tail call, E9 site 0x005C82D0).
//   0x005C8220 is mocked (the E9 site is rewritten to the mock) as a __thiscall callee with 3 stack argument(s) (RET 0xC); the mock logs ECX and every argument; its scripted result is the
//   result of thunk_FUN_005c8220 (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/thunk_FUN_005c8220.cpp"

LAB_TEST(0x005C82D0, 5, thunk_FUN_005c8220) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x005C82D0;
    lab::CallMocks cm;
    cm.mock(0x005C8220, (void*)&lab::MockU32<0x005C8220, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005C82D0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        const uint32_t a2 = c.rng.u32();
        const uint32_t a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::thunk_FUN_005c8220(self, nullptr, a1, a2, a3); });
    }
}
