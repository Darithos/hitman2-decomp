// ZScrollArea::vf156 -- 0x004C22E0 -- run the ZGROUP vf156 (0x0043FF30) with all three arguments, then call the scroll area's own vf211.
//
//   uint32_t __thiscall ZScrollArea_vf156(ZScrollArea* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = the result of the vf211 call
//
// 0x0043FF30(this, a1, a2, a3)     (__thiscall, RET 12; the three arguments are forwarded unchanged and in order; result ignored: EAX is overwritten by MOV EAX,[ESI])
// return this.vf211();             // slot 0x34C/4 = 211 (ZScrollArea_vf211 = 0x004C23E0, plain RET); the last instruction before POP ESI / RET 12 is that call
//
// EAX AT THE RET: the vf211 result, called with EAX = the vtable pointer (`mov eax,[esi] ; mov ecx,esi ; call [eax+0x34c]`). ZScrollArea_vf211 ends in a call through an object it loads
// ([esi+0xA4] -> slot 48) and can therefore return a callee's partial EAX, which hands back its entry EAX; so the call goes through a naked thunk that loads ECX and EAX like the
// original (ZScrollArea_vf156_VCallVt).
// Verified in the function lab (tests/lab/ZScrollArea_vf156.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov eax, [obj] ; call [eax + slot*4]  -- the original's `mov eax,[esi] ; mov ecx,esi ; call [eax+disp]` for a __thiscall slot without stack arguments.
__declspec(naked) uint32_t __stdcall ZScrollArea_vf156_VCallVt(void* obj, uint32_t slot) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        call dword ptr [eax + edx * 4]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZScrollArea_vf156(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043FF30, self, a1, a2, a3);
    return ZScrollArea_vf156_VCallVt(self, 211);
}

} // namespace h2::impl
