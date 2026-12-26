// ZMotionBlur vtable slot 82 -- 0x0042EE60 -- forward to the object stored at this+0x8: call its method 0x005BE310 with the argument 1.
//
//   uint32_t __thiscall ZMotionBlur_vf082(ZMotionBlur* this);        // no stack arguments, plain RET; EAX = the result of 0x005BE310 (a tail position `call` + `ret`)
//
// return 0x005BE310(ECX = *(this + 0x8), 1)        (__thiscall, RET 4; the object pointer is re-read from this+0x8, `mov ecx,[ecx+8]`)
//
// EAX AT THE RET: the function returns whatever 0x005BE310 leaves in EAX. 0x005BE310 starts with `mov eax,[esi+0x3c]` before its first branch, so every path writes the whole of
// EAX before any `ret` (the callee never hands back the caller's EAX): a plain call is enough, no preload thunk.
// Verified in the function lab (tests/lab/ZMotionBlur_vf082.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMotionBlur_vf082(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x005BE310, rdp(self, 0x8), 1u);
}

} // namespace h2::impl
