// Differential test: FUN_0049f490 (0x0049F490) against the original code (__thiscall, no stack argument, plain RET): `push 0x3DCCCCCD ; call 0x0049F300 ; ret` with ECX passed through.
// The callee (__thiscall, one stack argument, RET 4) is mocked at its call site 0x0049F495; the mock logs ECX and the argument and returns a random full EAX, which is the function's EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0049f490.cpp"

LAB_TEST(0x0049F490, 11, FUN_0049f490) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0049F490;
    lab::CallMocks cm;
    cm.mock(0x0049F300, (void*)&lab::MockU32<0x0049F300, uint32_t>::fn);
    cm.sites({0x0049F495});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::FUN_0049f490(self, nullptr); });
    }
}
