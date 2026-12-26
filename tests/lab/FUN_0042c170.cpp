// Differential test: FUN_0042c170 (0x0042C170) against the original code: `mov ecx,[0x006A8C64] ; mov eax,[ecx] ; push 0 ; call [eax+0x90] ; ret`. Slot 36 of the g_pSysInterface mock vtable is a
// NAKED __thiscall mock (one stack argument, RET 4) that logs ECX, the argument and the EAX it was entered with, and, like the real slot target (0x00418080), sometimes returns WITHOUT
// writing EAX / writes only AL / all of EAX; the original's EAX at the call is the vtable pointer, so a missing preload in the reimplementation shows up. The full EAX is compared.
// Global: 0x006A8C64 (pointer fixture: the mock system-interface block, vtable at dword 0).
#include "lab.h"
#include "../../src/engine/FUN_0042c170.cpp"

namespace {
uint32_t __cdecl H36(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(36, self, a, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r % 3) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        default: return lab::ret32();                                             // all of EAX
    }
}
__declspec(naked) void M36() {                // __thiscall, one stack argument, RET 4
    __asm {
        push dword ptr [esp + 4]
        push ecx
        push eax
        call H36
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0042C170, 17, FUN_0042c170) {
    typedef uint32_t(__stdcall * Fn)();
    const Fn original = (Fn)0x0042C170;
    lab::MockVT vt;
    vt.set(36, (void*)&M36);
    alignas(16) uint8_t sys[0x100];
    lab::Scene sc;
    sc.globalPtr(0x006A8C64, sys, sizeof sys);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, sys, sizeof sys);
        lab::putp(sys, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::FUN_0042c170(nullptr, nullptr); });
    }
}
