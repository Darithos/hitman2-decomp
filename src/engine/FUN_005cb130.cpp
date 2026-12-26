// FUN_005cb130 -- 0x005CB130 -- vtable slot 1 of the sub-object class with vtable 0x0064ECAC (entry 0x0064ECB0): set two fields from the arguments, call slot 2 (0x005CB160, RET 4) with a1, return true.
//
//   uint32_t __thiscall FUN_005cb130(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12 (vtable-only: no direct caller); ECX read. a2 is used as a BYTE (`mov dl,[esp+8]`).
//
//   [this+0xBC] = (uint8_t)a2 ; [this+0xB8] = a3 ;
//   r = this->vf2(a1) ;                       // call [vt+8], one stack argument (0x005CB160 pops 4); EAX at the call = the vtable pointer (`mov eax,[ecx]`)
//   return (r & 0xFFFFFF00) | 1 ;             // `mov al,1`: only AL is written
// Callee-EAX (R1): `mov al,1` keeps bits 8..31 of whatever the virtual callee leaves in EAX, and a callee may return without writing EAX (then it is the vtable pointer): the call goes through a
// naked thunk that loads ECX and EAX like the original (the lab mock sometimes returns its entry EAX untouched, sometimes writes only AL).
// Verified in the function lab (tests/lab/FUN_005cb130.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; push [esp+8](a1) ; call [eax+8]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F5cb130_CallSlot2(void* /*obj*/, uint32_t /*a1*/) {
    __asm {
        mov   ecx, dword ptr [esp + 4]
        mov   eax, dword ptr [ecx]
        push  dword ptr [esp + 8]
        call  dword ptr [eax + 8]
        ret   8
    }
}
} // namespace

uint32_t __fastcall FUN_005cb130(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::wr<uint8_t>(self, 0xBC, static_cast<uint8_t>(a2));
    h2::wr<uint32_t>(self, 0xB8, a3);
    const uint32_t r = F5cb130_CallSlot2(self, a1);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
