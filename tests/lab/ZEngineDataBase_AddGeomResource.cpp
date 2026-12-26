// Differential test: ZEngineDataBase_AddGeomResource (0x004246C0) against the original code. Global handler [0x006A8C88]: a logging naked mock that returns its entry EAX
// unchanged half of the time (so the high word of EAX must come back through the `xor ax,ax`), a random value otherwise; or null: INT3, resumed by a vectored handler and logged.
// The mock also logs ECX (= this, unchanged). The two stack arguments are random and never read.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_AddGeomResource.cpp"

namespace {
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t __cdecl HHandler(uint32_t eaxIn, uint32_t ecxIn) {
    lab::rec(0x00006A88u, (const void*)(uintptr_t)ecxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void HandlerMock() {
    __asm {
        push ecx
        push eax
        call HHandler
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004246C0, 18, ZEngineDataBase_AddGeomResource) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x004246C0;
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&HandlerMock);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZEngineDataBase_AddGeomResource(self, nullptr, a, b); });
    }
    RemoveVectoredExceptionHandler(veh);
}
