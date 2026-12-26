// ZHITMAN2_ControlCloseCombat -- 0x0051D830 -- ZHITMAN2::ControlCloseCombat (zhitman2.cpp; one caller, ControlHands at 0x0051C561): when nothing blocks it, try to enter control mode -1 and fall into
// 0x0051BC10 (TAIL JUMP: `mov ecx,esi ; pop esi ; jmp 0x0051BC10`) when slot 239 does not accept it.
//
//   uint32_t __thiscall ZHITMAN2_ControlCloseCombat(void* this);   // plain RET; EAX = see below
//
//   r = this->vf309();                                   // call [vt+0x4D4], no stack argument; EAX = the vtable pointer at the call
//   if (r != 0) return r;                                // `jnz ret` with EAX = r
//   if (this[+0x440] & 0x10000) return 0;                // test dword [esi+0x440],0x10000: EAX is still 0
//   if (this[+0x1170] == 0) return 0;                    // `mov al,[esi+0x1170] ; test al,al ; jz` with EAX = 0 above AL, AL = 0: EAX = 0
//   b = this[+0x1174];  if (b != 0) return b;            // `mov al,[esi+0x1174]`: EAX = 0 above AL, so EAX = the byte
//   r = this->vf239(-1);                                 // call [vt+0x3BC] (vtable re-read), one stack argument (RET 4); EAX = 0 at the call
//   if ((uint8_t) r != 0) return r;                      // `jnz ret` with EAX = r (full)
//   return 0x0051BC10(this /*ECX*/) with EAX = r;        // tail jump (plain RET callee, 648 bytes)
//
// Callee-EAX (R1): the virtual calls are of unknown classes and the tail target is a big function whose EAX on its short paths is unknown to the lab, so every call goes through a naked preload thunk that
// loads ECX / EAX like the original (vf309: EAX = vtable pointer; vf239: EAX = 0; tail: EAX = r); the tail target is resolved through ResEdx (lab-mockable) and called, its result returned.
// Slots: 0x4D4 = 309, 0x3BC = 239 (the object's own vtable, stored by its constructor).
// Verified in the function lab (tests/lab/ZHITMAN2_ControlCloseCombat.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl CloseCombat_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall CloseCombat_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call CloseCombat_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov eax,[esi] ; mov ecx,esi ; call [eax+0x4D4]       (EAX = the vtable pointer at the call; no stack argument)
__declspec(naked) uint32_t __stdcall CloseCombat_Call4D4(void* /*self*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x4D4]
        ret  4
    }
}
// mov edx,[esi] ; push -1 ; mov ecx,esi ; call [edx+0x3BC]       (EAX = 0 at the call; the callee pops 4 bytes)
__declspec(naked) uint32_t __stdcall CloseCombat_Call3BC(void* /*self*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        xor  eax, eax
        push -1
        call dword ptr [edx + 0x3BC]
        ret  4
    }
}
// mov ecx,this ; (EAX = r) ; jmp 0x0051BC10      (written as call + ret: the same result in EAX)
__declspec(naked) uint32_t __stdcall CloseCombat_Tail(void* /*self*/, uint32_t /*eaxPre*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push 0x0051BC10
        call CloseCombat_ResEdx
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_ControlCloseCombat(void* self, void* /*edx*/) {
    const uint32_t r0 = CloseCombat_Call4D4(self);
    if (r0 != 0) return r0;
    if ((h2::rd<uint32_t>(self, 0x440) & 0x10000u) != 0) return 0u;
    if (h2::rd<uint8_t>(self, 0x1170) == 0) return 0u;
    const uint8_t b = h2::rd<uint8_t>(self, 0x1174);
    if (b != 0) return static_cast<uint32_t>(b);
    const uint32_t r = CloseCombat_Call3BC(self);
    if ((r & 0xFFu) != 0) return r;
    return CloseCombat_Tail(self, r);
}

} // namespace h2::impl
