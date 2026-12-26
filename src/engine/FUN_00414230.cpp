// FUN_00414230 -- 0x00414230 -- vtable slot 37 (0x0063BE0C) of the class at vtable 0x0063BD78: copy-construct a ZString into the caller's object from the string member at this+0x6A0.
//
//   uint32_t __thiscall FUN_00414230(void* this, void* out);     // RET 4; EAX = out (MOV EAX,ESI)
//
// 0x005B2A60(out, this + 0x6A0);        // __thiscall (ECX = out), RET 4, one stack argument = the address of the member
// return out;                           // EAX = the argument, NOT the call's result
//
// Not reproduced (not observable): `push ecx` makes a dead frame slot that is set to 0 (an MSVC temporary for the returned object's cleanup flag); the `POP ECX` at the end therefore
// leaves ECX = 0 on return, which is only a leftover register (the callers are in other translation units and do not rely on it).
// Convention: ECX = this is added to (+0x6A0) before use, one stack argument popped by RET 4 -> __thiscall (the mock arity of 0x005B2A60 is its RET 4).
// Verified in the function lab (tests/lab/FUN_00414230.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00414230(void* self, void* /*edx*/, void* out) {
    h2::callThis<uint32_t>(0x005B2A60, out, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x6A0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
}

} // namespace h2::impl
