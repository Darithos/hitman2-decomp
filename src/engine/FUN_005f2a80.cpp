// FUN_005f2a80 -- 0x005F2A80 -- sound.cpp (module guess): slot 0 of the vtable 0x00661DA8 (the constructor stores it at 0x005F26C3 / 0x005F26F2): clear the caller's out
// dword, call this class's own slot 23 (+0x5C, no argument) and return "result != 0" in AL.
//
//   uint32_t __thiscall FUN_005f2a80(void* this, uint32_t* out);       // RET 4; reads ECX (the vtable) after writing *out
//
//   *out = 0 ;  r = this->vf23() ;  return (r & 0xFFFFFF00) | (r != 0) ;
// Convention from the bytes: ECX read (`mov edx,[ecx]`) before any write of ECX, one stack argument, RET 4 = __thiscall. No direct caller (vtable slot only: 0x00661DA8 slot 0).
// Slot 23 (+0x5C) of the stored vtable 0x00661DA8 is 0x005F2AA0. Its pop count from the original's frame: no push before the call and `ret 4` right after it, so the slot pops 0.
// EAX AT THE RET: `test eax,eax ; setne al` writes only AL: bits 8..31 are the slot's EAX. Callee-EAX rule: the slot may return without writing EAX (subclass unknown), and
// the original enters it with EAX = out (`mov eax,[esp+4]`): the call goes through the naked preload thunk FUN_005f2a80_CallEax (ECX = this, EAX = out, EDX = the vtable,
// as in the original).
// Verified in the function lab (tests/lab/FUN_005f2a80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// ECX = self, EAX = eaxIn, EDX = [self] ; call [EDX+0x5C] (slot 23, no stack argument)
__declspec(naked) uint32_t __stdcall FUN_005f2a80_CallEax(void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 5Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005f2a80(void* self, void* /*edx*/, uint32_t* out) {
    *out = 0u;
    const uint32_t r = FUN_005f2a80_CallEax(self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out)));
    return (r & 0xFFFFFF00u) | (r != 0u ? 1u : 0u);
}

} // namespace h2::impl
