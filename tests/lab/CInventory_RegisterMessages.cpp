// Differential test: CInventory_RegisterMessages (0x0049DCC0, no arguments, plain RET) against the original code. g_pSysInterface = the SysIf fixture; the fourteen word globals
// 0x006ACA40..0x006ACA5B are declared as one 28-byte block (randomised, compared). The fourteen calls of 0x004206E0 (RegisterZMsg, __thiscall, 4 stack args, RET 16) go to a
// naked pass-through mock that logs ECX and the four arguments and returns its entry EAX unchanged / only AX written / a full random EAX: the AX values reach the word globals,
// the entry EAX (the sys pointer or the previous result) must be preloaded by the reimplementation, and the last result is the function's EAX.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/items/CInventory_RegisterMessages.cpp"

namespace {
uint32_t __cdecl T49DCC0_H(uint32_t eaxIn, void* ecxv, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x004206E0, ecxv, a, b, c, d);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void T49DCC0_M() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push ecx
        push eax
        call T49DCC0_H
        add  esp, 24
        ret  16
    }
}
} // namespace

LAB_TEST(0x0049DCC0, 514, CInventory_RegisterMessages) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x0049DCC0;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&T49DCC0_M);
    cm.sites({0x0049DCD9, 0x0049DCFE, 0x0049DD23, 0x0049DD47, 0x0049DD6C, 0x0049DD91, 0x0049DDB5,
              0x0049DDDA, 0x0049DDFF, 0x0049DE23, 0x0049DE48, 0x0049DE6D, 0x0049DE91, 0x0049DEB6});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::SysIf sys;
    lab::Scene sc;
    sys.declare(sc);
    sc.global(0x006ACA40, 28);
    for (int i = 0; i < 4000; ++i) {
        sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::CInventory_RegisterMessages(nullptr, nullptr); });
    }
}
