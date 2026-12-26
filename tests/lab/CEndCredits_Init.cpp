// Differential test: CEndCredits_Init (0x00551220) against the original code. The two direct callees are mocked (0x0054BD70 RET 8, 0x00551110 RET 4; each logs ECX and its arguments;
// 0x00551110 returns a random full EAX): the log shows the order and the argument pairing (a1, a2 / a2), EAX = the last callee's result is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CEndCredits_Init.cpp"

LAB_TEST(0x00551220, 32, CEndCredits_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00551220;
    lab::CallMocks cm;
    cm.mock(0x0054BD70, (void*)&lab::MockU32<0x0054BD70, uint32_t, uint32_t>::fn);
    cm.mock(0x00551110, (void*)&lab::MockU32<0x00551110, uint32_t>::fn);
    cm.sites({0x0055122E, 0x00551236});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::CEndCredits_Init(self, nullptr, a1, a2); });
    }
}
