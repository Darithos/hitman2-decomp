// FUN_005dc060 -- 0x005DC060 -- reset a script value cell to "empty"; when asked to (a1 != 0) and the cell holds an object (tag 4), call that object's vf10 (release) first.
//
//   uint32_t __thiscall FUN_005dc060(void* this, uint8_t a1);        // RET 4 (callers push a dword `1`, e.g. 0x005DA641: `push 1 ; lea ecx,[esp+0x14] ; call`); only the LOW BYTE of the stack dword is read
//
//   al = (byte)a1 ;                                                  // `mov al,[esp+4]` : writes AL only
//   if (al != 0 && (byte)[this+4] == 4) { obj = [this]; eax = obj->vf10(); }      // `mov ecx,[esi] ; mov eax,[ecx] ; call [eax+0x28]` : no argument, ECX = obj, EAX = the vtable pointer at the call
//   (byte)[this+4] = 0 ;                                             // tag := empty (the payload dword is left alone)
//   return eax ;
//
// EAX AT THE RET (R1): the path without the call never writes EAX beyond AL, so EAX = (caller's EAX & 0xFFFFFF00) | al  ->  `entryEax` (the hook stub copies the caller's EAX into EDX);
// the path with the call returns the callee's EAX unchanged (`mov byte ptr [esi+4],0 ; pop esi ; ret 4` do not touch it). The callee is a virtual method of an unknown class and may leave EAX
// alone, so the call goes through a naked thunk that enters it with ECX = obj and EAX = the vtable pointer (the callee-EAX rule). The vf10 target pops nothing (the original pushes nothing and survives).
// Verified in the function lab (tests/lab/FUN_005dc060.cpp: naked EAX pass-through mock in slot 10, original entered through lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; call [eax+0x28]      (EAX = the vtable pointer at the call, ECX = obj; the result stays in EAX)
__declspec(naked) uint32_t __stdcall F060_Call10(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x28]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_005dc060(void* self, uint32_t entryEax, uint32_t a1) {
    const uint8_t al = static_cast<uint8_t>(a1);
    uint32_t eax = (entryEax & 0xFFFFFF00u) | al;
    if (al != 0u && h2::rd<uint8_t>(self, 4) == 4u) eax = F060_Call10(h2::rdp(self, 0));
    h2::wr<uint8_t>(self, 4, 0u);
    return eax;
}

} // namespace h2::impl
