// ZBoid vtable slot 82 -- 0x004F57D0 -- call vf67(1, 0, 0, 0), then tail-jump to 0x0047C7D0.
//
//   uint32_t __thiscall ZBoid_vf082(ZBoid* this);                    // RET; EAX = the 0x0047C7D0 result
//
// this.vf67(1, 0, 0, 0);                                           -- slot 0x10C/4, four stack args (pushed 0, 0, 0, 1: the first C argument is 1); result ignored
// return 0x0047C7D0(this);                                          -- tail jump: __thiscall, no stack args, RET
//
// EAX: the tail callee starts with `mov eax,[esi+0xC]` on every path, so the vf67 result in EAX at the jump is dead; the function returns the callee's EAX (its last write is the
// result of its final virtual call, slot 144 of `this`, which is the callee's own business).
// Verified in the function lab (tests/lab/ZBoid_vf082.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoid_vf082(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 67, 1u, 0u, 0u, 0u);
    return h2::callThis<uint32_t>(0x0047C7D0, self);
}

} // namespace h2::impl
