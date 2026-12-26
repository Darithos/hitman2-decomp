// FUN_00414260 -- 0x00414260 -- vtable slot 38 (0x0063BE10) of the class at vtable 0x0063BD78: copy-construct a ZString into the caller's object from the string member at this+0x120
// (the twin of FUN_00414230 with another member).
//
//   uint32_t __thiscall FUN_00414260(void* this, void* out);     // RET 4; EAX = out (MOV EAX,ESI)
//
// 0x005B2A60(out, this + 0x120);        // __thiscall (ECX = out), RET 4, one stack argument = the address of the member
// return out;                           // EAX = the argument, NOT the call's result
//
// Not reproduced (not observable): the dead frame slot set to 0 by `MOV [ESP+8],0`, which makes `POP ECX` leave ECX = 0 on return.
// Convention: ECX = this is added to (+0x120) before use, one stack argument popped by RET 4 -> __thiscall (the mock arity of 0x005B2A60 is its RET 4).
// Verified in the function lab (tests/lab/FUN_00414260.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00414260(void* self, void* /*edx*/, void* out) {
    h2::callThis<uint32_t>(0x005B2A60, out, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x120u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
}

} // namespace h2::impl
