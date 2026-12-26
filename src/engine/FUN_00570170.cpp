// FUN_00570170 -- 0x00570170 -- (tracklnk_hm2_if.cpp, levelcontrol_if.cpp neighbour; the stored vtable of this class is 0x0065D768, see FUN_00570090): call 0x00584AB0 with `other`, then hand the
// result of this->vf14() to other->vf0(result) (a "copy this into other"-style visitor).
//
//   uint32_t __thiscall FUN_00570170(void* this, void* other);   // RET 4; EAX = the result of the last virtual call
//
//   0x00584AB0(this, other);                        // __thiscall, RET 4, result dropped
//   vt = [this]; ovt = [other];                     // read once after the call (EAX / EBX), the second vtable is cached across the first virtual call
//   r = this.vf14();                                // `mov ecx,esi ; call [eax+0x38]`: slot 0x38/4 = 14, no stack argument, entered with EAX = vt
//   return other.vf0(r);                            // `push eax ; mov ecx,edi ; call [ebx]`: slot 0 of other's vtable (read BEFORE the first call, called after it), 1 stack argument popped
//                                                   // by the callee, entered with EAX = r; its EAX is the result
//
// Callee-EAX rule: both virtual calls go through a naked preload thunk (EAX = vtable pointer for the first, EAX = r for the second); the result of the first is pushed whole.
// The receiver classes are not stored in this function (slots come from the byte offsets 0x38 / 0). Verified in the function lab (tests/lab/FUN_00570170.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx  -- a virtual method without stack arguments, entered with a chosen EAX.
__declspec(naked) uint32_t __stdcall FUN_00570170_CallEax0(uint32_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// same with one stack argument (popped by the callee).
__declspec(naked) uint32_t __stdcall FUN_00570170_CallEax1(uint32_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_00570170(void* self, void* /*edx*/, void* other) {
    h2::callThis<uint32_t>(0x00584AB0, self, other);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t ovt = h2::rd<uint32_t>(other, 0);
    const uint32_t r = FUN_00570170_CallEax0(h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 0x38), self, vt);
    return FUN_00570170_CallEax1(h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(ovt)), 0), other, r, r);
}

} // namespace h2::impl
