// CLevelControl81_CharacterKilled -- 0x00502D30 -- CLevelControl81::CharacterKilled(a, b) (vtable data reference 0x00656A0C, slot 43): run the base-class handler 0x00506FB0 with both arguments, then
// send the message "CharacterKilled" (string at 0x0068D860) with the first argument through virtual slot 59 of this (0x005084F0 in this class). Returns the slot's EAX.
//
//   uint32_t __thiscall CLevelControl81_CharacterKilled(void* this, uint32_t a, uint32_t b);   // RET 8; EAX = the virtual call's EAX (all 32 bits)
//
//   r1 = 0x00506FB0(this, a, b);                 // __thiscall, two stack arguments (RET 8); its result is NOT dead: it is the EAX the virtual call is entered with
//   return this->vf59("CharacterKilled" /*0x0068D860*/, a);       // `mov edx,[esi] ; push edi(a) ; push 0x68D860 ; mov ecx,esi ; call [edx+0xEC]` : RET 8
//
// Slot index: the vtable of CLevelControl81 starts at 0x00656958 (the constructor 0x00502EA0 stores it), so 0xEC is slot 59 = 0x005084F0 (RET 8). EAX (R1): the original calls the slot with
// EAX = 0x00506FB0's result, and the callee 0x005084F0 ends in a call through [vt+0x120] whose result it returns: a derived override could leave EAX alone, so the call goes through a naked preload
// thunk (EAX = r1, EDX = the vtable) and the slot's result is returned unchanged.
// Verified in the function lab (tests/lab/CLevelControl81_CharacterKilled.cpp): slot 59 is a naked EAX pass-through mock. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; push arg2 ; push arg1 ; mov edx,[ecx] ; call [edx+0xEC]   -- virtual slot 59, two stack arguments (RET 8), entered with EAX = eaxIn
__declspec(naked) uint32_t __stdcall CLC81_VCall59(void* /*obj*/, uint32_t /*eaxIn*/, const void* /*name*/, uint32_t /*a*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  edx, [ecx]
        call dword ptr [edx + 0ECh]
        ret  16
    }
}
} // namespace

uint32_t __fastcall CLevelControl81_CharacterKilled(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x00506FB0, self, a, b);
    return CLC81_VCall59(self, r1, h2::gaddr(0x0068D860), a);
}

} // namespace h2::impl
