// ZOffsetAlloc::~ZOffsetAlloc -- 0x00402160 -- scalar deleting destructor (vtable 0x0063B378, referenced from there only): run the base destructor body 0x005B05F0 and,
// when bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall ZOffsetAlloc::~ZOffsetAlloc(ZOffsetAlloc* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005B05F0(this);                                  // __thiscall, no stack argument, plain RET (its result is not used)
//   if (flags & 1) 0x004029D0(this);                   // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Same shape as FUN_00410cb0. No direct caller (a vtable slot): the thiscall + one stack argument form comes from the asm (`RET 4`, `test byte [esp+8],1` after the `push esi`).
// Verified in the function lab (tests/lab/ZOffsetAlloc_dtor_ZOffsetAlloc.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZOffsetAlloc_dtor_ZOffsetAlloc(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005B05F0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
