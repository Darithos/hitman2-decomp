// Differential test: ZLNKWHANDS_vf277 (0x00482D70) against the original code. The global handler pointer [0x006A8C88] holds a naked logging mock (it logs ECX, EDX, [esp+4] (the caller's
// return address), [esp+8] (the argument) and the EAX it was entered with, and returns either that entry EAX unchanged or a random value: a handler that leaves EAX alone must show h in EAX) or
// is null: the INT3 is resumed by a vectored handler of this test (it is logged) and the original then falls through to the `ret 4` after the function, EAX = 0.
// Both are called through the same naked thunk that loads ECX and EDX (so the register hand-over and the return address the handler sees are compared too).
#include "lab.h"
#include "../../src/engine/ZLNKWHANDS_vf277.cpp"

namespace {
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t __cdecl HHandler(uint32_t ecx, uint32_t edx, uint32_t ra, uint32_t arg, uint32_t eaxIn) {
    lab::rec(0x00006A88u, (const void*)(uintptr_t)ecx, edx, ra, arg, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void HandlerMock() {          // plain RET, no argument of its own: [esp+4] = the caller's return address, [esp+8] = arg; entered with EAX = its own address
    __asm {
        push eax
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push edx
        push ecx
        call HHandler
        add  esp, 20
        ret
    }
}
// The same call thunk for the original and for ours (so the return address the handler sees is identical): ECX/EDX loaded, one stack argument, callee pops it.
__declspec(naked) uint32_t __stdcall CallFn(uintptr_t fn, void* self, uint32_t edx, uint32_t arg) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        mov  edx, [esp + 12]
        push dword ptr [esp + 16]
        call eax
        ret  16
    }
}
} // namespace

LAB_TEST(0x00482D70, 15, ZLNKWHANDS_vf277) {
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    lab::Scene sc;
    sc.global(0x006A8C88);
    for (int i = 0; i < 4000; ++i) {
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&HandlerMock);
        void* self = (void*)(uintptr_t)c.rng.u32();
        const uint32_t edx = c.rng.u32(), arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return CallFn(0x00482D70, self, edx, arg); },
                  [&] { return CallFn((uintptr_t)&h2::impl::ZLNKWHANDS_vf277, self, edx, arg); });
    }
    RemoveVectoredExceptionHandler(veh);
}
