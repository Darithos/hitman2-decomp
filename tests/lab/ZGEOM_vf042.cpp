// Differential test: ZGEOM_vf042 (0x0043E5D0) against the original code. The only call (0x005C2650) is a __fastcall-style function: ECX = a1, EDX = a2, two stack
// arguments (a3, a4), RET 8. The mock is a NAKED EAX pass-through like the real callee (whose early exits write only AX = the x87 status word): it logs ECX, EDX, both stack
// arguments and the EAX the caller had at the call (= a4 in the original), and about a quarter of the calls return WITHOUT writing EAX (the caller's EAX comes back), a
// quarter write only AL, a quarter only AX, the rest a full scripted EAX. The full 32-bit result is compared, so a wrong preload shows up in the log AND in the result.
// The original's own ECX (this) and EDX at entry are ignored: ours is entered with different values.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf042.cpp"

namespace {
uint32_t __cdecl H5C2650(void* ecx, void* edx, uint32_t eaxIn, uint32_t a3, uint32_t a4) {
    lab::rec(0x005C2650, ecx, edx, a3, a4, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0:  return eaxIn;                                                         // `ret 8` without a write: EAX untouched
        case 1:  return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                // AL only
        case 2:  return (eaxIn & 0xFFFF0000u) | (lab::ret32() & 0xFFFFu);              // AX only (fnstsw ax)
        default: return lab::ret32();                                                  // full EAX
    }
}
__declspec(naked) void M5C2650() {      // ECX, EDX, two stack arguments (RET 8): calls H5C2650(ecx, edx, eax, a3, a4) and returns its result in EAX
    __asm {
        push dword ptr [esp + 8]        // a4
        push dword ptr [esp + 8]        // a3
        push eax
        push edx
        push ecx
        call H5C2650
        add  esp, 20
        ret  8
    }
}
} // namespace

LAB_TEST(0x0043E5D0, 26, ZGEOM_vf042) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043E5D0;
    lab::CallMocks cm;
    cm.mock(0x005C2650, (void*)&M5C2650);
    cm.sites({0x0043E5E2});                                                       // the `call 0x005c2650` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = lab::specialF32(c.rng);   // a4 is a float's raw bits (also NaNs: they must not be altered)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, a4); },
                  [&] { return h2::impl::ZGEOM_vf042((void*)(uintptr_t)~a3, (void*)(uintptr_t)a4, (void*)(uintptr_t)a1, (void*)(uintptr_t)a2, (void*)(uintptr_t)a3, a4); });
    }
}
