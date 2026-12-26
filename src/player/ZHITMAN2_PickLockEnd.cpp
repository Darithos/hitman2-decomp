// ZHITMAN2_PickLockEnd -- 0x0051C140 -- ZHITMAN2::PickLockEnd (zhitman2.cpp; one caller, PostAction at 0x005268A7): clear the pick-lock state, and when the hitman is in a control mode
// (virtual 310) that does not yet answer slot 239 for mode 0xB, enter it through slot 271; then fall through into 0x005207E0 (TAIL JUMP: `mov ecx,esi ; pop esi ; jmp 0x005207E0`).
//
//   uint32_t __thiscall ZHITMAN2_PickLockEnd(void* this);   // plain RET; EAX = what 0x005207E0 returns (it writes only AL on its paths: bits 8..31 are the EAX it was entered with)
//
//   this[+0x113A] = 0 (dword);  this[+0x1134] = 0 (byte);
//   r = this->vf310();                                      // call [vt+0x4D8] (vtable read BEFORE the two stores), no stack argument; EAX = the vtable pointer at the call
//   if (r != 0) {
//       r = this->vf239(0xB);                               // call [vt+0x3BC] (vtable re-read), one stack argument (RET 4); EAX = r (the vf310 result) at the call
//       if ((uint8_t) r == 0) r = this->vf271(0xB, 0);      // call [vt+0x43C] (vtable re-read), two stack arguments (pushed 0 then 0xB: C order 0xB, 0; RET 8); EAX = the vtable pointer at the call
//   }
//   return 0x005207E0(this /*ECX*/) with EAX = r;           // tail `jmp`: the callee's EAX (AL only on some paths) keeps bits 8..31 of r
//
// Callee-EAX (R1): the three virtual calls are of unknown classes and the tail target 0x005207E0 -> 0x00520820 starts `mov al,[ecx+0x11EF]` and returns with `ret` on its short path (EAX = entry EAX with
// AL replaced), so everything goes through naked preload thunks that load ECX / EAX like the original; the tail target is called through ResEdx (lab-resolvable address) and its result returned.
// Slots: the object's own vtable (stored by its constructor): slot = displacement / 4 (0x4D8 = 310, 0x3BC = 239, 0x43C = 271). The tail callee 0x005207E0 is itself a `mov [ecx+0x11E0],0 ; jmp 0x00520820`.
// Verified in the function lab (tests/lab/ZHITMAN2_PickLockEnd.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl PickLockEnd_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr): EDX = the (lab-resolvable) address of an original function; EAX and ECX are preserved (EDX is clobbered).
__declspec(naked) void __stdcall PickLockEnd_ResEdx(uintptr_t /*a*/) {
    __asm {
        push eax
        push ecx
        push dword ptr [esp + 12]
        call PickLockEnd_Resolve
        add  esp, 4
        mov  edx, eax
        pop  ecx
        pop  eax
        ret  4
    }
}
// mov eax,vt ; (stores) ; mov ecx,this ; call [eax+0x4D8]       (EAX = the vtable pointer at the call; no stack argument)
__declspec(naked) uint32_t __stdcall PickLockEnd_Call4D8(void* /*self*/, uint32_t /*vt*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        call dword ptr [eax + 0x4D8]
        ret  8
    }
}
// mov edx,vt ; push 0xB ; mov ecx,this ; call [edx+0x3BC]       (EAX = the previous result at the call; the callee pops 4 bytes)
__declspec(naked) uint32_t __stdcall PickLockEnd_Call3BC(void* /*self*/, uint32_t /*vt*/, uint32_t /*eaxPre*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push 0xB
        call dword ptr [edx + 0x3BC]
        ret  12
    }
}
// mov eax,vt ; push 0 ; push 0xB ; mov ecx,this ; call [eax+0x43C]       (EAX = the vtable pointer at the call; the callee pops 8 bytes)
__declspec(naked) uint32_t __stdcall PickLockEnd_Call43C(void* /*self*/, uint32_t /*vt*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push 0
        push 0xB
        call dword ptr [eax + 0x43C]
        ret  8
    }
}
// mov ecx,this ; (EAX = r) ; jmp 0x005207E0      (written as call + ret: the same result in EAX)
__declspec(naked) uint32_t __stdcall PickLockEnd_Tail(void* /*self*/, uint32_t /*eaxPre*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push 0x005207E0
        call PickLockEnd_ResEdx
        call edx
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_PickLockEnd(void* self, void* /*edx*/) {
    const uint32_t vt0 = h2::rd<uint32_t>(self, 0);
    h2::wr<uint32_t>(self, 0x113A, 0u);
    h2::wr<uint8_t>(self, 0x1134, 0);
    uint32_t r = PickLockEnd_Call4D8(self, vt0);
    if (r != 0) {
        r = PickLockEnd_Call3BC(self, h2::rd<uint32_t>(self, 0), r);
        if ((r & 0xFFu) == 0) r = PickLockEnd_Call43C(self, h2::rd<uint32_t>(self, 0));
    }
    return PickLockEnd_Tail(self, r);
}

} // namespace h2::impl
