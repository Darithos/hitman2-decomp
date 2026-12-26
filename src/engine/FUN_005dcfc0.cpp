// FUN_005dcfc0 -- 0x005DCFC0 -- pop the top entry of a script-VM value stack, releasing an object entry: the stack is an array of 8-byte entries {dword value, byte tag}
// (this+0 = array base, this+8 = entry count).
//
//   uint32_t __thiscall FUN_005dcfc0(void* this);     // plain RET, no stack argument (callers 0x005DA809 / 0x005DA810 / 0x005DAD40: `mov ecx,edi ; call`, nothing pushed)
//
//   n = [this+8] - 1 ; [this+8] = n ; e = [this] + n*8 ;
//   if (e.tag == 4) ((vtable of [e])[0x28/4])([e])     // slot 10 of the object stored in the entry, no stack argument, ECX = the object
//   e.tag = 0 ;
//   return EAX ;
// EAX AT THE RET (R1 + callee-EAX rule): without the call EAX = n (`mov eax,edx`, all of EAX); with the call EAX = the slot's result, and the slot (a virtual method of ANY class: the
// object comes from the entry) may leave EAX untouched, so the call goes through a naked thunk that enters it with EAX = n like the original. The result is returned in full.
// Verified in the function lab (tests/lab/FUN_005dcfc0.cpp; the slot is a naked EAX pass-through mock). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; call [edx+0x28]     -- slot 10 with EAX = the original's EAX at the call (the slot target pops nothing: no stack argument)
__declspec(naked) uint32_t __stdcall FUN_005dcfc0_Vf10Eax(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 28h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005dcfc0(void* self, void* /*edx*/) {
    const uint32_t n = h2::rd<uint32_t>(self, 8) - 1u;
    h2::wr<uint32_t>(self, 8, n);
    const uint32_t entry = h2::rd<uint32_t>(self, 0) + n * 8u;                 // ESI = &entry
    void* const e = reinterpret_cast<void*>(static_cast<uintptr_t>(entry));
    uint32_t eax = n;
    if (h2::rd<uint8_t>(e, 4) == 4) eax = FUN_005dcfc0_Vf10Eax(h2::rdp(e, 0), n);
    h2::wr<uint8_t>(e, 4, 0);
    return eax;
}

} // namespace h2::impl
