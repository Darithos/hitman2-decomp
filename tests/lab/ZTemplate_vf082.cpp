// Differential test: ZTemplate_vf082 (0x004422A0) against the original code: 0x00425D50(this) (really `jmp 0x00404C80` = a bare RET); then the tail jump `jmp [0x006A8C88]` (or INT3 when null).
//   0x00425D50 (call site 0x004422A0, thiscall, plain RET) is a naked mock that PRESERVES EAX/ECX/EDX like the real RET and logs `this`. The handler is a naked mock that logs ECX (= this
//   at the transfer) and returns its ENTRY EAX unchanged half of the time (EAX = h at the jmp: the reimplementation only matches if its helper preloads EAX like the original), else a random
//   EAX. Null handler: INT3, caught by a vectored handler of this test and logged; the ORIGINAL then would run into the padding and the next function (ZTemplate_vf083), so its
//   continuation is redirected to a bare `ret` (EAX = 0 = h); ours returns EAX = 0 by design (the header explains why that is unobservable). Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZTemplate_vf082.cpp"

namespace {
__declspec(naked) void RetStub() { __asm { ret } }
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if ((uintptr_t)e->ExceptionRecord->ExceptionAddress == 0x004422B0u) e->ContextRecord->Eip = (DWORD)(uintptr_t)&RetStub;   // the original: skip the padding / next function
    else if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;       // ours: the helper's `ret` follows
    return EXCEPTION_CONTINUE_EXECUTION;
}
void __cdecl M425D50Log(void* self) { lab::rec(0x00425D50u, self); }
__declspec(naked) void M425D50() {
    __asm {
        push eax
        push edx
        push ecx
        push ecx
        call M425D50Log
        add  esp, 4
        pop  ecx
        pop  edx
        pop  eax
        ret
    }
}
uint32_t __fastcall HHandler(void* self, uint32_t eaxIn) {
    lab::rec(0x00006A88u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Int3HandlerMock() {
    __asm {
        mov  edx, eax
        call HHandler
        ret
    }
}
} // namespace

LAB_TEST(0x004422A0, 17, ZTemplate_vf082) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004422A0;
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    lab::CallMocks cm;
    cm.mock(0x00425D50, (void*)&M425D50);
    cm.sites({0x004422A0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&Int3HandlerMock);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTemplate_vf082(self, nullptr); });
    }
    RemoveVectoredExceptionHandler(veh);
}
