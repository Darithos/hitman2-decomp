// Differential test: CCutSequenceEvent_LoadInit (0x00493F50, __thiscall, one argument, RET 4) against the original code. 0x005C1330 (__thiscall: ECX = the cursor argument, no stack
// argument, plain RET, writes all of EAX on every path) is mocked: it logs ECX and returns a random value, which must be stored at this+0x72 and returned in EAX in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CCutSequenceEvent_LoadInit.cpp"

LAB_TEST(0x00493F50, 19, CCutSequenceEvent_LoadInit) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00493F50;
    lab::CallMocks cm;
    cm.mock(0x005C1330, (void*)&lab::MockU32<0x005C1330>::fn);
    cm.sites({0x00493F57});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x90];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const cursor = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cursor); }, [&] { return h2::impl::CCutSequenceEvent_LoadInit(self, nullptr, cursor); });
    }
}
