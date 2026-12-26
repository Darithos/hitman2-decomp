// FUN_004b8410 -- 0x004B8410 -- TextureAnim vtable method (data ref 0x0064EEE0): load the float with 0x004B83F0, then call vf16(1) on the object at this+0x6E.
//
//   uint32_t __thiscall FUN_004b8410(void* this, uint32_t a1 /*unused*/, void* stream);   // RET 8 (two stack arguments; only the second is used)
//
//   r1 = 0x004B83F0(this, stream);             // __thiscall, RET 4 (reads ECX first): `mov eax,[esp+8] ; push eax ; mov esi,ecx ; call` (the stack argument [esp+8] is the SECOND one)
//   tgt = *(void**)(this + 0x6E);              // read AFTER the call
//   return tgt.vf16(1);                        // call [vt+0x40], one stack argument (slot 16 of the ZGEOM-class vtables = 0x0043BA90, RET 4: a bool setter that can return without
//                                              // writing EAX); `push 1 ; call [edx+0x40] ; pop esi ; ret 8`: EAX = the vf16 result
//
// EAX AT THE RET: the vf16 result, and the EAX at that call is r1 (nothing between the first call and `mov ecx,[esi+0x6e]` / `mov edx,[ecx]` writes EAX): the slot-16 target may return without
// writing EAX (0x0043BA90 does on some paths), so the call goes through a naked thunk that enters it with EAX = r1. 0x004B83F0 itself writes all of EAX (see FUN_004b83f0), so r1 is its plain result.
// Verified in the function lab (tests/lab/FUN_004b8410.cpp), full EAX, a pass-through mock for slot 16. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rdp;

namespace {
// mov ecx,tgt ; mov eax,eaxIn ; mov edx,[ecx] ; push 1 ; call [edx+0x40]      (EAX = the first call's result at the call)
__declspec(naked) uint32_t __stdcall F8410_Vf16(void* /*tgt*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 1
        call dword ptr [edx + 040h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004b8410(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t stream) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x004B83F0, self, stream);
    void* const tgt = rdp(self, 0x6E);
    return F8410_Vf16(tgt, r1);
}

} // namespace h2::impl
