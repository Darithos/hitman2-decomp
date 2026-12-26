// Differential test: ZTemplate_vf083 (0x004422C0) against the original code: 0x00425D50(this); the global handler 0x006A8C88 (or INT3 when null); tail jump to this.vf11().
//   0x00425D50 (call site 0x004422C3, thiscall, plain RET) is a call mock. The handler is a logging naked mock (cdecl, returns random EAX; or null: INT3, resumed by a vectored handler of this
//   test and logged). Slot 11 is a NAKED pass-through mock (RET 0) returning its ENTRY EAX (the vtable pointer, `mov eax,[esi]`) unchanged half of the time: the original's EAX then
//   is the vtable pointer and the reimplementation only matches if it preloads EAX the same way. Two vtables alternate. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZTemplate_vf083.cpp"

namespace {
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t __cdecl HHandler(uint32_t eaxIn) {
    lab::rec(0x00006A88u, nullptr, eaxIn);
    return lab::ret32();
}
__declspec(naked) void Int3HandlerMock() {
    __asm {
        push eax
        call HHandler
        add  esp, 4
        ret
    }
}
uint32_t __cdecl H11(void* self, uint32_t eaxIn) {
    lab::rec(11u, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void Mock11() {
    __asm {
        push eax
        push ecx
        call H11
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x004422C0, 30, ZTemplate_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004422C0;
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    lab::MockVT vtA, vtB;
    vtA.set(11, (void*)&Mock11);
    vtB.set(11, (void*)&Mock11);
    lab::CallMocks cm;
    cm.mock(0x00425D50, (void*)&lab::MockU32<0x00425D50>::fn);
    cm.sites({0x004422C3});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.global(0x006A8C88);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, (i & 1) ? vtA.slot : vtB.slot);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : (uint32_t)(uintptr_t)&Int3HandlerMock);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZTemplate_vf083(self, nullptr); });
    }
    RemoveVectoredExceptionHandler(veh);
}
