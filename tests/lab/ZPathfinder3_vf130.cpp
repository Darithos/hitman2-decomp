// Differential test: ZPathfinder3_vf130 (0x0059AF70) against the original code. The tail-jump callee 0x0059BC90 (__thiscall, RET 12, jmp site 0x0059AF82) is a naked pass-through mock that
// logs (ecx, a1, a2, a3) and returns a full random EAX half of the time, else its ENTRY EAX (the original's jmp has EAX = a3: the thunk of the reimplementation must preload it).
// The global handler 0x006A8C88 is a logging naked cdecl mock (returns a random EAX or its entry EAX = the handler address) or null: the INT3 at 0x0059AF97 is resumed by a vectored
// handler (the original is redirected to a `ret 12` gadget, EAX = 0; our naked helper just continues). The byte at +0x31 is random with the zero / 0x01 / 0x80 / 0xFF cases forced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPathfinder3_vf130.cpp"

namespace {
__declspec(naked) void RetGadget12() { __asm { ret 12 } }

LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    const DWORD at = (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress;
    if (at == 0x0059AF97) e->ContextRecord->Eip = (DWORD)(uintptr_t)&RetGadget12;       // the original ends here: leave the function with EAX = 0
    else if (e->ContextRecord->Eip == at) e->ContextRecord->Eip += 1;                    // our helper: go on to its `ret`
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t __cdecl HHandler(uint32_t eaxIn, void* ecxIn) {
    lab::rec(0x00006A88u, ecxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Int3HandlerMock() {     // logs its entry ECX (the original has ECX = this at `call eax`)
    __asm {
        push ecx
        push eax
        call HHandler
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H59BC90(void* ecxv, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t eaxIn) {
    lab::rec(0x0059BC90, ecxv, a1, a2, a3);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M59BC90() {          // __thiscall, RET 12: calls H59BC90(ecx, a1, a2, a3, eax) and returns its result
    __asm {
        push eax
        push dword ptr [esp + 16]       // a3
        push dword ptr [esp + 16]       // a2
        push dword ptr [esp + 16]       // a1
        push ecx
        call H59BC90
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x0059AF70, 40, ZPathfinder3_vf130) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x0059AF70;
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    lab::CallMocks cm;
    cm.mock(0x0059BC90, (void*)&M59BC90);
    cm.sites({0x0059AF82});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&Int3HandlerMock);
        switch (c.rng.below(5)) { case 0: self[0x31] = 0; break; case 1: self[0x31] = 1; break; case 2: self[0x31] = 0x80; break; case 3: self[0x31] = 0xFF; break; default: break; }
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZPathfinder3_vf130(self, nullptr, a1, a2, a3); });
    }
    RemoveVectoredExceptionHandler(veh);
}
