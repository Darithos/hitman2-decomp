// Differential test: ZHitmanActionGeneric_CallBack (0x00526AD0, __thiscall, no stack argument, plain RET) against the original code.
// this[+0x14] is zero in a quarter of the cases (early out, EAX = 0). The owner object this+0xC has a mock vtable: slot 72 (`call [edi+0x120]`, THREE stack arguments, RET 0xC) is a NAKED EAX pass-through
// that logs ECX, the arguments and the ENTRY EAX (= this[+0x18]) and sometimes returns without writing EAX / only AL; 0x004206E0 (RegisterZMsg, __thiscall, RET 0x10, FOUR stack arguments) is a normal
// mock whose full-EAX result becomes the second argument of slot 72. The original ends `xor al,al`: the full EAX (bits 8..31 from the slot target) is compared. g_pSysInterface uses the shared fixture.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZHitmanActionGeneric_CallBack.cpp"

namespace {
uint32_t __cdecl H72(uint32_t id, void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(id, self, a1, a2, a3, eaxIn);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M72() { __asm { push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push eax
                                       push ecx
                                       push 72
                                       call H72
                                       add  esp, 24
                                       ret  12 } }
} // namespace

LAB_TEST(0x00526AD0, 67, ZHitmanActionGeneric_CallBack) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00526AD0;
    lab::MockVT vt;
    vt.set(72, (void*)&M72);
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00526AFB});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t owner[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(owner, sizeof owner);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, owner, sizeof owner);
        sys.fill(c.rng);
        lab::putp(owner, 0, vt.slot);
        lab::putp(self, 0x0C, owner);
        if (c.rng.below(4) == 0) lab::put32(self, 0x14, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZHitmanActionGeneric_CallBack(self, nullptr); });
    }
}
