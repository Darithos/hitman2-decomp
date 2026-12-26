// Differential test: CDifficultyMenu_Init (0x0054DBA0, __thiscall, two stack arguments, RET 8) against the original code. Direct callees mocked (logging ECX and the arguments):
// 0x0054BD70 (two stack arguments, RET 8, site 0x0054DBAF) and 0x0054BEC0 (no stack argument, RET 0, site 0x0054DBC3; its random result is the function's EAX, compared in full). The child
// object at this+0x6E has a mock vtable with slot 48 (`call [edx+0xC0]`, one stack argument = 1, RET 4); its result is dead. The call log checks the order and every argument.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/CDifficultyMenu_Init.cpp"

LAB_TEST(0x0054DBA0, 44, CDifficultyMenu_Init) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0054DBA0;
    lab::MockVT cvt;
    cvt.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x0054BD70, (void*)&lab::MockU32<0x0054BD70, uint32_t, uint32_t>::fn);
    cm.mock(0x0054BEC0, (void*)&lab::MockU32<0x0054BEC0>::fn);
    cm.sites({0x0054DBAF, 0x0054DBC3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t child[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(child, sizeof child);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, child, sizeof child);
        lab::putp(self, 0x6E, child);
        lab::putp(child, 0, cvt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::CDifficultyMenu_Init(self, nullptr, a, b); });
    }
}
