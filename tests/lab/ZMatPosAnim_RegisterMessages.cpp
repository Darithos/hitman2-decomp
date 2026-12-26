// Differential test: ZMatPosAnim_RegisterMessages (0x004B5D90, no arguments, plain RET) against the original code. g_pSysInterface = the SysIf fixture; the seven word globals
// 0x006AD960..0x006AD96D are declared as one 14-byte block (randomised, compared). The seven calls of 0x004206E0 (RegisterZMsg, __thiscall, 4 stack args, RET 16) go to a naked
// pass-through mock that logs ECX and the four arguments and returns its entry EAX unchanged / only AX written / a full random EAX: the AX values reach the word globals, the
// entry EAX (the sys pointer or the previous result: deterministic, so compared) must be preloaded by the reimplementation, and the last result is the function's EAX.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZMatPosAnim_RegisterMessages.cpp"

namespace {
uint32_t __cdecl T4B5D90_H(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x004206E0, ecxv, a, b, c, d);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T4B5D90_M() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call T4B5D90_H
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x004B5D90, 278, ZMatPosAnim_RegisterMessages) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x004B5D90;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&T4B5D90_M);
    cm.sites({0x004B5DAC, 0x004B5DD4, 0x004B5DFC, 0x004B5E23, 0x004B5E4B, 0x004B5E73, 0x004B5E9A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sys.declare(sc);
    sc.global(0x006AD960, 14);
    for (int i = 0; i < 4000; ++i) {
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZMatPosAnim_RegisterMessages(nullptr, nullptr); });
    }
}
