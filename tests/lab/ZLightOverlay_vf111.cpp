// Differential test: ZLightOverlay_vf111 (0x0047AE90) against the original code. The global handler [0x006A8C88] is a naked logging mock (it logs ECX, EDX and the EAX it is entered with) or null:
// the INT3 is then resumed by a vectored handler of this test (logged) and both versions carry on. 0x0043C870 (call site 0x0047AEA9) is a direct-call mock; src->vf115 is a vtable mock
// returning AL = 0/1 with random bits 8..31 (MockBool); `this` and `src` live in ONE arena at random distances (including overlaps closer than the 0x4C-byte copy, which smear exactly as the
// original's rep movsd does) so the interleaving of the copy's loads and stores is compared. `this` is called through a naked thunk so EDX reaches the handler identically.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLightOverlay_vf111.cpp"

namespace {
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
uint32_t __cdecl HHandler(uint32_t ecx, uint32_t edx, uint32_t eaxIn) {
    lab::rec(0x00006A88u, (const void*)(uintptr_t)ecx, edx, eaxIn);
    return lab::ret32();
}
__declspec(naked) void HandlerMock() {          // plain RET; entered with EAX = its own address
    __asm {
        push eax
        push edx
        push ecx
        call HHandler
        add  esp, 12
        ret
    }
}
// Same thunk for the original and for ours: ECX = self, EDX = edx, one stack argument popped by the callee.
__declspec(naked) uint32_t __stdcall CallFn(uintptr_t fn, void* self, uint32_t edx, void* src) {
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

LAB_TEST(0x0047AE90, 89, ZLightOverlay_vf111) {
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&lab::MockU32<0x0043C870, void*>::fn);
    cm.sites({0x0047AEA9});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t arena[0x400];
    lab::MockVT vt;
    vt.set(115, (void*)&lab::MockBool<115, uint32_t>::fn);
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    sc.global(0x006A8C88);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(4) == 0 ? 0u : (uint32_t)(uintptr_t)&HandlerMock);
        uint8_t* self;
        uint8_t* src;
        switch (c.rng.below(4)) {
            case 0: self = arena + 0x40; src = arena + 0x200; break;                       // disjoint
            case 1: self = arena + 0x100; src = arena + 0x100; break;                       // the same object
            case 2: self = arena + 0x180; src = self + (int)c.rng.below(0x40) * 4 - 0x80; break;       // dword-aligned distance -0x80..+0x7C
            default: self = arena + 0x180; src = self + (int)c.rng.below(0x121) - 0x90; break;          // any byte distance -0x90..+0x90
        }
        lab::putp(src, 0, vt.slot);
        const uint32_t edx = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return CallFn(0x0047AE90, self, edx, src); },
                  [&] { return CallFn((uintptr_t)&h2::impl::ZLightOverlay_vf111, self, edx, src); });
    }
    RemoveVectoredExceptionHandler(veh);
}
