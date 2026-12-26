// ZLINEOBJ vtable slot 151 -- 0x004C0C20 -- run the ZCHAROBJ base method (0x004BB350), then free and clear the buffer pointer at this+0x128.
//
//   uint32_t __thiscall ZLINEOBJ_vf151(ZLINEOBJ* this);       // plain RET; EAX = 0 when the pointer was null, else the result of the 0x004029D0 call (see below)
//
// callThis(0x004BB350, this);                                // ZCHAROBJ_vf151 (ends in `jmp [eax+0x214]`), no stack args, result not used
// p = dword[this+0x128];                                     // read AFTER the base call
// if (p == 0) return 0;                                      // `test eax,eax ; jz` : EAX = p = 0
// r = callCdecl(0x004029D0, p);                              // free-style, cdecl, one stack argument (`push eax ; call ; add esp,4`)
// dword[this+0x128] = 0;  return r;                          // the store does not touch EAX
//
// EAX AT THE RET (callee-EAX rule): the result of 0x004029D0 for a NON-null argument. 0x004029D0 either calls slot 3 of the object at [0x6A8C58] after `mov eax,[ecx]` (the constructor 0x0041B250
// installs vtable 0x63C158, slot 3 = 0x0041B8B0, which ends `mov al,bl` over the EAX of its own inner vcall: independent of the EAX it is entered with) or tail-jumps to the CRT free
// 0x005A0D12, which for a non-null pointer writes EAX (`mov eax,[0x6CD844]`) before any exit. So the result does not depend on the EAX the call is entered with (the null-pointer early exit
// of the CRT free, which would hand back the entry EAX, is never taken here: the pointer was tested). A plain call is exact; the same pattern is used (and verified) in ZGEOM_vf128.
// Verified in the function lab (tests/lab/ZLINEOBJ_vf151.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLINEOBJ_vf151(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x004BB350, self);
    const uint32_t p = rd<uint32_t>(self, 0x128);
    if (p == 0u) return 0u;
    const uint32_t r = h2::callCdecl<uint32_t>(0x004029D0, p);
    wr<uint32_t>(self, 0x128, 0u);
    return r;
}

} // namespace h2::impl
