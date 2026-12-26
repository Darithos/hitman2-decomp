// Differential test: FUN_0048bef0 (0x0048BEF0, __thiscall, one stack argument, RET 4). The owner pointer o = [this+0x6E] is an object inside an arena (vtable at its dword 0, the dword before it at [o-4]).
// Global 0x006A8C58 = g (pointer fixture): slot 7 (RET 4) a NAKED pass-through (entry EAX = the vtable pointer logged and returned half of the time), slot 41 (RET 4) scribbles [o-4], the function
// pointer [g+8] a NAKED mock (EAX = its own address); the range [g+0xC, g+0x10) placed around o with boundary cases. Slot 71 of the owner (three pushed args, RET 0xC) is a NAKED pass-through that logs
// its entry EAX (= [this+0xB2]) and returns it half of the time: its result IS the function's EAX. [this+0xB2] is zero half of the time (cache store) or random.
// The o == 0 path (`xor eax,eax`) dereferences address 0 afterwards (the original reads the vtable of [this+0x6E] again): page 0 cannot be mapped, so a vectored handler resumes BOTH the original
// and our thunk at the faulting `mov edx,[ecx]` with ECX := the owner object (the retry then runs the same slot-71 call on both sides). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0048bef0.cpp"
#include <windows.h>

namespace {
uint8_t* fbf_owner = nullptr;
bool fbf_armed = false;
LONG CALLBACK fbf_Veh(PEXCEPTION_POINTERS p) {
    if (fbf_armed && p->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && p->ContextRecord->Ecx == 0 && p->ExceptionRecord->ExceptionInformation[1] == 0) {
        p->ContextRecord->Ecx = static_cast<DWORD>(reinterpret_cast<uintptr_t>(fbf_owner));
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
uint32_t __cdecl fbf_H7(void* self, uint32_t eaxIn, uint32_t arg) {
    lab::rec(7, self, eaxIn, arg);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : ((r & 2) ? 0u : lab::ret32());
}
__declspec(naked) void fbf_M7() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call fbf_H7
        add  esp, 12
        ret  4
    }
}
uint32_t __fastcall fbf_V41(void* self, void*, uint32_t a) {
    lab::rec(41, self, a);
    const uint32_t r = lab::ret32();
    lab::put32(fbf_owner, (uint32_t)-4, (r & 1) ? lab::ret32() : 0u);
    return lab::ret32();
}
uint32_t __cdecl fbf_HFn(uint32_t ecx, uint32_t eaxIn) {
    lab::rec(0xF0F0F0F0u, (const void*)(uintptr_t)ecx, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void fbf_MFn() {
    __asm {
        push eax
        push ecx
        call fbf_HFn
        add  esp, 8
        ret
    }
}
uint32_t __cdecl fbf_H71(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b, uint32_t cc) {
    lab::rec(71, ecxIn, a, b, cc, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void fbf_M71() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call fbf_H71
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x0048BEF0, 128, FUN_0048bef0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0048BEF0;
    lab::MockVT vtG, vtO;
    vtG.set(7, (void*)&fbf_M7);
    vtG.set(41, (void*)&fbf_V41);
    vtO.set(71, (void*)&fbf_M71);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t g58[0x40];
    alignas(16) uint8_t arena[0x80];
    fbf_owner = arena + 0x20;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arena, sizeof arena);
    sc.globalPtr(0x006A8C58, g58, sizeof g58);
    PVOID veh = AddVectoredExceptionHandler(1, fbf_Veh);
    fbf_armed = true;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g58, sizeof g58);
        lab::fill(c.rng, arena, sizeof arena);
        lab::putp(fbf_owner, 0, vtO.slot);
        if (c.rng.coin()) lab::put32(arena, 0x1C, 0);
        lab::putp(g58, 0, vtG.slot);
        const uint32_t h = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(fbf_owner));
        lab::put32(g58, 0x8, c.rng.below(5) == 0 ? 0u : (uint32_t)(uintptr_t)&fbf_MFn);
        switch (c.rng.below(5)) {
            case 0: lab::put32(g58, 0xC, h); lab::put32(g58, 0x10, h + 1); break;
            case 1: lab::put32(g58, 0xC, h - 4); lab::put32(g58, 0x10, h); break;
            case 2: lab::put32(g58, 0xC, h + 1); lab::put32(g58, 0x10, h + 100); break;
            case 3: lab::put32(g58, 0xC, h - 100); lab::put32(g58, 0x10, h + 100); break;
            default: lab::put32(g58, 0xC, h - 100); lab::put32(g58, 0x10, h - 50); break;
        }
        lab::put32(self, 0x6E, c.rng.below(8) == 0 ? 0u : h);
        if (c.rng.coin()) lab::put32(self, 0xB2, 0);
        const uint32_t arg = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, arg); }, [&] { return h2::impl::FUN_0048bef0(self, nullptr, arg); });
    }
    fbf_armed = false;
    RemoveVectoredExceptionHandler(veh);
}
