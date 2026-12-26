// Differential test: CCutSequenceSound_Save (0x004944B0, __thiscall, stream argument, RET 4) against the original code. Two direct __thiscall callees, mocked:
// 0x004FF520 (the base Save, one stack argument, RET 4; the mock returns a junk EAX whose AL is 0 half of the time, so the early-return path (EAX = the callee's full EAX) and the
// continue path are both driven; the real callee always has AL = 1) and 0x0042BDC0 (ECX = the stream, one stack argument = the value read from this+0x108, RET 4; random result whose
// bits 8..31 must come back in EAX with AL forced to 1). The dword at this+0x108 is read after the first call.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CCutSequenceSound_Save.cpp"

LAB_TEST(0x004944B0, 44, CCutSequenceSound_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004944B0;
    lab::CallMocks cm;
    cm.mock(0x004FF520, (void*)&lab::MockBool<0x004FF520, uint32_t>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.sites({0x004944B9, 0x004944D0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const stream = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CCutSequenceSound_Save(self, nullptr, stream); });
    }
}
