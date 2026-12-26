// ZHM2OverlayCamera vtable slot 146 -- 0x004EF2C0 -- run the base camera method 0x00435210 on an object, then the overlay-specific method 0x004EF2E0 on the same object.
//
//   uint32_t __thiscall ZHM2OverlayCamera_vf146(ZHM2OverlayCamera* this, void* arg);   // RET 4; EAX = the result of the 0x004EF2E0 call (the last call)
//
// 0x00435210(this, arg)        -- __thiscall, 1 stack arg (RET 4; the base ZCAMERA slot 146); result ignored
// return 0x004EF2E0(this, arg) -- __thiscall, 1 stack arg (RET 4); its EAX stays in EAX at the RET and callers may read it
//
// EAX AT THE RET: 0x004EF2E0 writes EAX before it can return (its 4th instruction is `mov eax,[esi+0x192]`; the exits are the result of 0x00424330 on the null path and a virtual call
// result otherwise, read in decomp/lab/004EF2E0.asm), so it never hands back the EAX it was entered with and a plain call reproduces it. Nothing else reaches EAX.
// Verified in the function lab (tests/lab/ZHM2OverlayCamera_vf146.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHM2OverlayCamera_vf146(void* self, void* /*edx*/, void* arg) {
    h2::callThis<uint32_t>(0x00435210, self, arg);
    return h2::callThis<uint32_t>(0x004EF2E0, self, arg);
}

} // namespace h2::impl
