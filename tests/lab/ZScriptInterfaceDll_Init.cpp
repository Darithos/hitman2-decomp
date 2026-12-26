// Differential test: ZScriptInterfaceDll_Init (0x005794D0, __thiscall, no stack argument, RET) against the original code; EAX compared in full.
// Fixtures: this (0x30 random bytes), g_pScriptDll 0x006A8C7C -> a mock DLL object with slots 47 (2 arguments), 41 (6 arguments) and 16 (2 arguments, NAKED
// pass-through: returns its entry EAX / low byte replaced / random, so the preload of EAX = [this+0x28] before the last call is checked). Slot arities from the call
// sites' pushes and the PS2 twin (receiver class not resolved: a loaded global pointer). Direct mock: 0x00404C80 thiscall RET (MockU32, it is a bare `ret`).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZScriptInterfaceDll_Init.cpp"

namespace {
alignas(16) uint8_t k94d0_self[0x30], k94d0_dll[0x10];
lab::MockVT k94d0_vt;
uint32_t __cdecl k94d0_H16(uint32_t eaxIn, void* ecx, uint32_t a, uint32_t b) {
    lab::rec(16, ecx, a, b, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void k94d0_S16() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push eax
        call k94d0_H16
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x005794D0, 572, ZScriptInterfaceDll_Init) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005794D0;
    lab::CallMocks cm;
    cm.mock(0x00404C80, (void*)&lab::MockU32<0x00404C80>::fn);
    cm.sites({0x005794D3});
    if (!cm.ok()) c.fail("call mock setup failed");
    k94d0_vt.set(47, (void*)&lab::MockU32<47, uint32_t, uint32_t>::fn);
    k94d0_vt.set(41, (void*)&lab::MockU32<41, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    k94d0_vt.set(16, (void*)&k94d0_S16);
    lab::Scene sc;
    sc.add(k94d0_self, sizeof k94d0_self);
    sc.globalPtr(0x006A8C7C, k94d0_dll, sizeof k94d0_dll);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, k94d0_self, sizeof k94d0_self);
        lab::fill(c.rng, k94d0_dll, sizeof k94d0_dll);
        lab::putp(k94d0_dll, 0, k94d0_vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(k94d0_self); }, [&] { return h2::impl::ZScriptInterfaceDll_Init(k94d0_self, nullptr); });
    }
}
