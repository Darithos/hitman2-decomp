// Differential test: thunk_FUN_005277d0 (0x00527E50, `jmp 0x005277D0`) against the original code (tail call, E9 site 0x00527E50).
//   0x005277D0 is mocked (the E9 site is rewritten to the mock) as a __thiscall callee with 0 stack arguments; the mock logs ECX, its scripted result is the result of the thunk (full EAX compared).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/thunk_FUN_005277d0.cpp"

LAB_TEST(0x00527E50, 5, thunk_FUN_005277d0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00527E50;
    lab::CallMocks cm;
    cm.mock(0x005277D0, (void*)&lab::MockU32<0x005277D0>::fn);
    cm.sites({0x00527E50});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::thunk_FUN_005277d0(self, nullptr); });
    }
}
