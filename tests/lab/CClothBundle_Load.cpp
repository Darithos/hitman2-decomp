// Differential test: CClothBundle_Load (0x004CBCB0, __thiscall, one stack argument = the load stream, RET 4; EAX = (last call's EAX & 0xFFFFFF00) | 1) against the original code.
//  * slot 9 of this's vtable (`call [eax+0x24]`, no stack argument, real target 0x00422720 = `lea eax,[ecx+0x34] ; ret`): NAKED pass-through mock that logs its entry EAX (= the vtable pointer) and ECX
//    and returns the entry EAX unchanged / with only AL replaced / random: the result is passed to LoadInit, so a missing preload in the reimplementation shows up in the call log;
//  * 0x004CBAF0 (LoadInit), 0x0042BDE0, 0x0042BFA0: __thiscall, one stack argument, RET 4: MockU32 (logs ECX and the argument: the field pointers this+0x74 / this+0x7C are compared by value);
//  * [this+8] has bit 6 cleared: compared through the post-state.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/CClothBundle_Load.cpp"

namespace {
uint32_t __cdecl MH9(uint32_t eaxIn, void* ecxIn) {
    lab::rec(9, ecxIn, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M9() { __asm { push ecx
                                      push eax
                                      call MH9
                                      add  esp, 8
                                      ret } }
} // namespace

LAB_TEST(0x004CBCB0, 54, CClothBundle_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004CBCB0;
    lab::CallMocks cm;
    cm.mock(0x004CBAF0, (void*)&lab::MockU32<0x004CBAF0, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&lab::MockU32<0x0042BDE0, void*>::fn);
    cm.mock(0x0042BFA0, (void*)&lab::MockU32<0x0042BFA0, void*>::fn);
    cm.sites({0x004CBCC0, 0x004CBCCF, 0x004CBCDA});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&M9);
    alignas(16) uint8_t self[0x90], stream[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, vt.slot);
        if (c.rng.below(3) == 0) lab::put32(self, 8, lab::get32(self, 8) | 0x40u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::CClothBundle_Load(self, nullptr, stream); });
    }
}
