// Differential test: CStressMeter_Init (0x0055FA80) against the original code: `mov eax,[esp+8] ; push eax ; call 0x0055FA90 ; ret 8`. The callee (__thiscall, one stack argument,
// RET 4) is mocked and logs ECX and the argument; its random result must come back in full EAX. The two stack arguments are driven independently (only the second reaches the callee).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CStressMeter_Init.cpp"

LAB_TEST(0x0055FA80, 13, CStressMeter_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0055FA80;
    lab::CallMocks cm;
    cm.mock(0x0055FA90, (void*)&lab::MockU32<0x0055FA90, uint32_t>::fn);   // RET 4
    cm.sites({0x0055FA85});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1); }, [&] { return h2::impl::CStressMeter_Init(self, nullptr, a0, a1); });
    }
}
