// FUN_005eb280 -- 0x005EB280 -- ask virtual slot 135 (this.vf135(a1)) for an object and return its first dword, or 0 when the result is null.
//
//   uint32_t __thiscall FUN_005eb280(void* this, uint32_t a1);      // RET 4; vtable data reference only (0x00661644, slot 145 of the class at 0x00661400)
//
//   r = this.vf135(a1);                  // call [vt+0x21C], ECX = this, one stack argument; for this class the slot target is 0x005EC3F0 (`xor al,al ; ret 4`, RET 4)
//   if (r == 0) return 0;
//   return *(uint32_t*)r;                // `mov eax,[eax]` : the first dword (a vtable pointer for the objects this is used on)
//
// CALLEE-EAX (R1 / strict wave rule): the vf135 result is tested and dereferenced, and a callee may return without writing EAX: for this very class the target 0x005EC3F0 writes only AL
// (`xor al,al`), so the result is the vtable pointer that EAX held at the call (`mov eax,[ecx]`) with its low byte cleared. The call therefore goes through a naked thunk that enters
// the slot with EAX = the vtable pointer, ECX = this and a1 on the stack, exactly like the original.
// Verified in the function lab (tests/lab/FUN_005eb280.cpp): slot 135 is a naked EAX pass-through mock. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov edx,a1 ; mov eax,[ecx] ; push edx ; call [eax+0x21C]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F5eb280_Call135(void* /*self*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        push edx
        call dword ptr [eax + 21Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005eb280(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t r = F5eb280_Call135(self, a1);
    if (r == 0u) return 0u;
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 0);
}

} // namespace h2::impl
