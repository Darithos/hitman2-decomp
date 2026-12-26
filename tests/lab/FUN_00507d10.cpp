// Differential test: FUN_00507d10 (0x00507D10, `push a1 ; push 0 ; call 0x00507D20 ; ret 4`) against the original code. The worker 0x00507D20 (__thiscall, TWO stack arguments, RET 8;
// the log records ECX and both arguments, in order: 0 then a1) is mocked at its call site 0x00507D17 and returns a random full EAX, which must come back unchanged (the worker writes all of
// EAX on every path: tools/audit_callee_eax.py).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00507d10.cpp"

LAB_TEST(0x00507D10, 15, FUN_00507d10) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00507D10;
    lab::CallMocks cm;
    cm.mock(0x00507D20, (void*)&lab::MockU32<0x00507D20, uint32_t, uint32_t>::fn);
    cm.sites({0x00507D17});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_00507d10(self, nullptr, a1); });
    }
}
