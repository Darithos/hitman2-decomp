// FUN_004cb430 -- 0x004CB430 -- button.cpp: register a "ZGEOM action" (AddCUIAction-style context-menu action) for this object, with a time value taken from the float at this+0x88.
// Sibling of FUN_004d2c70 (same 0x0049DB40 call shape) and CClothBundle_InitData.
//
//   uint32_t __thiscall FUN_004cb430(void* this);       // plain RET, no stack argument; EAX = the EAX that 0x0049DB40 leaves (full)
//
//   t = __ftol((float)[this+0x88]);                                  // 0x005A145C: FLD float ptr [this+0x88] ; call ; plain RET (truncates, pops ST0), EAX = the integer
//   e = [this+0x84];  engine = [[g_pSysInterface 0x006A8C64] + 0x98];
//   r1 = 0x00424310(engine, [this+0x6E]);                            // __thiscall, ONE stack argument (RET 4 through its tail jump); the pushes 0x64 and t stay on the stack for the next call
//   return 0x0049DB40(ECX = [this+0x6E] (re-read), EDX = e, stack: e, 6, (uint16_t)[this+0x72], r1, 0x64, t);     // RET 0x18: six stack arguments
//
// Nested-call reading (the arity trap): `push eax(t) ; mov eax,[esi+6E] ; push 0x64 ; push eax ; call 0x00424310` is a ONE-argument call (0x00424310 = `mov ecx,[ecx+4] ; jmp 0x004283E0`, every
// path RET 4); t and 0x64 are the 6th and 5th stack arguments of 0x0049DB40 (RET 0x18).
// WHY the FLD stays in a naked helper: the original loads the float with FLD and hands ST0 to __ftol (the live x87 state decides the conversion); the helper executes the same FLD and calls
// 0x005A145C through h2::resolveCall. 0x0049DB40 takes ECX AND EDX (EDX = [this+0x84], copied to EBX) and can return with EAX untouched on its `call eax` path: EAX at the call = r1, so the
// call goes through a naked thunk (F4CB430_Call) that loads ECX, EDX, EAX and pushes the six arguments like the original (the lab mock is a naked pass-through).
// Size 69. Verified in the function lab (tests/lab/FUN_004cb430.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl F4CB430_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall F4CB430_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call F4CB430_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// fld dword ptr [p] ; call __ftol (0x005A145C, plain RET: pops ST0, EAX = the integer)
__declspec(naked) uint32_t __stdcall F4CB430_Ftol(const void* /*p*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        fld  dword ptr [eax]
        push 0x005A145C
        call F4CB430_ResEdx
        call edx
        ret  4
    }
}
// mov ecx,ecxv ; mov edx,edxv ; mov eax,eaxv ; push s5 ; push s4 ; push s3 ; push s2 ; push s1 ; push s0 ; call fn      (RET 0x18 callee pops the six stack arguments)
__declspec(naked) uint32_t __stdcall F4CB430_Call(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*edxv*/, uint32_t /*eaxv*/, uint32_t /*s0*/, uint32_t /*s1*/, uint32_t /*s2*/,
                                                   uint32_t /*s3*/, uint32_t /*s4*/, uint32_t /*s5*/) {
    __asm {
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        mov  ecx, [esp + 32]
        mov  edx, [esp + 36]
        mov  eax, [esp + 40]
        call dword ptr [esp + 28]
        ret  40
    }
}
} // namespace

uint32_t __fastcall FUN_004cb430(void* self, void* /*edx*/) {
    const uint32_t e = h2::rd<uint32_t>(self, 0x84);
    const uint32_t t = F4CB430_Ftol(reinterpret_cast<uint8_t*>(self) + 0x88);
    const void* sys = h2::gp(0x006A8C64);
    void* engine = h2::rdp(sys, 0x98);
    const uint32_t a = h2::rd<uint32_t>(self, 0x6E);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424310, engine, a);
    const uint32_t ecx2 = h2::rd<uint32_t>(self, 0x6E);
    const uint32_t w = h2::rd<uint16_t>(self, 0x72);
    return F4CB430_Call(h2::resolveCall(0x0049DB40), ecx2, e, r1, e, 6u, w, r1, 0x64u, t);
}

} // namespace h2::impl
