// FUN_0040b880 -- 0x0040B880 -- for each of up to 4 key values in an array (stopping at the first -1) call this.vf1(key, a2).
//
//   uint32_t __thiscall FUN_0040b880(void* this, const uint32_t* keys, uint32_t a2);     // RET 8 (callers 0x0040B048 / 0x0040B062: `push 1 ; push ptr ; mov ecx,esi ; call`)
//
//   for (i = 0; i < 4; ++i) { k = keys[i]; if (k == 0xFFFFFFFF) return k ; r = this.vf1(k, a2) ; }  return r ;
// vf1 = call [vtable+4] with ECX = this and two stack arguments (a2 pushed first, k second = the first C argument).
// EAX AT THE RET: -1 on the early exit (the loaded key), else the last vf1 result. Callee-EAX: EAX at each vf1 call is the key just loaded and slot 1 of an unknown class may return without writing
// EAX (or only AL), so the call goes through a naked thunk that loads EAX = k like the original (VCall1Eax). Slot 1 pops its 8 bytes (RET 8), as the original's pushes assume.
// Verified in the function lab (tests/lab/FUN_0040b880.cpp: naked EAX pass-through mock on slot 1). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov edx,[obj] ; mov eax,eaxIn ; push a2 ; push a1 ; call [edx+4]      (a1 = the first C argument of the slot)
__declspec(naked) uint32_t __stdcall FUN_0040b880_VCall1Eax(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        mov  eax, [esp + 8]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 4]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_0040b880(void* self, void* /*edx*/, const void* keys, uint32_t a2) {
    uint32_t eax = 0;
    for (uint32_t i = 0; static_cast<int32_t>(i) < 4; ++i) {
        eax = h2::rd<uint32_t>(keys, i * 4u);
        if (eax == 0xFFFFFFFFu) return eax;
        eax = FUN_0040b880_VCall1Eax(self, eax, eax, a2);
    }
    return eax;
}

} // namespace h2::impl
