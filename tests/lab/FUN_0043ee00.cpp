// Differential test: FUN_0043ee00 (0x0043EE00, AllocEntity) against the original code (__cdecl, one stack argument). Chain: g_pSysInterface (0x006A8C64, pointer fixture) -> +0x98 engine block ->
// +4 allocator block with a mock vtable whose slot 4 is a NAKED __thiscall mock (two stack arguments, RET 8): it logs ECX, both arguments and the EAX / EDX it was entered with and, like a real
// callee may, sometimes returns WITHOUT writing EAX (EAX = size, the original's EAX at the call) / writes only AL / all of EAX / 0 (the failure path). On failure the original calls the pointer in
// 0x006A8C88 (a logging naked mock; null = INT3, caught by a vectored handler that logs it on both sides and resumes). Full EAX compared.
// Globals (declared): 0x006A8C64 (pointer), 0x006A8C88 (function pointer: null or the handler mock).
#include "lab.h"
#include "../../src/engine/FUN_0043ee00.cpp"

namespace {
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    e->ContextRecord->EFlags |= 0x100u;                                          // keep single-stepping after the INT3 (the lab's step handler drops TF when no trace is active)
    // the resume address (the instruction after the INT3) runs next, but the single-step trap only fires AFTER it: record it here (only inside the original's range)
    lab::Ctx* const cx = lab::g_cur;
    const uint32_t ip = e->ContextRecord->Eip;
    if (cx && ip >= cx->addr && ip - cx->addr < cx->size && ip - cx->addr < sizeof cx->hit) cx->hit[ip - cx->addr] = 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t __cdecl H4(uint32_t eaxIn, uint32_t edxIn, void* self, uint32_t a, uint32_t b) {
    lab::rec(4, self, a, b, eaxIn, edxIn);
    switch (lab::ret32() % 4) {
        case 0: return eaxIn;                                                     // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // only AL written
        case 2: return 0u;                                                        // allocation failed
        default: return lab::ret32();                                             // all of EAX
    }
}
__declspec(naked) void M4() {                 // __thiscall, two stack arguments, RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push ecx
        push edx
        push eax
        call H4
        add  esp, 20
        ret  8
    }
}
uint32_t __cdecl HHandler() {
    lab::rec(0x00006A88u, nullptr);
    return lab::ret32();
}
__declspec(naked) void HandlerMock() {        // void (*)(void), plain RET
    __asm {
        call HHandler
        ret
    }
}
} // namespace

LAB_TEST(0x0043EE00, 53, FUN_0043ee00) {
    typedef uint32_t(__cdecl * Fn)(uint32_t);
    const Fn original = (Fn)0x0043EE00;
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    lab::MockVT vt;
    vt.set(4, (void*)&M4);
    alignas(16) uint8_t sys[0x100], engine[0x20], alloc[0x20];
    lab::Scene sc;
    sc.add(engine, sizeof engine);
    sc.add(alloc, sizeof alloc);
    sc.globalPtr(0x006A8C64, sys, sizeof sys);
    sc.global(0x006A8C88);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, sys, sizeof sys);
        lab::fill(c.rng, engine, sizeof engine);
        lab::fill(c.rng, alloc, sizeof alloc);
        lab::putp(sys, 0x98, engine);
        lab::putp(engine, 0x04, alloc);
        lab::putp(alloc, 0, vt.slot);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&HandlerMock);
        const uint32_t size = c.rng.below(8) == 0 ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(size); }, [&] { return h2::impl::FUN_0043ee00(size); });
    }
    RemoveVectoredExceptionHandler(veh);
}
