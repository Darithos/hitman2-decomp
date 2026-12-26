// ZHM2ItemTemplateWeapon vtable slot 110 -- 0x00503E70 -- forwards one object (a stream / serializer) to the base method 0x00474FF0, then calls 0x005BF900 on that object.
//
//   uint32_t __thiscall ZHM2ItemTemplateWeapon_vf110(ZHM2ItemTemplateWeapon* this, void* a1);   // RET 4; EAX = the result of the LAST call (0x005BF900 on a1), see below
//
// 0x00474FF0(this, a1)    -- __thiscall, 1 stack argument (result kept: it is EAX when 0x005BF900 is called)
// return 0x005BF900(a1)   -- __thiscall on a1 (ECX = a1), no stack arguments; its EAX is what this function leaves in EAX
//
// EAX AT THE RET: 0x005BF900 does not always write EAX. When its first record byte is 0xFF it returns straight away with `mov al,[edx]` as the only write, i.e. EAX = (EAX AT ITS
// ENTRY & 0xFFFFFF00) | 0xFF. The EAX at its entry is, in the original, the result of the 0x00474FF0 call (only `mov ecx,esi` sits between them). A C++ call cannot choose EAX,
// so the call goes through a small naked thunk that loads ECX and EAX first (ZHM2ItemTemplateWeapon_vf110_CallEax0).
//
// Verified in the function lab (tests/lab/ZHM2ItemTemplateWeapon_vf110.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZHM2ItemTemplateWeapon_vf110_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZHM2ItemTemplateWeapon_vf110(void* self, void* /*edx*/, void* a1) {
    const uint32_t r = h2::callThis<uint32_t>(0x00474FF0, self, a1);
    return ZHM2ItemTemplateWeapon_vf110_CallEax0(h2::resolveCall(0x005BF900), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a1)), r);
}

} // namespace h2::impl
