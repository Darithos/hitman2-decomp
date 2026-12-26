// FUN_005fbd90 -- 0x005FBD90 -- QueryInterface the COM object `a1` for the interface 0x0065F72C into this+4 and, when the flag byte is set, call this->vf4(). Returns 1 on success, 0 on failure.
//
//   uint32_t __thiscall FUN_005fbd90(void* this, void* a1, uint32_t flag);       // RET 8; slot 1 of the classes with vtables 0x0066228C / 0x006622A0 / 0x006622CC (no direct caller of this body)
//
//   hr = a1->vf0(a1, 0x0065F72C /*IID*/, this+4);    // call [vt+0]: __stdcall COM QueryInterface, THREE stack arguments (RET 0xC), ECX = the vtable pointer (left over; unused by the callee)
//   if (hr < 0) return 0;
//   if ((uint8_t)flag) this->vf4();                  // call [vt+0x10] on this, ECX = this, no stack argument; the slot targets of all three classes are plain `ret` (0x005A0E2D purecall
//                                                    //   stub, 0x005FBE70, 0x005FC230); the result is dead
//   return 1;                                        // `mov eax,1`
// EAX AT THE RET: all of EAX, 0 or 1. The flag is tested as a BYTE (`mov al,[esp+0xC] ; test al,al`).
// Verified in the function lab (tests/lab/FUN_005fbd90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,a1 ; mov ecx,[eax] ; push ppv ; push 0x65F72C ; push eax ; call [ecx]      (ECX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F5D90_QI(void* /*a1*/, void* /*ppv*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  ecx, dword ptr [eax]
        push dword ptr [esp + 8]
        push 0x0065F72C
        push eax
        call dword ptr [ecx]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005fbd90(void* self, void* /*edx*/, void* a1, uint32_t flag) {
    const int32_t hr = static_cast<int32_t>(F5D90_QI(a1, static_cast<uint8_t*>(self) + 4));
    if (hr < 0) return 0u;
    if ((flag & 0xFFu) != 0u) h2::vcall<uint32_t>(self, 4);
    return 1u;
}

} // namespace h2::impl
