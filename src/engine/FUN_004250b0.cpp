// FUN_004250b0 -- 0x004250B0 -- scalar deleting destructor (slot 1 of the class with vtable 0x0063F4D8, data ref 0x0063F4DC): run the destructor body 0x004250D0 and, when bit 0 of the flag
// argument is set, free the object. Returns this.
//
//   void* __thiscall FUN_004250b0(void* this, uint32_t flags);   // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x004250D0(this);                                 // __thiscall, no stack argument, plain RET (ends in an SEH epilogue; its result is not used)
//   if (flags & 1) 0x004029D0(this);                  // operator_delete: __cdecl, `push esi ; call ; add esp,4`; its result is dead
//   return this;
//
// Verified in the function lab (tests/lab/FUN_004250b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_004250b0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x004250D0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x004029D0, self);
    return self;
}

} // namespace h2::impl
