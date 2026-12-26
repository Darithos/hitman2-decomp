// FUN_005975f0 -- 0x005975F0 -- CMoveAlongPath method (direct callers 0x005955EA, 0x00595996): call virtual slot 2 with two fields of this, then clear two flags.
//
//   uint32_t __thiscall FUN_005975f0(void* this);          // plain RET, no stack argument; EAX = the EAX the slot-2 call leaves
//
//   mov ecx,[esi+0x5f] ; mov edx,[esi+0x5b] ; mov eax,[esi]        ; EAX = the vtable pointer at the call, EDX = [this+0x5b]
//   push ecx ; push edx ; mov ecx,esi ; call [eax+8]                ; slot 2 of the object's own vtable, args ([this+0x5b], [this+0x5f]); the target pops them (RET 8: the function ends in a plain RET)
//   mov dword [esi+0x3d],1 ; mov byte [esi+0x4e],0 ; pop esi ; ret
//
// Slot 2 is relative to the vtable pointer stored in [this] (the stored vtable address of the derived classes was not found; RET 8 follows from the stack balance).
// Callee-EAX: the slot target may return without writing EAX, EAX at the call is the vtable pointer, so the call goes through a naked preload thunk (ECX/EDX/EAX like the original).
// Verified in the function lab (tests/lab/FUN_005975f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,a1 ; mov eax,[ecx] ; push a2 ; push a1 ; call [eax+8]      (the target pops both)
__declspec(naked) uint32_t __stdcall F75F0_Call2(void* /*obj*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [eax + 8]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005975f0(void* self, void* /*edx*/) {
    const uint32_t a2 = h2::rd<uint32_t>(self, 0x5f);
    const uint32_t a1 = h2::rd<uint32_t>(self, 0x5b);
    const uint32_t r = F75F0_Call2(self, a1, a2);
    h2::wr<uint32_t>(self, 0x3d, 1u);
    h2::wr<uint8_t>(self, 0x4e, 0);
    return r;
}

} // namespace h2::impl
