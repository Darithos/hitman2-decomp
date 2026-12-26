// FUN_0049abb0 -- 0x0049ABB0 -- vtable method (slot 3 of the event class with vtable 0x0064CAC8): clear flag 0x40 of this->0x8, then call vf32(this->0x6E, vf9()) and return 1.
//
//   uint32_t __thiscall FUN_0049abb0(void* this, uint32_t /*a1*/);   // RET 4 (the argument is never read); EAX = (r32 & 0xFFFFFF00) | 1, r32 = the result of the vf32 call
//
//   this->0x8 &= 0xFFFFFFBF;
//   vt  = this->vtable;                       // read ONCE (edi), used for both calls
//   r9  = this.vf9();                         // call [vt+0x24], no stack argument (0x00422720 `lea eax,[ecx+0x34]; ret` in this class), ECX = this
//   this.vf32(this->0x6E, r9);                // call [vt+0x80], TWO stack arguments (0x0049AAB0, RET 8), pushed r9 first, then this->0x6E (re-read AFTER the vf9 call)
//   return (r32 & 0xFFFFFF00) | 1;            // `mov al,1` writes only AL
//
// EAX (R1): the original never writes EAX before the vf9 call, so the vf9 callee gets the CALLER's EAX (entryEax) and, if it returns without writing EAX, its result is that value; the
// result is pushed as an argument. EAX at the vf32 call is this->0x6E (`mov eax,[esi+0x6e]; push eax`). `mov al,1` then keeps bits 8..31 of whatever the vf32 callee left. Both virtual
// calls therefore go through naked preload thunks (the callee-EAX rule); `entryEax` is the second parameter (the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_0049abb0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov edx,vt ; mov eax,eaxIn ; call [edx+0x24] -- no stack arguments, the callee may return without writing EAX
__declspec(naked) uint32_t __stdcall F9ABB0_Call9(void* /*self*/, void* /*vt*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        call dword ptr [edx + 0x24]
        ret  12
    }
}
// mov eax,a1 ; push a2 ; push a1 ; mov ecx,this ; call [edx+0x80]   (EAX at the call = a1 = this->0x6E; the callee pops 8)
__declspec(naked) uint32_t __stdcall F9ABB0_Call32(void* /*self*/, void* /*vt*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x80]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_0049abb0(void* self, uint32_t entryEax, uint32_t /*a1*/) {
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    void* const vt = h2::rdp(self, 0);
    const uint32_t r9 = F9ABB0_Call9(self, vt, entryEax);
    const uint32_t a1 = h2::rd<uint32_t>(self, 0x6E);
    const uint32_t r32 = F9ABB0_Call32(self, vt, a1, r9);
    return (r32 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
