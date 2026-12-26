// Differential test: CCutSequenceMove_LoadInit (0x00496FB0, __thiscall, cursor argument, RET 4) against the original code. Three direct __thiscall callees on the CURSOR, mocked
// (they log ECX and their arguments, random results): 0x005C10C0 (one stack argument = this+0x74, RET 4), 0x005C1430 and 0x005C1530 (no stack argument, plain RET). The result of the
// first is dead, the second is stored as a dword at this+0x120, the third is stored as a WORD at this+0x72 (the neighbouring bytes must survive) and returned in full EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CCutSequenceMove_LoadInit.cpp"

LAB_TEST(0x00496FB0, 48, CCutSequenceMove_LoadInit) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00496FB0;
    lab::CallMocks cm;
    cm.mock(0x005C10C0, (void*)&lab::MockU32<0x005C10C0, uint32_t>::fn);
    cm.mock(0x005C1430, (void*)&lab::MockU32<0x005C1430>::fn);
    cm.mock(0x005C1530, (void*)&lab::MockU32<0x005C1530>::fn);
    cm.sites({0x00496FBE, 0x00496FC5, 0x00496FD2});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x140];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* const cursor = (void*)(uintptr_t)c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cursor); }, [&] { return h2::impl::CCutSequenceMove_LoadInit(self, nullptr, cursor); });
    }
}
