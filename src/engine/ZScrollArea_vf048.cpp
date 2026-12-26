// ZScrollArea::vf048 -- 0x004C20B0 -- run the ZCONTROL vf048 (0x004BF610) with 1, then call the scroll area's own vf208 (flag set) or vf206 + vf207 (flag clear).
//
//   uint32_t __thiscall ZScrollArea_vf048(ZScrollArea* this, uint32_t flag);          // RET 4; EAX = the result of the LAST virtual call (vf208 or vf207), see below
//
// 0x004BF610(this, 1)            (__thiscall, RET 4; result ignored)
// if (low byte of flag != 0) return this.vf208();                     // slot 0x340/4 = 208 (ZScrollArea_vf208 = 0x004C2180, plain RET)
// this.vf206();                                                        // slot 0x338/4 = 206 (0x004C1C80; result ignored: EAX is overwritten by the next MOV EAX,[ESI])
// return this.vf207();                                                 // slot 0x33C/4 = 207 (0x004C20F0, plain RET)
// Only the low byte of the argument is tested (`mov al,[esp+8] ; test al,al`).
//
// EAX AT THE RET: the result of vf208 / vf207, called with EAX = the vtable pointer (`mov eax,[esi] ; mov ecx,esi ; call [eax+slot*4]`). The targets are ZScrollArea's own methods (the class has no
// subclasses), but vf208 ends in `call [edx+0x314]` on an object it gets from vf170 and vf207 in a tail `jmp [eax+0x34c]` / bare `ret`; a callee that returns without writing EAX would hand back the
// vtable pointer, so the two calls go through a naked thunk that loads ECX and EAX exactly like the original (ZScrollArea_vf048_VCallVt).
// Verified in the function lab (tests/lab/ZScrollArea_vf048.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, obj ; mov eax, [obj] ; call [eax + slot*4]  -- the original's `mov eax,[esi] ; mov ecx,esi ; call [eax+disp]` for a __thiscall slot without stack arguments.
__declspec(naked) uint32_t __stdcall ZScrollArea_vf048_VCallVt(void* obj, uint32_t slot) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        mov  eax, [ecx]
        call dword ptr [eax + edx * 4]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZScrollArea_vf048(void* self, void* /*edx*/, uint32_t flag) {
    h2::callThis<uint32_t>(0x004BF610, self, 1u);
    if ((flag & 0xFFu) != 0) return ZScrollArea_vf048_VCallVt(self, 208);
    h2::vcall<uint32_t>(self, 206);
    return ZScrollArea_vf048_VCallVt(self, 207);
}

} // namespace h2::impl
