// Differential test: CGuiMain_MakeQIActionsExclusive (0x00539300) against the original code. __thiscall, one stack argument, RET 4; EAX = the full EAX of the last call.
// 0x00409570 (__thiscall on [g_pSysInterface+0x1704], two stack arguments (const, a1), RET 8) is mocked at the four sites by ONE naked pass-through that returns its entry EAX unchanged,
// with only AL replaced, or random: only a preload thunk (entry EAX = the pointer loaded from the global) makes the last call's partial EAX right (and the original leaves it in full). The mock logs ECX and both arguments.
// Global g_pSysInterface (0x006A8C64) is the lab::SysIf fixture ([sys+0x1704] is a random value, only passed on). The byte at this+0xD69 is compared in the post-state.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/CGuiMain_MakeQIActionsExclusive.cpp"

namespace {
uint32_t __cdecl s_qi_H(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b) {
    lab::rec(0x00409570, ecxIn, a, b);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void s_qi_M() { __asm { push dword ptr [esp + 8]
                                          push dword ptr [esp + 8]
                                          push ecx
                                          push eax
                                          call s_qi_H
                                          add  esp, 16
                                          ret  8 } }
} // namespace

LAB_TEST(0x00539300, 125, CGuiMain_MakeQIActionsExclusive) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00539300;
    lab::CallMocks cm;
    cm.mock(0x00409570, (void*)&s_qi_M);
    cm.sites({0x00539319, 0x00539330, 0x00539347, 0x0053935D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0xE00];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        uint32_t a1 = c.rng.u32();
        if ((i % 4) == 0) a1 &= ~1u;          // bit 0 clear
        if ((i % 4) == 1) a1 |= 1u;           // bit 0 set
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); },
                  [&] { return h2::impl::CGuiMain_MakeQIActionsExclusive(self, nullptr, a1); });
    }
}
