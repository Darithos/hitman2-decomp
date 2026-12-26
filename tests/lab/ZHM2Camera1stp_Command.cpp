// Differential test: ZHM2Camera1stp_Command (0x004EC270, thiscall, two stack arguments). The base handler 0x004C4B00 (thiscall, RET 8) is mocked at the call site 0x004EC27A and logs ECX and both
// arguments (the order a1, a2 is checked by the log); EAX must be exactly 0.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZHM2Camera1stp_Command.cpp"

LAB_TEST(0x004EC270, 20, ZHM2Camera1stp_Command) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004EC270;
    lab::CallMocks cm;
    cm.mock(0x004C4B00, (void*)&lab::MockU32<0x004C4B00, uint32_t, uint32_t>::fn);
    cm.sites({0x004EC27A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZHM2Camera1stp_Command(self, nullptr, a1, a2); });
    }
}
