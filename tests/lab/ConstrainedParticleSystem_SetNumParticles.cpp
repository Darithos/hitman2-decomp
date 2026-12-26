// Differential test: ConstrainedParticleSystem::SetNumParticles (0x004E0360) against the original code. Lab v2 + global fixture.
//   The only call is `call eax` through the global function pointer g_pInt3Handler (0x006A8C88): the global is declared and set per case to a NAKED pass-through mock (logs EAX and ECX at
//   entry; returns its entry EAX unchanged half of the time, like a handler that never writes EAX, else a random value) or to 0 (the INT3 path: a vectored handler continues after the
//   breakpoint, for the original and for the reimplementation alike). The compared EAX covers: the old value, the old value with the low byte cleared (flag == 0 path), the handler result and 0.
//   `n` is driven around the old value (old-1, old, old+1), the signed extremes and random values.
#include "lab.h"
#include "../../src/engine/ConstrainedParticleSystem_SetNumParticles.cpp"

namespace {
uint32_t __cdecl H(uint32_t eaxIn, void* ecxIn) {
    lab::rec(0x006A8C88u, ecxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Handler() {
    __asm {
        push ecx
        push eax
        call H
        add  esp, 8
        ret
    }
}
volatile bool g_armed = false;
LONG CALLBACK BreakVeh(EXCEPTION_POINTERS* e) {
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;   // step over the int3 byte
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x004E0360, 51, ConstrainedParticleSystem_SetNumParticles) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004E0360;
    PVOID veh = AddVectoredExceptionHandler(1, BreakVeh);
    g_armed = true;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    static const int32_t kN[] = {0, 1, -1, 0x7FFFFFFF, (int32_t)0x80000000, 0x7FFFFFFE, (int32_t)0x80000001, 100, -100};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        if (c.rng.below(8) == 0) lab::put32(self, 0x28, (uint32_t)kN[c.rng.below(sizeof kN / sizeof kN[0])]);
        const int32_t old = (int32_t)lab::get32(self, 0x28);
        int32_t n;
        switch (c.rng.below(8)) {
            case 0: n = old; break;
            case 1: n = old + 1; break;
            case 2: n = old - 1; break;
            case 3: n = kN[c.rng.below(sizeof kN / sizeof kN[0])]; break;
            case 4: n = old + (int32_t)(c.rng.below(1000)) + 2; break;
            default: n = (int32_t)c.rng.u32(); break;
        }
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(4) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        const uint32_t flag = (c.rng.below(3) == 0) ? (c.rng.u32() & 0xFFFFFF00u) : c.rng.u32();   // low byte 0 and non-zero, junk in the upper bytes (only AL counts)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (uint32_t)n, flag); }, [&] { return h2::impl::ConstrainedParticleSystem_SetNumParticles(self, nullptr, n, flag); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
