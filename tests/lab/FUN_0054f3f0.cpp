// Differential test: FUN_0054f3f0 (0x0054F3F0, __thiscall, two stack arguments, RET 8) against the original code. Direct callees mocked (logging ECX and the arguments): 0x0054BD70 (two stack
// arguments, RET 8, site 0x0054F3FE), 0x0054F3A0 (one stack argument, RET 4, site 0x0054F406), 0x0054BEC0 (no stack argument, RET 0, site 0x0054F41A; its random result is the function's
// EAX, compared in full). The child object at this+0x6E has a mock vtable with slot 48 (`call [edx+0xC0]`, one stack argument = 1, RET 4); its result is dead.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0054f3f0.cpp"

LAB_TEST(0x0054F3F0, 52, FUN_0054f3f0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0054F3F0;
    lab::MockVT cvt;
    cvt.set(48, (void*)&lab::MockU32<48, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x0054BD70, (void*)&lab::MockU32<0x0054BD70, uint32_t, uint32_t>::fn);
    cm.mock(0x0054F3A0, (void*)&lab::MockU32<0x0054F3A0, uint32_t>::fn);
    cm.mock(0x0054BEC0, (void*)&lab::MockU32<0x0054BEC0>::fn);
    cm.sites({0x0054F3FE, 0x0054F406, 0x0054F41A});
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
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::FUN_0054f3f0(self, nullptr, a, b); });
    }
}
