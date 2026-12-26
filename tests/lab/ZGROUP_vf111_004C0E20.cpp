// Differential test: ZGROUP_vf111_004C0E20 (0x004C0E20) against the original code. The function is a bare `jmp 0x0042F6E0` (a TAIL CALL, kind tailjmp):
// the jump site is rewritten to a mock (tests/lab/callmock.h) that logs ECX + the one stack argument and returns a scripted EAX; EAX and the call log are compared.
// The callee chain (0x0042F6E0 -> 0x0043F960 -> 0x0043C870 -> virtual slot 19, RET 4 in every class: 0x0043BEA0 / 0x005AE2A0) pops exactly one argument.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGROUP_vf111_004C0E20.cpp"

LAB_TEST(0x004C0E20, 5, ZGROUP_vf111_004C0E20) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004C0E20;
    lab::CallMocks cm;
    cm.mock(0x0042F6E0, (void*)&lab::MockU32<0x0042F6E0, uint32_t>::fn);          // __thiscall callee, 1 stack arg, scripted EAX
    cm.sites({0x004C0E20});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZGROUP_vf111_004C0E20(self, nullptr, a1); });
    }
}
