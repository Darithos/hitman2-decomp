// Differential test: SendActorExecuteAnimation (0x005276F0; ECX = actor, EDX = animation name, plain RET) against the original code. g_pSysInterface (0x006A8C64) is a pointer global
// with the standard fixture (sysif.h): its +0x98 field is the engine object, the ECX of the direct call 0x004206E0 (RegisterZMsg, __thiscall, RET 0x10: the mock logs ECX and the four
// arguments, including the two ADDRESSES 0x690454 / 0x6902F8, and returns a random full EAX). That mock sometimes swaps the actor's vtable (the original read it BEFORE the call and keeps
// it in EDI, so a reimplementation that re-reads it calls the other table's slot, visible in the log). Slot 70 of the actor (3 stack arguments, RET 0xC) is a NAKED EAX pass-through
// mock (sometimes returns without writing EAX, sometimes only AL): the original's EAX = the message id at the call is compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/SendActorExecuteAnimation.cpp"

namespace {
uint8_t* g_actor = nullptr;
lab::MockVT* g_vt2 = nullptr;

uint32_t PartialEax(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __fastcall MReg(void* self, void*, uint32_t a, uint32_t b, uint32_t d, uint32_t e) {
    lab::rec(0x004206E0, self, a, b, d, e);
    if (lab::ret32() % 3 == 0 && g_actor) lab::putp(g_actor, 0, g_vt2->slot);
    return lab::ret32();
}
uint32_t __cdecl H70(uint32_t id, uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(id, self, a, b, d, eaxIn);
    return PartialEax(eaxIn);
}
__declspec(naked) void M70() { __asm { push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push dword ptr [esp + 12]
                                       push ecx
                                       push eax
                                       push 70
                                       call H70
                                       add  esp, 24
                                       ret  12 } }
__declspec(naked) void M70B() { __asm { push dword ptr [esp + 12]
                                        push dword ptr [esp + 12]
                                        push dword ptr [esp + 12]
                                        push ecx
                                        push eax
                                        push 1070
                                        call H70
                                        add  esp, 24
                                        ret  12 } }
} // namespace

LAB_TEST(0x005276F0, 54, SendActorExecuteAnimation) {
    typedef uint32_t(__fastcall * Fn)(void*, const char*);
    const Fn original = (Fn)0x005276F0;
    lab::MockVT vt, vt2;
    vt.set(70, (void*)&M70);
    vt2.set(70, (void*)&M70B);
    g_vt2 = &vt2;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&MReg);
    cm.sites({0x00527715});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t actor[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(actor, sizeof actor);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, actor, sizeof actor);
        sys.fill(c.rng);
        lab::putp(actor, 0, vt.slot);
        g_actor = actor;
        const char* name = reinterpret_cast<const char*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(actor, name); }, [&] { return h2::impl::SendActorExecuteAnimation(actor, name); });
    }
    g_actor = nullptr;
}
