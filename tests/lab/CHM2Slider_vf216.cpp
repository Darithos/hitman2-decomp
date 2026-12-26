// Differential test: CHM2Slider_vf216 (0x00534650) against the original code: a jump-table switch on (a1 - 1) (RET 4), two of whose cases call the global handler g_pInt3Handler
// (0x006A8C88) first. Lab v2 + global fixture.
//   Every a1 from -8 to 45 is driven in order (all 32 byte-table entries: the 6 distinct jump-table targets and the default), then random values. The handler global is set per case to a NAKED
//   mock (logs EAX and ECX at entry: EAX = the handler address, ECX = 2 or 4 as the original has it; returns its entry EAX or a random value) or to 0 (the INT3 path: a vectored handler
//   continues after the breakpoint, for the original and for the reimplementation alike). The result (a field of this, in full, or 0xFFFF9988) is compared.
#include "lab.h"
#include "../../src/ui/CHM2Slider_vf216.cpp"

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

LAB_TEST(0x00534650, 102, CHM2Slider_vf216) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00534650;
    PVOID veh = AddVectoredExceptionHandler(1, BreakVeh);
    g_armed = true;
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88, 4);
    static const uint32_t kX[] = {0xFFFFFFFFu, 0x7FFFFFFFu, 0x80000000u, 0x80000001u, 0x20u, 0x21u, 0x1Fu, 0x100u, 0xFFFFFF00u, 0x40000000u};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        uint32_t a1;
        if (i < 54 * 8) a1 = (uint32_t)((i % 54) - 8);                       // -8 .. 45, eight times (handler present / absent alternates below)
        else if (i & 1) a1 = c.rng.u32();
        else a1 = kX[c.rng.below(sizeof kX / sizeof kX[0])] + (c.rng.below(3) - 1);
        sc.setG<uint32_t>(0x006A8C88, (c.rng.below(3) == 0) ? 0u : (uint32_t)(uintptr_t)&Handler);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::CHM2Slider_vf216(self, nullptr, a1); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
