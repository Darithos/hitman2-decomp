// FUN_0058e030 -- 0x0058E030 -- scalar deleting destructor (slot 0 of the class whose dtor body 0x0058E050 stores the vtable 0x0065DC18): run the destructor body 0x0058E050 and, when
// bit 0 of the flag argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_0058e030(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x0058E050(this);                                 // __thiscall, no stack argument, plain RET (its result is not used)
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4` (the callee does not pop); its result is dead
//   return this;
//
// Only bit 0 of the low byte is tested (`test byte [esp+8],1`). Verified in the function lab (tests/lab/FUN_0058e030.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0058e030(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x0058E050, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
