// FUN_005faad0 -- 0x005FAAD0 -- scalar deleting destructor (slot 0 of the class with vtable 0x00662264): run the destructor body 0x005FAAF0 and, when bit 0 of the flag argument is set, free the
// object. Returns this.
//
//   void* __thiscall FUN_005faad0(void* this, uint32_t flags);       // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005FAAF0(this);                                  // __thiscall, no stack argument, plain RET (its result is not used)
//   if (flags & 1) 0x005F4400(this);                   // operator_delete (allocator vf3, else CRT free): __cdecl, `push esi ; call ; add esp,4`; its result is dead (EAX = this follows)
//   return this;
//
// Verified in the function lab (tests/lab/FUN_005faad0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005faad0(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005FAAF0, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
