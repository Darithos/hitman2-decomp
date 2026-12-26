// FUN_005e3230 -- 0x005E3230 -- scalar deleting destructor of the SDL vector class (the object embedded at node+0xD): run the destructor body 0x005D6260 and, when bit 0 of the flag is set, free the object.
//
//   void* __thiscall FUN_005e3230(void* this, uint32_t flags);       // RET 4 (caller FUN_005E2310 0x005E235A: `push 0 ; lea ecx,[esi+0xD] ; call`); EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005D6260(this);                         // __thiscall, no stack argument, plain RET; result dead
//   if (flags & 1) 0x005F4400(this);          // operator delete: __cdecl, `push esi ; call ; add esp,4`; result dead
//   return this;
// Verified in the function lab (tests/lab/FUN_005e3230.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005e3230(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x005D6260, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x005F4400, self);
    return self;
}

} // namespace h2::impl
