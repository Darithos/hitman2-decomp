// Differential test: ZROOM_vf209 (0x0044EAA0) against the original code. Three situations: (a) the field this+0x9B already holds a mock object (slots 10 and 1 mocked), (b) the field is 0:
// the allocator 0x004DFA10 (cdecl, 1 arg, call site 0x0044EAC9) and the constructor 0x005AE590 (thiscall, no stack args, site 0x0044EAE3) are mocked; the constructor mock returns a DIFFERENT
// valid object than the allocation (the real one returns `this`), so storing the allocation result instead of the constructor result shows, (c) the allocation fails (returns 0): the original
// then dereferences address 0 (page 0 cannot be mapped), so this situation is run for the ORIGINAL ONLY with a vectored handler that supplies the faulting vtable load (`mov eax,[ecx]` /
// `mov edx,[ecx]` with ECX = 0): no comparison, it only covers the `xor eax,eax` branch. The virtual methods are NAKED pass-through mocks (RET 4) that return 0, a random value or their
// ENTRY EAX unchanged (the original's EAX is the vtable pointer at the vf10 call and 0 at the vf1 call); the full EAX (bits 8..31 = the last call's result, AL = 1) is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZROOM_vf209.cpp"

namespace {
uint32_t __cdecl HV(void* self, uint32_t eaxIn, uint32_t id, uint32_t a1) {
    lab::rec(id, self, a1);
    const uint32_t r = lab::ret32();
    switch (r & 3) { case 0: return eaxIn; case 1: return 0u; default: return lab::ret32(); }
}
__declspec(naked) void M10() {
    __asm {
        push dword ptr [esp + 4]
        push 10
        push eax
        push ecx
        call HV
        add  esp, 16
        ret  4
    }
}
__declspec(naked) void M1() {
    __asm {
        push dword ptr [esp + 4]
        push 1
        push eax
        push ecx
        call HV
        add  esp, 16
        ret  4
    }
}

uint32_t g_allocRet = 0, g_ctorRet = 0;
uint32_t __cdecl AllocMock(uint32_t n) { lab::rec(0x004DFA10, nullptr, n); return g_allocRet; }
uint32_t __fastcall CtorMock(void* self, void*) { lab::rec(0x005AE590, self); return g_ctorRet; }

uint32_t g_nullVt = 0;                                              // when non-zero: a load of [0] by `mov eax/edx,[ecx]` yields this vtable pointer (original-only run)
LONG CALLBACK AvVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || !g_nullVt) return EXCEPTION_CONTINUE_SEARCH;
    const uint8_t* ip = (const uint8_t*)(uintptr_t)e->ContextRecord->Eip;
    if (ip[0] != 0x8B || (ip[1] & 0xC7) != 0x01 || e->ContextRecord->Ecx != 0) return EXCEPTION_CONTINUE_SEARCH;
    if (((ip[1] >> 3) & 7) == 0) e->ContextRecord->Eax = g_nullVt; else if (((ip[1] >> 3) & 7) == 2) e->ContextRecord->Edx = g_nullVt; else return EXCEPTION_CONTINUE_SEARCH;
    e->ContextRecord->Eip += 2;
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x0044EAA0, 143, ZROOM_vf209) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0044EAA0;
    void* const veh = AddVectoredExceptionHandler(1, AvVeh);
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&AllocMock);
    cm.mock(0x005AE590, (void*)&CtorMock);
    cm.sites({0x0044EAC9, 0x0044EAE3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtObj;
    vtObj.set(10, (void*)&M10);
    vtObj.set(1, (void*)&M1);
    alignas(16) uint8_t self[0xC0];
    alignas(16) uint8_t objA[0x40], objB[0x40], allocBlk[0xB0];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(allocBlk, sizeof allocBlk);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, allocBlk, sizeof allocBlk);
        lab::putp(objA, 0, vtObj.slot);
        lab::putp(objB, 0, vtObj.slot);
        lab::putp(allocBlk, 0, vtObj.slot);                          // also a valid object, so a version that stores the allocation instead of the constructor result fails cleanly
        const unsigned mode = c.rng.below(10);
        const uint32_t a1 = c.rng.u32();
        if (mode < 5) {                                              // (a) existing object
            lab::putp(self, 0x9B, objA);
            g_allocRet = 0; g_ctorRet = 0;
            lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZROOM_vf209(self, nullptr, a1); });
        } else if (mode < 9) {                                       // (b) construct a new one
            lab::put32(self, 0x9B, 0);
            g_allocRet = (uint32_t)(uintptr_t)allocBlk;
            g_ctorRet = (uint32_t)(uintptr_t)objB;
            lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZROOM_vf209(self, nullptr, a1); });
        } else {                                                     // (c) allocation fails: original only
            lab::put32(self, 0x9B, 0);
            g_allocRet = 0; g_ctorRet = 0;
            g_nullVt = (uint32_t)(uintptr_t)vtObj.slot;
            lab::g_env.reset(c.rng.u32());
            lab::Orig(c, [&] { return original(self, a1); });
            g_nullVt = 0;
        }
    }
    RemoveVectoredExceptionHandler(veh);
}
